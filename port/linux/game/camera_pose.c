/*
CAMERA_POSE.C

The camera put at an exact place and facing from the console
(debug_camera_set), for pictures of a map made from numbers: the script's
camera (camera_control's), set with no transition, the observer cleared
first so that it takes the camera at once as its first command (in the step
the script's camera takes on being set), so the next frame is drawn from
there, also with the game's time stopped (game_speed 0), when the observer
takes no steps of its own. The first-person weapon is not drawn from the
script's camera; the HUD is show_hud's.
*/

#include "cseries.h"
#include "camera_pose.h"
#include "camera/director.h"
#include "camera/observer.h"
#include "main/console.h"
#include "objects/objects.h"
#include "tag_files/tag_groups.h"
#include "units/units.h"
#include "ai/ai_scenario_definitions.h"
#include "cache/cache_files.h"
#include "tag_files/tag_files.h"
#include "scenario/scenario.h"
#include "scenario/scenario_definitions.h"
#include "sound/game_sound.h"
#include "sound/sound_definitions.h"
#include "sound/sound_classes.h"
#include "hs/hs.h"
#include "cseries/errors.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void scripted_camera_set_camera_point_absolute(real_point3d const *position, real_vector3d const *forward,
	real_vector3d const *up, real field_of_view, word transition_time);

#define DEGREES_TO_RADIANS (3.14159265358979f / 180.0f)

void camera_pose_set(char const *pose)
{
	float x, y, z, yaw, pitch, roll, field_of_view;
	float cy, sy, cp, sp, cr, sr;
	real_point3d position;
	real_vector3d forward, level_up, right, up;

	if (pose && strcmp(pose, "off") == 0)
	{
		director_script_camera(FALSE);
		return;
	}
	if (!pose || sscanf(pose, "%f %f %f %f %f %f %f", &x, &y, &z, &yaw, &pitch, &roll, &field_of_view) != 7 ||
		field_of_view <= 0.0f || field_of_view >= 90.0f)
	{
		/* (the script's camera halts the game past 90 degrees: camera_scripting.c) */
		console_printf(FALSE, "debug_camera_set \"<x> <y> <z> <yaw> <pitch> <roll> <field of view under 90>\" (degrees), or \"off\"");
		return;
	}
	cy = cosf(yaw * DEGREES_TO_RADIANS);
	sy = sinf(yaw * DEGREES_TO_RADIANS);
	cp = cosf(pitch * DEGREES_TO_RADIANS);
	sp = sinf(pitch * DEGREES_TO_RADIANS);
	cr = cosf(roll * DEGREES_TO_RADIANS);
	sr = sinf(roll * DEGREES_TO_RADIANS);
	position.x = x;
	position.y = y;
	position.z = z;
	forward.i = cy * cp;
	forward.j = sy * cp;
	forward.k = sp;
	/* (up before the roll, and right: forward cross it) */
	level_up.i = -cy * sp;
	level_up.j = -sy * sp;
	level_up.k = cp;
	right.i = forward.j * level_up.k - forward.k * level_up.j;
	right.j = forward.k * level_up.i - forward.i * level_up.k;
	right.k = forward.i * level_up.j - forward.j * level_up.i;
	up.i = cr * level_up.i + sr * right.i;
	up.j = cr * level_up.j + sr * right.j;
	up.k = cr * level_up.k + sr * right.k;
	director_script_camera(TRUE);
	observer_obsolete_position(0);
	scripted_camera_set_camera_point_absolute(&position, &forward, &up, field_of_view * DEGREES_TO_RADIANS, 0);
}

/* ---------- objects placed for the picture (debug_object_place) */

#define MAXIMUM_PLACED_OBJECTS 16

static long placed_objects[MAXIMUM_PLACED_OBJECTS];
static short placed_object_count;

/* the loaded tag of that name, in the first of the object groups that has it */
static long camera_pose_object_tag(char const *name)
{
	static long const groups[] = { 'vehi', 'bipd', 'weap', 'eqip', 'scen', 'mach', 'ctrl', 'lifi', 'plac', 'ssce', 'garb' };
	short i;

	for (i = 0; i < (short)NUMBEROF(groups); i++)
	{
		long tag_index = tag_loaded(groups[i], name);

		if (tag_index != NONE)
		{
			return tag_index;
		}
	}
	return NONE;
}

