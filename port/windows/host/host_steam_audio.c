/*
HOST_STEAM_AUDIO.C

audio.propagation "steam" (prototype): Valve's Steam Audio
(port/third_party/steamaudio, its phonon.dll loaded from the game's folder
at run time) as the third way a sound reaches the listener, beside "xbox"
and "enhanced" (port/linux/game/acoustic_game.c, which hands it the same
scene and reads back what it hears). The guest cannot load a 64-bit DLL, so
the host does: the guest's half is guest_windows.c (host_imports.list).

The scene is the enhanced mode's (the BSP's collision triangles, each of
its material, and the cluster portals, a quad across each one a door
shuts), in metres. The simulation runs on its own thread, never the game's
or the mixer's: each pass takes the latest listener and sources the game
gave, runs the direct path (distance, air absorption, volumetric occlusion,
frequency dependent transmission) and, at most every REFLECTIONS_SECONDS,
the reflections (parametric: each source's reverberation time by band, and
the listener's own room as a source at the listener), and leaves the
results for the game to read. Under a fixed frame time (wait) the game
waits for each pass, so that two runs of the same input hear the same.

On headphones a voice's direct sound goes through Steam Audio's HRTF
(host_steam_audio_binaural, on the mixer's thread): its frames are taken in
blocks of BINAURAL_FRAMES, so they come out that much later.

Nothing here touches the game's state; nothing is saved or sent.
*/

#include "host_win.h"

#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../third_party/steamaudio/include/phonon.h"

/* the slots the game's sources take (acoustic_game.c's channels) and one
more, the listener's own room */
#define STEAM_SOURCES 128
#define STEAM_LISTENER_SLOT STEAM_SOURCES
#define STEAM_SLOTS (STEAM_SOURCES + 1)
/* each source the game gives: x, y, z (world units), on */
#define STEAM_SOURCE_WORDS 4
/* each result: valid, occlusion, transmission (3), air absorption (3),
reverberation time (3, seconds; 0 none yet), distance attenuation */
#define STEAM_RESULT_WORDS 12
/* a world unit is 10 feet */
#define STEAM_METRES 3.048f

#define SAMPLE_RATE 48000
#define BINAURAL_FRAMES 256
#define BINAURAL_VOICES 256
#define BINAURAL_MOST (BINAURAL_FRAMES + 2048)
#define SIMULATE_SECONDS (1.0 / 30.0)
#define REFLECTIONS_SECONDS 0.25
#define REFLECTION_RAYS 1024
#define REFLECTION_BOUNCES 8
#define REFLECTION_DURATION 1.5f

/* the game's triangle and portal (port/linux/src/acoustic.h): the same words
in the guest (ILP32) and here */
struct steam_triangle
{
	float a[3], b[3], c[3];
	float normal[3];
	int material;
};
struct steam_portal
{
	int clusters[2];
	float centre[3], u[3], v[3];
	int open;
};
typedef char steam_triangle_size[sizeof(struct steam_triangle) == 52 ? 1 : -1];
typedef char steam_portal_size[sizeof(struct steam_portal) == 48 ? 1 : -1];

/* the enhanced mode's materials (acoustic.h: stone, thick metal, thin metal,
glass, wood) as Steam Audio's presets (concrete, metal, metal, glass, wood):
absorption, scattering, transmission by band (400 Hz, 2.5 kHz, 15 kHz);
the thick metal keeps the enhanced mode's lower transmission. Door quads
are thick metal */
static IPLMaterial steam_materials[5] = {
	{ { 0.05f, 0.07f, 0.08f }, 0.05f, { 0.015f, 0.002f, 0.001f } },
	{ { 0.20f, 0.07f, 0.06f }, 0.05f, { 0.030f, 0.004f, 0.002f } },
	{ { 0.20f, 0.07f, 0.06f }, 0.05f, { 0.200f, 0.025f, 0.010f } },
	{ { 0.06f, 0.03f, 0.02f }, 0.05f, { 0.060f, 0.044f, 0.011f } },
	{ { 0.11f, 0.07f, 0.06f }, 0.05f, { 0.070f, 0.014f, 0.005f } },
};

/* ---------- phonon.dll's functions */