void camera_pose_place_object(char const *line)
{
	char name[256], seat[64];
	float x = 0.0f, y = 0.0f, z = 0.0f, yaw = 0.0f, pitch = 0.0f, roll = 0.0f;
	float r, g, b;
	char const *color;
	long tag_index, object_index;
	struct object_placement_data data;

	if (line && strcmp(line, "clear") == 0)
	{
		short i;

		for (i = 0; i < placed_object_count; i++)
		{
			if (object_header_try_and_get(placed_objects[i]))
			{
				object_delete(placed_objects[i]);
			}
		}
		placed_object_count = 0;
		return;
	}
	seat[0] = 0;
	name[0] = 0;
	if (line)
	{
		/* (the tag's name, which may have spaces in it ("scenery\plants\plant
		fern\plant fern"), ends at " seat " or at a space before a number) */
		char const *end = line;
		size_t length;

		while (*end && !(end[0] == ' ' && (strncmp(end, " seat ", 6) == 0 ||
			(end[1] >= '0' && end[1] <= '9') || end[1] == '-' || end[1] == '+' || end[1] == '.')))
		{
			end++;
		}
		length = (size_t)(end - line);
		if (length >= sizeof(name))
			length = 0;
		memcpy(name, line, length);
		name[length] = 0;
		line = end;
	}
	if (!line || !name[0] ||
		(sscanf(line, " seat %63s", seat) != 1 &&
		 sscanf(line, "%f %f %f %f %f %f", &x, &y, &z, &yaw, &pitch, &roll) < 4))
	{
		console_printf(FALSE, "debug_object_place \"<tag> <x> <y> <z> <yaw> [<pitch> <roll>] [color <r> <g> <b>]\", \"<tag> seat <label>\", or \"clear\"");
		return;
	}
	tag_index = camera_pose_object_tag(name);
	if (tag_index == NONE)
	{
		struct tag_iterator iterator;
		long other;

		/* (the map's vehicles and bipeds named, to choose from) */
		console_printf(FALSE, "debug_object_place: no object tag %s in this map", name);
		tag_iterator_new(&iterator, 'vehi');
		while ((other = tag_iterator_next(&iterator)) != NONE)
		{
			console_printf(FALSE, "  vehicle %s", tag_get_name(other));
		}
		tag_iterator_new(&iterator, 'bipd');
		while ((other = tag_iterator_next(&iterator)) != NONE)
		{
			console_printf(FALSE, "  biped %s", tag_get_name(other));
		}
		return;
	}
	if (placed_object_count >= MAXIMUM_PLACED_OBJECTS)
	{
		console_printf(FALSE, "debug_object_place: no more than %d objects", MAXIMUM_PLACED_OBJECTS);
		return;
	}
	object_placement_data_new(&data, tag_index, NONE);
	if (seat[0])
	{
		/* (made at the last placed vehicle, then put in its seat) */
		if (placed_object_count == 0 || !object_header_try_and_get(placed_objects[placed_object_count - 1]))
		{
			console_printf(FALSE, "debug_object_place: no vehicle placed for the seat");
			return;
		}
		object_get_origin(placed_objects[placed_object_count - 1], &data.position);
		data.position.z += 1.0f;
	}
	else
	{
		float cy = cosf(yaw * DEGREES_TO_RADIANS), sy = sinf(yaw * DEGREES_TO_RADIANS);
		float cp = cosf(pitch * DEGREES_TO_RADIANS), sp = sinf(pitch * DEGREES_TO_RADIANS);
		float cr = cosf(roll * DEGREES_TO_RADIANS), sr = sinf(roll * DEGREES_TO_RADIANS);
		real_vector3d level_up, right;

		data.position.x = x;
		data.position.y = y;
		data.position.z = z;
		data.forward.i = cy * cp;
		data.forward.j = sy * cp;
		data.forward.k = sp;
		level_up.i = -cy * sp;
		level_up.j = -sy * sp;
		level_up.k = cp;
		right.i = data.forward.j * level_up.k - data.forward.k * level_up.j;
		right.j = data.forward.k * level_up.i - data.forward.i * level_up.k;
		right.k = data.forward.i * level_up.j - data.forward.j * level_up.i;
		data.up.i = cr * level_up.i + sr * right.i;
		data.up.j = cr * level_up.j + sr * right.j;
		data.up.k = cr * level_up.k + sr * right.k;
	}
	color = strstr(line, " color ");
	if (color && sscanf(color, " color %f %f %f", &r, &g, &b) == 3)
	{
		short i;

		for (i = 0; i < NUMBER_OF_OBJECT_CHANGE_COLORS; i++)
		{
			data.change_colors[i].red = r;
			data.change_colors[i].green = g;
			data.change_colors[i].blue = b;
		}
	}
	object_index = object_new(&data);
	if (object_index == NONE)
	{
		console_printf(FALSE, "debug_object_place: %s was not made", name);
		return;
	}
	if (seat[0])
	{
		unit_scripting_enter_vehicle(object_index, placed_objects[placed_object_count - 1], seat);
	}
	placed_objects[placed_object_count++] = object_index;
}