#define STEAM_FUNCTIONS(F) \
	F(iplContextCreate) F(iplContextRelease) F(iplHRTFCreate) F(iplHRTFRelease) \
	F(iplSimulatorCreate) F(iplSimulatorRelease) F(iplSimulatorSetScene) F(iplSimulatorCommit) \
	F(iplSimulatorSetSharedInputs) F(iplSimulatorRunDirect) F(iplSimulatorRunReflections) \
	F(iplSceneCreate) F(iplSceneRelease) F(iplSceneCommit) F(iplSceneSaveOBJ) \
	F(iplStaticMeshCreate) F(iplStaticMeshRelease) F(iplStaticMeshAdd) F(iplStaticMeshRemove) \
	F(iplSourceCreate) F(iplSourceRelease) F(iplSourceAdd) F(iplSourceRemove) \
	F(iplSourceSetInputs) F(iplSourceGetOutputs) \
	F(iplBinauralEffectCreate) F(iplBinauralEffectRelease) F(iplBinauralEffectApply)

#define STEAM_POINTER(name) static __typeof__(name) *p_##name;
STEAM_FUNCTIONS(STEAM_POINTER)
#undef STEAM_POINTER

/* ---------- the state */

struct steam_voice
{
	unsigned int key; /* 0: free */
	IPLBinauralEffect effect;
	unsigned long long used;
	int in_count, out_count;
	float in[BINAURAL_MOST];
	float out[2][BINAURAL_MOST];
};

static struct
{
	int tried, ready;
	char status[256];
	HMODULE library;
	IPLContext context;
	IPLHRTF hrtf;
	IPLSimulator simulator;

	/* the simulation's thread, and what it is given (lock) */
	SRWLOCK lock;
	CONDITION_VARIABLE wake, passed;
	HANDLE thread;
	int stopping;
	unsigned long long asked, done; /* passes asked for, and done */
	int scene_pending;
	struct steam_triangle *triangles;
	int triangle_count;
	struct steam_portal *portals;
	int portal_count;
	unsigned char *shut;
	int doors_pending;
	float listener[12]; /* origin, right, up, ahead: world space */
	float sources[STEAM_SOURCES][STEAM_SOURCE_WORDS];
	int inputs_set;
	float results[STEAM_SLOTS][STEAM_RESULT_WORDS];

	/* the thread's own */
	IPLScene scene;
	IPLStaticMesh mesh, doors;
	IPLSource source[STEAM_SLOTS];
	int scene_ready;
	unsigned long long reflections_at;
	unsigned long long passes;

	/* the binaural voices (the mixer's thread; voice_lock against
	host_steam_audio_voice_end's) */
	SRWLOCK voice_lock;
	struct steam_voice *voices;
	unsigned long long voice_clock;

	/* costs, for the bench: nanoseconds and counts */
	unsigned long long direct_ns, reflections_ns, binaural_ns, scene_ns;
	unsigned long long direct_count, reflections_count, binaural_blocks;
} steam;

static unsigned long long steam_now_ns(void)
{
	LARGE_INTEGER counter, frequency;

	QueryPerformanceCounter(&counter);
	QueryPerformanceFrequency(&frequency);
	return (unsigned long long)((double)counter.QuadPart * 1e9 / (double)frequency.QuadPart);
}

static void steam_set_status(const char *text)
{
	snprintf(steam.status, sizeof(steam.status), "%s", text);
}

static IPLVector3 steam_point(const float *p)
{
	IPLVector3 v;

	/* (the game's world: x, y across, z up; Steam Audio's: y up, right
	handed, so the game's (x, y, z) is (x, z, -y)), in metres */
	v.x = p[0] * STEAM_METRES;
	v.y = p[2] * STEAM_METRES;
	v.z = -p[1] * STEAM_METRES;
	return v;
}

static IPLVector3 steam_axis(const float *d)
{
	IPLVector3 v;

	v.x = d[0];
	v.y = d[2];
	v.z = -d[1];
	return v;
}

/* ---------- the scene (the thread's) */

static void steam_scene_free(void)
{
	int n;

	for (n = 0; n < STEAM_SLOTS; n++)
	{
		if (steam.source[n])
		{
			p_iplSourceRemove(steam.source[n], steam.simulator);
			p_iplSourceRelease(&steam.source[n]);
		}
	}
	if (steam.scene)
	{
		if (steam.doors)
			p_iplStaticMeshRemove(steam.doors, steam.scene);
		if (steam.mesh)
			p_iplStaticMeshRemove(steam.mesh, steam.scene);
	}
	if (steam.doors)
		p_iplStaticMeshRelease(&steam.doors);
	if (steam.mesh)
		p_iplStaticMeshRelease(&steam.mesh);
	if (steam.scene)
	{
		p_iplSimulatorSetScene(steam.simulator, NULL);
		p_iplSimulatorCommit(steam.simulator);
		p_iplSceneRelease(&steam.scene);
	}
	steam.scene_ready = 0;
}

static IPLStaticMesh steam_mesh(const struct steam_triangle *triangles, int count)
{
	IPLStaticMeshSettings settings;
	IPLStaticMesh mesh = NULL;
	IPLVector3 *vertices = malloc((size_t)(count ? count : 1) * 3 * sizeof(IPLVector3));
	IPLTriangle *faces = malloc((size_t)(count ? count : 1) * sizeof(IPLTriangle));
	IPLint32 *materials = malloc((size_t)(count ? count : 1) * sizeof(IPLint32));
	int n;

	if (vertices && faces && materials && count > 0)
	{
		for (n = 0; n < count; n++)
		{
			/* (Steam Audio's front faces wind anticlockwise as the game's) */
			vertices[n * 3] = steam_point(triangles[n].a);
			vertices[n * 3 + 1] = steam_point(triangles[n].b);
			vertices[n * 3 + 2] = steam_point(triangles[n].c);
			faces[n].indices[0] = n * 3;
			faces[n].indices[1] = n * 3 + 1;
			faces[n].indices[2] = n * 3 + 2;
			materials[n] = triangles[n].material >= 0 && triangles[n].material < 5 ? triangles[n].material : 0;
		}
		memset(&settings, 0, sizeof(settings));
		settings.numVertices = count * 3;
		settings.numTriangles = count;
		settings.numMaterials = 5;
		settings.vertices = vertices;
		settings.triangles = faces;
		settings.materialIndices = materials;
		settings.materials = steam_materials;
		if (p_iplStaticMeshCreate(steam.scene, &settings, &mesh) != IPL_STATUS_SUCCESS)
			mesh = NULL;
	}
	free(vertices);
	free(faces);
	free(materials);
	return mesh;
}

/* the quads across the portals the doors shut (two triangles each, both
faces: the doors are heard through from either side) */
static void steam_doors_build(void)
{
	struct steam_triangle *quads;
	int n, count = 0;

	if (steam.doors)
	{
		p_iplStaticMeshRemove(steam.doors, steam.scene);
		p_iplStaticMeshRelease(&steam.doors);
	}
	quads = malloc((size_t)(steam.portal_count ? steam.portal_count : 1) * 4 * sizeof(*quads));
	if (!quads)
		return;
	for (n = 0; n < steam.portal_count; n++)
	{
		const struct steam_portal *portal = &steam.portals[n];
		float corner[4][3];
		int axis, side;

		if (!steam.shut || !steam.shut[n])
			continue;
		for (axis = 0; axis < 3; axis++)
		{
			corner[0][axis] = portal->centre[axis] - portal->u[axis] - portal->v[axis];
			corner[1][axis] = portal->centre[axis] + portal->u[axis] - portal->v[axis];
			corner[2][axis] = portal->centre[axis] + portal->u[axis] + portal->v[axis];
			corner[3][axis] = portal->centre[axis] - portal->u[axis] + portal->v[axis];
		}
		for (side = 0; side < 2; side++)
		{
			struct steam_triangle *first = &quads[count++], *second = &quads[count++];

			memcpy(first->a, corner[0], sizeof(first->a));
			memcpy(first->b, corner[side ? 2 : 1], sizeof(first->b));
			memcpy(first->c, corner[side ? 1 : 2], sizeof(first->c));
			memcpy(second->a, corner[0], sizeof(second->a));
			memcpy(second->b, corner[side ? 3 : 2], sizeof(second->b));
			memcpy(second->c, corner[side ? 2 : 3], sizeof(second->c));
			first->material = second->material = 1;
		}
	}
	if (count)
	{
		steam.doors = steam_mesh(quads, count);
		if (steam.doors)
			p_iplStaticMeshAdd(steam.doors, steam.scene);
	}
	free(quads);
}