/* ---------- the scenario's places in the loaded structure (debug_scenario_places) */

static void camera_pose_write_place(FILE *file, char const *kind, real_point3d const *position,
	float yaw, float pitch, float roll, float field_of_view)
{
	struct location location;

	scenario_location_from_point(&location, position);
	if (location.cluster_index != NONE)
	{
		fprintf(file, "%s %.3f %.3f %.3f %.2f %.2f %.2f %.2f\n", kind, position->x, position->y, position->z,
			yaw / DEGREES_TO_RADIANS, pitch / DEGREES_TO_RADIANS, roll / DEGREES_TO_RADIANS,
			field_of_view / DEGREES_TO_RADIANS);
	}
}

/* a cutscene's camera, also outside the structure (a cinematic's view from
the sky): "camera_outside" there */
static void camera_pose_write_camera(FILE *file, struct scenario_cutscene_camera_point const *point)
{
	struct location location;

	scenario_location_from_point(&location, &point->position);
	fprintf(file, "%s %.3f %.3f %.3f %.2f %.2f %.2f %.2f %s\n",
		location.cluster_index != NONE ? "camera" : "camera_outside",
		point->position.x, point->position.y, point->position.z,
		point->orientation.yaw / DEGREES_TO_RADIANS, point->orientation.pitch / DEGREES_TO_RADIANS,
		point->orientation.roll / DEGREES_TO_RADIANS, point->field_of_view / DEGREES_TO_RADIANS,
		point->name[0] ? point->name : "-");
}

/* the scenario's placed objects of one kind (their blocks' element sizes:
the object's placement, then the kind's own fields), with their tags' names:
"object <x> <y> <z> <yaw> <pitch> <roll> 0 <tag>" */
static void camera_pose_write_objects(FILE *file, struct tag_block const *objects, long element_size,
	struct tag_block const *palette)
{
	long i;

	for (i = 0; i < objects->count && objects->address; i++)
	{
		struct scenario_object_datum const *object =
			(struct scenario_object_datum const *)((byte const *)objects->address + i * element_size);
		char const *name = "-";

		if (object->palette_entry_index >= 0 && object->palette_entry_index < palette->count && palette->address)
		{
			struct scenario_object_palette_entry const *entry = (struct scenario_object_palette_entry const *)
				palette->address + object->palette_entry_index;

			if (entry->reference.index != NONE)
			{
				name = tag_get_name(entry->reference.index);
			}
		}
		fprintf(file, "object %.3f %.3f %.3f %.2f %.2f %.2f 0 %s\n", object->position.x, object->position.y,
			object->position.z, object->rotation.yaw / DEGREES_TO_RADIANS,
			object->rotation.pitch / DEGREES_TO_RADIANS, object->rotation.roll / DEGREES_TO_RADIANS, name);
	}
}