static void steam_scene_build(void)
{
	IPLSceneSettings settings;
	unsigned long long started = steam_now_ns();
	char text[256];

	steam_scene_free();
	if (!steam.triangle_count)
		return;
	memset(&settings, 0, sizeof(settings));
	settings.type = IPL_SCENETYPE_DEFAULT;
	if (p_iplSceneCreate(steam.context, &settings, &steam.scene) != IPL_STATUS_SUCCESS)
	{
		steam.scene = NULL;
		steam_set_status("steam audio: the scene could not be made");
		return;
	}
	steam.mesh = steam_mesh(steam.triangles, steam.triangle_count);
	if (!steam.mesh)
	{
		steam_scene_free();
		steam_set_status("steam audio: the scene's mesh could not be made");
		return;
	}
	p_iplStaticMeshAdd(steam.mesh, steam.scene);
	steam_doors_build();
	p_iplSceneCommit(steam.scene);
	p_iplSimulatorSetScene(steam.simulator, steam.scene);
	p_iplSimulatorCommit(steam.simulator);
	/* (HALO_STEAM_AUDIO_OBJ=<path>: the scene written out as Wavefront OBJ,
	for the scene's check, tools of the investigation) */
	{
		const char *obj = getenv("HALO_STEAM_AUDIO_OBJ");

		if (obj && *obj)
			p_iplSceneSaveOBJ(steam.scene, obj);
	}
	steam.scene_ready = 1;
	steam.reflections_at = 0;
	steam.scene_ns += steam_now_ns() - started;
	snprintf(text, sizeof(text), "steam audio: scene of %d triangles, %d portals (%.1f ms on its thread)",
		steam.triangle_count, steam.portal_count, (double)(steam_now_ns() - started) / 1e6);
	steam_set_status(text);
}

/* ---------- a pass of the simulation (the thread's; inputs copied out of
the lock) */

static void steam_pass(const float *listener, float sources[STEAM_SOURCES][STEAM_SOURCE_WORDS],
	float results[STEAM_SLOTS][STEAM_RESULT_WORDS], int reflections)
{
	IPLSimulationSharedInputs shared;
	IPLSimulationInputs inputs;
	IPLSimulationOutputs outputs;
	IPLSimulationFlags flags = IPL_SIMULATIONFLAGS_DIRECT | (reflections ? IPL_SIMULATIONFLAGS_REFLECTIONS : 0);
	int n, changed = 0, band;
	unsigned long long started;

	/* each slot's source made (or let go) as the game's channels come and
	go; the listener's own room always */
	for (n = 0; n < STEAM_SLOTS; n++)
	{
		int on = n == STEAM_LISTENER_SLOT ? 1 : sources[n][3] != 0.0f;

		if (on && !steam.source[n])
		{
			IPLSourceSettings settings;

			settings.flags = IPL_SIMULATIONFLAGS_DIRECT | IPL_SIMULATIONFLAGS_REFLECTIONS;
			if (p_iplSourceCreate(steam.simulator, &settings, &steam.source[n]) == IPL_STATUS_SUCCESS)
			{
				p_iplSourceAdd(steam.source[n], steam.simulator);
				changed = 1;
			}
			else
				steam.source[n] = NULL;
		}
		else if (!on && steam.source[n])
		{
			p_iplSourceRemove(steam.source[n], steam.simulator);
			p_iplSourceRelease(&steam.source[n]);
			results[n][0] = 0.0f;
			changed = 1;
		}
	}
	if (changed)
		p_iplSimulatorCommit(steam.simulator);
	memset(&shared, 0, sizeof(shared));
	shared.listener.origin = steam_point(listener);
	shared.listener.right = steam_axis(listener + 3);
	shared.listener.up = steam_axis(listener + 6);
	shared.listener.ahead = steam_axis(listener + 9);
	shared.numRays = REFLECTION_RAYS;
	shared.numBounces = REFLECTION_BOUNCES;
	shared.duration = REFLECTION_DURATION;
	shared.order = 1;
	shared.irradianceMinDistance = 1.0f;
	p_iplSimulatorSetSharedInputs(steam.simulator, flags, &shared);
	for (n = 0; n < STEAM_SLOTS; n++)
	{
		const float *at = n == STEAM_LISTENER_SLOT ? listener : sources[n];

		if (!steam.source[n])
			continue;
		memset(&inputs, 0, sizeof(inputs));
		inputs.flags = IPL_SIMULATIONFLAGS_DIRECT | IPL_SIMULATIONFLAGS_REFLECTIONS;
		inputs.directFlags = IPL_DIRECTSIMULATIONFLAGS_DISTANCEATTENUATION | IPL_DIRECTSIMULATIONFLAGS_AIRABSORPTION |
			IPL_DIRECTSIMULATIONFLAGS_OCCLUSION | IPL_DIRECTSIMULATIONFLAGS_TRANSMISSION;
		inputs.source.origin = steam_point(at);
		inputs.source.right.x = 1.0f;
		inputs.source.up.y = 1.0f;
		inputs.source.ahead.z = -1.0f;
		inputs.distanceAttenuationModel.type = IPL_DISTANCEATTENUATIONTYPE_DEFAULT;
		inputs.airAbsorptionModel.type = IPL_AIRABSORPTIONTYPE_DEFAULT;
		inputs.occlusionType = IPL_OCCLUSIONTYPE_VOLUMETRIC;
		inputs.occlusionRadius = 0.3f;
		inputs.numOcclusionSamples = 16;
		inputs.numTransmissionRays = 3;
		for (band = 0; band < 3; band++)
			inputs.reverbScale[band] = 1.0f;
		p_iplSourceSetInputs(steam.source[n], inputs.flags, &inputs);
	}
	started = steam_now_ns();
	p_iplSimulatorRunDirect(steam.simulator);
	steam.direct_ns += steam_now_ns() - started;
	steam.direct_count++;
	if (reflections)
	{
		started = steam_now_ns();
		p_iplSimulatorRunReflections(steam.simulator);
		steam.reflections_ns += steam_now_ns() - started;
		steam.reflections_count++;
	}
	for (n = 0; n < STEAM_SLOTS; n++)
	{
		float *result = results[n];

		if (!steam.source[n])
			continue;
		memset(&outputs, 0, sizeof(outputs));
		p_iplSourceGetOutputs(steam.source[n], flags, &outputs);
		result[0] = 1.0f;
		result[1] = outputs.direct.occlusion;
		for (band = 0; band < 3; band++)
		{
			result[2 + band] = outputs.direct.transmission[band];
			result[5 + band] = outputs.direct.airAbsorption[band];
			if (reflections)
				result[8 + band] = outputs.reflections.reverbTimes[band];
		}
		result[11] = outputs.direct.distanceAttenuation;
		for (band = 0; band < STEAM_RESULT_WORDS; band++)
		{
			if (!isfinite(result[band]))
				result[band] = band == 0 ? 0.0f : band == 1 ? 1.0f : 0.0f;
		}
	}
}

static DWORD WINAPI steam_thread(void *argument)
{
	static float listener[12];
	static float sources[STEAM_SOURCES][STEAM_SOURCE_WORDS];
	static float results[STEAM_SLOTS][STEAM_RESULT_WORDS];

	(void)argument;
	AcquireSRWLockExclusive(&steam.lock);
	for (;;)
	{
		unsigned long long asked;
		int scene_pending, doors_pending, reflections;

		while (!steam.stopping && steam.done == steam.asked)
			SleepConditionVariableSRW(&steam.wake, &steam.lock, (DWORD)(SIMULATE_SECONDS * 1000.0), 0);
		if (steam.stopping)
			break;
		asked = steam.asked;
		scene_pending = steam.scene_pending;
		doors_pending = steam.doors_pending;
		steam.scene_pending = steam.doors_pending = 0;
		memcpy(listener, steam.listener, sizeof(listener));
		memcpy(sources, steam.sources, sizeof(sources));
		memcpy(results, steam.results, sizeof(results));
		/* (the scene's data are only replaced under the lock, and only
		read by this thread: kept held while it is built) */
		if (scene_pending)
			steam_scene_build();
		else if (doors_pending && steam.scene_ready)
		{
			unsigned long long started = steam_now_ns();

			steam_doors_build();
			p_iplSceneCommit(steam.scene);
			p_iplSimulatorCommit(steam.simulator);
			steam.scene_ns += steam_now_ns() - started;
		}
		ReleaseSRWLockExclusive(&steam.lock);
		if (steam.scene_ready && steam.inputs_set)
		{
			/* (reflections by the passes when waited for, by the clock
			otherwise) */
			reflections = !steam.reflections_at ||
				(steam.passes - steam.reflections_at) >= (unsigned long long)(REFLECTIONS_SECONDS / SIMULATE_SECONDS);
			if (reflections)
				steam.reflections_at = steam.passes ? steam.passes : 1;
			steam_pass(listener, sources, results, reflections);
			steam.passes++;
		}
		AcquireSRWLockExclusive(&steam.lock);
		if (steam.scene_ready)
			memcpy(steam.results, results, sizeof(results));
		steam.done = asked;
		WakeAllConditionVariable(&steam.passed);
	}
	ReleaseSRWLockExclusive(&steam.lock);
	return 0;
}

/* ---------- what the guest calls (guest_windows.c) */

static void IPLCALL steam_log(IPLLogLevel level, const char *message)
{
	char text[320];

	(void)level;
	snprintf(text, sizeof(text), "steam audio: %s", message);
	host_log(HOST_LOG_INFO, text);
}