void camera_pose_write_places(char const *path)
{
	struct scenario *scenario = global_scenario_get();
	FILE *file;
	long i, j, k;

	if (!scenario || !path || !*path || !(file = fopen(path, "w")))
	{
		console_printf(FALSE, "debug_scenario_places \"<file>\": no scenario, or the file not written");
		return;
	}
	fprintf(file, "structure %d of %ld\n", global_structure_bsp_index_get(), scenario->structure_bsp_references.count);
	for (i = 0; i < scenario->players.count && scenario->players.address; i++)
	{
		struct player_starting_location *location = TAG_BLOCK_GET_ELEMENT(&scenario->players, i, struct player_starting_location);

		camera_pose_write_place(file, "player", &location->position, location->facing, 0.0f, 0.0f, 0.0f);
	}
	for (i = 0; i < scenario->cutscene_flags.count && scenario->cutscene_flags.address; i++)
	{
		struct scenario_cutscene_flag *flag = TAG_BLOCK_GET_ELEMENT(&scenario->cutscene_flags, i, struct scenario_cutscene_flag);

		camera_pose_write_place(file, "flag", &flag->position, flag->facing.yaw, flag->facing.pitch, 0.0f, 0.0f);
	}
	for (i = 0; i < scenario->cutscene_camera_points.count && scenario->cutscene_camera_points.address; i++)
	{
		struct scenario_cutscene_camera_point *point = TAG_BLOCK_GET_ELEMENT(&scenario->cutscene_camera_points, i,
			struct scenario_cutscene_camera_point);

		camera_pose_write_camera(file, point);
	}
	/* (the scenery, vehicles, bipeds and machines placed: 72, 120, 120 and 64
	bytes each in the scenario's blocks) */
	camera_pose_write_objects(file, &scenario->scenery, 0x48, &scenario->scenery_palette);
	camera_pose_write_objects(file, &scenario->vehicles, 0x78, &scenario->vehicle_palette);
	camera_pose_write_objects(file, &scenario->bipeds, 0x78, &scenario->biped_palette);
	camera_pose_write_objects(file, &scenario->machines, 0x40, &scenario->machine_palette);
	for (i = 0; i < scenario->ai_encounters.count && scenario->ai_encounters.address; i++)
	{
		struct encounter_definition *encounter = TAG_BLOCK_GET_ELEMENT(&scenario->ai_encounters, i, struct encounter_definition);

		for (j = 0; j < encounter->firing_positions.count && encounter->firing_positions.address; j++)
		{
			struct firing_position_definition *position = TAG_BLOCK_GET_ELEMENT(&encounter->firing_positions, j,
				struct firing_position_definition);

			camera_pose_write_place(file, "firing", &position->position, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		for (j = 0; j < encounter->squads.count && encounter->squads.address; j++)
		{
			struct squad_definition *squad = TAG_BLOCK_GET_ELEMENT(&encounter->squads, j, struct squad_definition);

			for (k = 0; k < squad->starting_locations.count && squad->starting_locations.address; k++)
			{
				struct actor_starting_location *location = TAG_BLOCK_GET_ELEMENT(&squad->starting_locations, k,
					struct actor_starting_location);

				camera_pose_write_place(file, "actor", &location->position, location->facing, 0.0f, 0.0f, 0.0f);
			}
		}
	}
	fclose(file);
}

/* ---------- a sound played for a measurement (debug_sound_at) */

/* a loaded sound tag played once at "<tag> <x> <y> <z> [<scale>]" (world
units), facing the camera, as the world's sounds are placed
(unattached_impulse_sound_new: the probes, rooms and occlusion of that
place), or "<tag> 2d [<scale>]" unplaced, as a sound in the head is; for a
test that measures the mixer in the game, with debug_camera_set as the
listener */
void camera_pose_play_sound(char const *line)
{
	char name[256];
	char const *end = line;
	float x = 0.0f, y = 0.0f, z = 0.0f, scale = 1.0f;
	boolean unplaced = FALSE;
	long tag_index, sound_index;
	size_t length;

	if (line)
	{
		/* (the tag's name, which may have spaces in it, ends at " 2d" or at a
		space before a number) */
		while (*end && !(end[0] == ' ' && (strncmp(end, " 2d", 3) == 0 ||
			(end[1] >= '0' && end[1] <= '9') || end[1] == '-' || end[1] == '+' || end[1] == '.')))
		{
			end++;
		}
	}
	length = line ? (size_t)(end - line) : 0;
	if (length >= sizeof(name))
		length = 0;
	if (length)
		memcpy(name, line, length);
	name[length] = 0;
	if (name[0] && strncmp(end, " 2d", 3) == 0)
	{
		unplaced = TRUE;
		sscanf(end + 3, "%f", &scale);
	}
	if (!name[0] || (!unplaced && sscanf(end, "%f %f %f %f", &x, &y, &z, &scale) < 3) || scale < 0.0f || scale > 1.0f)
	{
		console_printf(FALSE, "debug_sound_at \"<sound tag> <x> <y> <z> [<scale 0 to 1>]\" or \"<sound tag> 2d [<scale>]\"");
		error(_error_log, "debug_sound_at: not understood: %s", line ? line : "");
		return;
	}
	tag_index = tag_loaded(SOUND_DEFINITION_TAG, name);
	if (tag_index == NONE)
	{
		console_printf(FALSE, "debug_sound_at: no sound tag %s in this map", name);
		error(_error_log, "debug_sound_at: no sound tag %s in this map", name);
		return;
	}
	if (unplaced)
	{
		sound_index = unspatialized_impulse_sound_new(tag_index, scale);
	}
	else
	{
		struct sound_location location;
		struct observer_result const *camera = observer_get_camera(0);

		csmemset(&location, 0, sizeof(location));
		location.position.x = x;
		location.position.y = y;
		location.position.z = z;
		/* (facing the camera: on the directivity's axis) */
		location.forward.i = 1.0f;
		if (camera)
		{
			real_vector3d toward;

			toward.i = camera->position.x - x;
			toward.j = camera->position.y - y;
			toward.k = camera->position.z - z;
			if (normalize3d(&toward) > 0.0f)
				location.forward = toward;
		}
		scenario_location_from_point(&location.game_location, &location.position);
		sound_index = unattached_impulse_sound_new(tag_index, &location, scale);
	}
	console_printf(FALSE, "debug_sound_at: %s %s (sound %ld)", name, unplaced ? "unplaced" : "placed", sound_index);
	{
		struct observer_result const *camera = observer_get_camera(0);

		error(_error_log, "debug_sound_at: %s %s at %.3f %.3f %.3f (sound %ld; camera 0 at %.3f %.3f %.3f; reach %.1f)",
			name, unplaced ? "unplaced" : "placed", x, y, z, sound_index,
			camera ? camera->position.x : 0.0f, camera ? camera->position.y : 0.0f,
			camera ? camera->position.z : 0.0f, sound_definition_get_maximum_distance(tag_index));
	}
}

/* a test's commands once a map has loaded (HALO_TEST_MAP_COMMANDS, a file
the game's fopen finds, as d:\sweep.txt in the data root): init.txt's run
before the map is. Each line is "<seconds> <command>", run when the game has
ticked that long since the load (camera_pose_map_commands_update, after the
scripts' update), as the console runs it: place the listener
(debug_camera_set), mute classes, play a sound (debug_sound_at). A script's
own (sleep) does not hold while the map loads, and a placed sound needs the
game running. Not set: nothing */
#define MAP_COMMANDS_MAXIMUM 64
static struct
{
	long count, next, ticks;
	long at[MAP_COMMANDS_MAXIMUM];
	char line[MAP_COMMANDS_MAXIMUM][256];
} map_commands;

void camera_pose_map_commands(void)
{
	char const *name = getenv("HALO_TEST_MAP_COMMANDS");
	char buffer[512];
	FILE *file;

	map_commands.count = map_commands.next = map_commands.ticks = 0;
	if (!name || !*name)
		return;
	file = fopen(name, "r");
	if (!file)
	{
		error(_error_log, "test map commands: no file %s", name);
		return;
	}
	while (map_commands.count < MAP_COMMANDS_MAXIMUM && fgets(buffer, sizeof(buffer), file))
	{
		float seconds;
		int used = 0;

		strtok(buffer, "\r\n");
		if (buffer[0] == ';' || sscanf(buffer, "%f %n", &seconds, &used) != 1 || !used || strlen(buffer + used) >= 256)
			continue;
		map_commands.at[map_commands.count] = (long)(seconds * 30.0f + 0.5f);
		strcpy(map_commands.line[map_commands.count], buffer + used);
		map_commands.count++;
	}
	fclose(file);
	error(_error_log, "test map commands: %ld from %s", map_commands.count, name);
}

/* each game tick: the test's commands whose time has come, in the file's order */
void camera_pose_map_commands_update(void)
{
	if (map_commands.next >= map_commands.count)
		return;
	map_commands.ticks++;
	while (map_commands.next < map_commands.count && map_commands.at[map_commands.next] <= map_commands.ticks)
	{
		char const *line = map_commands.line[map_commands.next++];

		/* "mute_except <class>": every other named class's gain to 0 at once,
		in C (the class's mixing and the rest of the chain still run) */
		if (strncmp(line, "mute_except ", 12) == 0)
		{
			extern char const *sound_class_names[51];
			short class_index;
			long muted = 0;

			for (class_index = 0; class_index < 51; class_index++)
			{
				char const *class_name = sound_class_names[class_index];

				if (class_name[0] && strcmp(class_name, line + 12) != 0)
				{
					sound_class_set_gain(class_name, 0.0f, 0);
					muted++;
				}
			}
			error(_error_log, "test map commands: tick %ld: %s (%ld classes muted)", map_commands.ticks, line, muted);
			continue;
		}
		error(_error_log, "test map commands: tick %ld: %s%s", map_commands.ticks, line,
			hs_compile_and_evaluate((char *)line) ? "" : " (refused)");
	}
}