int host_steam_audio_start(void)
{
	wchar_t path[MAX_PATH];
	DWORD length;
	IPLContextSettings context;
	IPLAudioSettings audio;
	IPLHRTFSettings hrtf;
	IPLSimulationSettings simulation;
	SYSTEM_INFO system;

	if (steam.tried)
		return steam.ready;
	steam.tried = 1;
	InitializeSRWLock(&steam.lock);
	InitializeSRWLock(&steam.voice_lock);
	InitializeConditionVariable(&steam.wake);
	InitializeConditionVariable(&steam.passed);
	length = GetModuleFileNameW(NULL, path, MAX_PATH);
	while (length && path[length - 1] != L'\\' && path[length - 1] != L'/')
		length--;
	if (!length || length + 12 >= MAX_PATH)
	{
		steam_set_status("steam audio: the game's folder not found");
		return 0;
	}
	wcscpy(path + length, L"phonon.dll");
	steam.library = LoadLibraryExW(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
	if (!steam.library)
	{
		steam_set_status("steam audio: phonon.dll not found next to halo.exe");
		return 0;
	}
#define STEAM_LOAD(name) \
	p_##name = (__typeof__(name) *)(void *)GetProcAddress(steam.library, #name); \
	if (!p_##name) \
	{ \
		steam_set_status("steam audio: phonon.dll lacks " #name); \
		return 0; \
	}
	STEAM_FUNCTIONS(STEAM_LOAD)
#undef STEAM_LOAD
	memset(&context, 0, sizeof(context));
	context.version = STEAMAUDIO_VERSION;
	context.logCallback = steam_log;
	context.simdLevel = IPL_SIMDLEVEL_AVX2;
	if (p_iplContextCreate(&context, &steam.context) != IPL_STATUS_SUCCESS)
	{
		steam_set_status("steam audio: its context could not be made (version?)");
		return 0;
	}
	audio.samplingRate = SAMPLE_RATE;
	audio.frameSize = BINAURAL_FRAMES;
	memset(&hrtf, 0, sizeof(hrtf));
	hrtf.type = IPL_HRTFTYPE_DEFAULT;
	hrtf.volume = 1.0f;
	hrtf.normType = IPL_HRTFNORMTYPE_NONE;
	if (p_iplHRTFCreate(steam.context, &audio, &hrtf, &steam.hrtf) != IPL_STATUS_SUCCESS)
	{
		steam_set_status("steam audio: its HRTF could not be made");
		return 0;
	}
	GetSystemInfo(&system);
	memset(&simulation, 0, sizeof(simulation));
	simulation.flags = IPL_SIMULATIONFLAGS_DIRECT | IPL_SIMULATIONFLAGS_REFLECTIONS;
	simulation.sceneType = IPL_SCENETYPE_DEFAULT;
	simulation.reflectionType = IPL_REFLECTIONEFFECTTYPE_PARAMETRIC;
	simulation.maxNumOcclusionSamples = 16;
	simulation.maxNumRays = REFLECTION_RAYS;
	simulation.numDiffuseSamples = 32;
	simulation.maxDuration = REFLECTION_DURATION;
	simulation.maxOrder = 1;
	simulation.maxNumSources = STEAM_SLOTS;
	/* (one thread for its rays: the simulation's own; the game, the mixer
	and the renderer keep the rest) */
	simulation.numThreads = 1;
	simulation.samplingRate = SAMPLE_RATE;
	simulation.frameSize = BINAURAL_FRAMES;
	if (p_iplSimulatorCreate(steam.context, &simulation, &steam.simulator) != IPL_STATUS_SUCCESS)
	{
		steam_set_status("steam audio: its simulator could not be made");
		return 0;
	}
	steam.voices = calloc(BINAURAL_VOICES, sizeof(struct steam_voice));
	steam.thread = steam.voices ? CreateThread(NULL, 0, steam_thread, NULL, 0, NULL) : NULL;
	if (!steam.thread)
	{
		steam_set_status("steam audio: no thread for its simulation");
		return 0;
	}
	SetThreadPriority(steam.thread, THREAD_PRIORITY_BELOW_NORMAL);
	steam_set_status("steam audio 4.8 ready (phonon.dll loaded)");
	steam.ready = 1;
	return 1;
}

/* the last thing it has to say (for the game's log) */
void host_steam_audio_status(char *text, int size)
{
	if (size <= 0)
		return;
	AcquireSRWLockShared(&steam.lock);
	snprintf(text, (size_t)size, "%s", steam.status);
	ReleaseSRWLockShared(&steam.lock);
}

/* the scene: the game's triangles (each a steam_triangle) and its portals
(each a steam_portal), world units; count 0: none */
int host_steam_audio_scene(const void *triangles, int triangle_count, const void *portals, int portal_count)
{
	struct steam_triangle *copy = NULL;
	struct steam_portal *portal_copy = NULL;
	unsigned char *shut = NULL;

	if (!steam.ready)
		return 0;
	if (triangle_count < 0 || portal_count < 0 || triangle_count > 4000000 || portal_count > 65536)
		return 0;
	if (triangle_count)
	{
		copy = malloc((size_t)triangle_count * sizeof(*copy));
		if (!copy)
			return 0;
		memcpy(copy, triangles, (size_t)triangle_count * sizeof(*copy));
	}
	portal_copy = malloc((size_t)(portal_count ? portal_count : 1) * sizeof(*portal_copy));
	shut = calloc((size_t)(portal_count ? portal_count : 1), 1);
	if (!portal_copy || !shut)
	{
		free(copy);
		free(portal_copy);
		free(shut);
		return 0;
	}
	if (portal_count)
	{
		int n;

		memcpy(portal_copy, portals, (size_t)portal_count * sizeof(*portal_copy));
		for (n = 0; n < portal_count; n++)
			shut[n] = !portal_copy[n].open;
	}
	AcquireSRWLockExclusive(&steam.lock);
	free(steam.triangles);
	free(steam.portals);
	free(steam.shut);
	steam.triangles = copy;
	steam.triangle_count = triangle_count;
	steam.portals = portal_copy;
	steam.portal_count = portal_count;
	steam.shut = shut;
	steam.scene_pending = 1;
	memset(steam.results, 0, sizeof(steam.results));
	steam.asked++;
	WakeAllConditionVariable(&steam.wake);
	ReleaseSRWLockExclusive(&steam.lock);
	return 1;
}

/* the doors: for each portal, whether a door shuts it */
void host_steam_audio_doors(const unsigned char *shut, int count)
{
	if (!steam.ready)
		return;
	AcquireSRWLockExclusive(&steam.lock);
	if (count == steam.portal_count && steam.shut && memcmp(steam.shut, shut, (size_t)count))
	{
		memcpy(steam.shut, shut, (size_t)count);
		steam.doors_pending = 1;
	}
	ReleaseSRWLockExclusive(&steam.lock);
}

/* an update: the listener (origin, right, up, ahead: 12 floats, world
space), each slot's source (STEAM_SOURCES of STEAM_SOURCE_WORDS), and back
the latest results (STEAM_SLOTS of STEAM_RESULT_WORDS); wait: the pass
these inputs start is waited for (a fixed frame time) */
void host_steam_audio_simulate(const float *listener, const float *sources, float *results, int wait)
{
	unsigned long long asked;

	if (!steam.ready)
	{
		memset(results, 0, sizeof(steam.results));
		return;
	}
	AcquireSRWLockExclusive(&steam.lock);
	memcpy(steam.listener, listener, sizeof(steam.listener));
	memcpy(steam.sources, sources, sizeof(steam.sources));
	steam.inputs_set = 1;
	asked = ++steam.asked;
	WakeAllConditionVariable(&steam.wake);
	if (wait)
	{
		while (steam.done < asked && !steam.stopping)
			SleepConditionVariableSRW(&steam.passed, &steam.lock, INFINITE, 0);
	}
	memcpy(results, steam.results, sizeof(steam.results));
	ReleaseSRWLockExclusive(&steam.lock);
}

/* a voice's direct sound through the HRTF: frames of input (mono, its
gain given) to output (frames of left and right, interleaved), from
direction (the listener's space as DirectSound has it: right, up, ahead);
BINAURAL_FRAMES later than it went in. key: the voice's own */
void host_steam_audio_binaural(unsigned int key, const float *input, int frames, const float *direction, float *output)
{
	struct steam_voice *voice = NULL, *oldest = NULL;
	IPLBinauralEffectParams params;
	IPLAudioBuffer in, out;
	float *in_channels[1], *out_channels[2];
	float size;
	unsigned long long started;
	int n;

	if (!steam.ready || frames <= 0 || frames > 2048 || !key)
	{
		if (frames > 0 && frames <= 2048)
			memset(output, 0, (size_t)frames * 2 * sizeof(float));
		return;
	}
	started = steam_now_ns();
	AcquireSRWLockExclusive(&steam.voice_lock);
	steam.voice_clock++;
	for (n = 0; n < BINAURAL_VOICES; n++)
	{
		struct steam_voice *candidate = &steam.voices[n];

		if (candidate->key == key)
		{
			voice = candidate;
			break;
		}
		if (!oldest || candidate->used < oldest->used)
			oldest = candidate;
	}
	if (!voice)
	{
		IPLAudioSettings audio;
		IPLBinauralEffectSettings settings;

		voice = oldest;
		if (voice->effect)
			p_iplBinauralEffectRelease(&voice->effect);
		audio.samplingRate = SAMPLE_RATE;
		audio.frameSize = BINAURAL_FRAMES;
		settings.hrtf = steam.hrtf;
		voice->key = key;
		if (p_iplBinauralEffectCreate(steam.context, &audio, &settings, &voice->effect) != IPL_STATUS_SUCCESS)
			voice->effect = NULL;
		/* (its first block's worth of silence: the delay) */
		voice->in_count = 0;
		voice->out_count = BINAURAL_FRAMES;
		memset(voice->out, 0, sizeof(voice->out));
	}
	voice->used = steam.voice_clock;
	memcpy(voice->in + voice->in_count, input, (size_t)frames * sizeof(float));
	voice->in_count += frames;
	memset(&params, 0, sizeof(params));
	size = sqrtf(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
	if (size > 1e-6f)
	{
		params.direction.x = direction[0] / size;
		params.direction.y = direction[1] / size;
		params.direction.z = -direction[2] / size;
	}
	else
		params.direction.z = -1.0f;
	params.interpolation = IPL_HRTFINTERPOLATION_BILINEAR;
	params.spatialBlend = 1.0f;
	params.hrtf = steam.hrtf;
	while (voice->in_count >= BINAURAL_FRAMES)
	{
		in_channels[0] = voice->in;
		out_channels[0] = voice->out[0] + voice->out_count;
		out_channels[1] = voice->out[1] + voice->out_count;
		in.numChannels = 1;
		in.numSamples = BINAURAL_FRAMES;
		in.data = in_channels;
		out.numChannels = 2;
		out.numSamples = BINAURAL_FRAMES;
		out.data = out_channels;
		if (voice->effect)
			p_iplBinauralEffectApply(voice->effect, &params, &in, &out);
		else
		{
			memcpy(out_channels[0], voice->in, BINAURAL_FRAMES * sizeof(float));
			memcpy(out_channels[1], voice->in, BINAURAL_FRAMES * sizeof(float));
		}
		voice->out_count += BINAURAL_FRAMES;
		voice->in_count -= BINAURAL_FRAMES;
		memmove(voice->in, voice->in + BINAURAL_FRAMES, (size_t)voice->in_count * sizeof(float));
		steam.binaural_blocks++;
	}
	for (n = 0; n < frames; n++)
	{
		float left = voice->out[0][n], right = voice->out[1][n];

		output[n * 2] = isfinite(left) ? left : 0.0f;
		output[n * 2 + 1] = isfinite(right) ? right : 0.0f;
	}
	voice->out_count -= frames;
	memmove(voice->out[0], voice->out[0] + frames, (size_t)voice->out_count * sizeof(float));
	memmove(voice->out[1], voice->out[1] + frames, (size_t)voice->out_count * sizeof(float));
	steam.binaural_ns += steam_now_ns() - started;
	ReleaseSRWLockExclusive(&steam.voice_lock);
}

/* the voice gone (its effect kept for the next, its state let go) */
void host_steam_audio_voice_end(unsigned int key)
{
	int n;

	if (!steam.ready || !key)
		return;
	AcquireSRWLockExclusive(&steam.voice_lock);
	for (n = 0; n < BINAURAL_VOICES; n++)
	{
		if (steam.voices[n].key == key)
		{
			steam.voices[n].key = 0;
			steam.voices[n].used = 0;
			if (steam.voices[n].effect)
				p_iplBinauralEffectRelease(&steam.voices[n].effect);
		}
	}
	ReleaseSRWLockExclusive(&steam.voice_lock);
}

/* its costs so far: the direct passes', the reflections', the HRTF's and
the scene's milliseconds, and their counts (8 floats) */
void host_steam_audio_costs(float *costs)
{
	costs[0] = (float)((double)steam.direct_ns / 1e6);
	costs[1] = (float)((double)steam.reflections_ns / 1e6);
	costs[2] = (float)((double)steam.binaural_ns / 1e6);
	costs[3] = (float)((double)steam.scene_ns / 1e6);
	costs[4] = (float)steam.direct_count;
	costs[5] = (float)steam.reflections_count;
	costs[6] = (float)steam.binaural_blocks;
	costs[7] = (float)steam.passes;
}
