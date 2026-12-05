/*
LT2_BAKE_HOLD.C

The ray-traced lighting's bake behind the loading screen: a level is never
played on a bake under way (port/linux/vulkan/xgpu_vulkan_lt2_bake.c, "THE
LOADING SCREEN'S HOLD"). The bake takes what only a drawn level gives (its
light lists, its sky map, the ray-traced scene of its structure and placed
objects), so it begins with the level's first picture; where it is not read
from its file then, the loading screen stays up until the bake is whole:

- with the lighting on, the screen is not given back as the level's first
  picture is drawn (halo_loading_ready waits on lt2_bake_hold_deferring);
  once it is, the renderer is asked whether to hold (main.c,
  lt2_bake_hold_frame: xgpu_backend_lt2_bake_hold, after the picture's
  lighting is drawn); while it says so, the screen stays and the game goes
  on drawing its frames, which the host draws and does not show, the bake
  taking most of their GPU time; then the screen is given back as before,
  a frame later than with the lighting off;
- in a game of this machine alone (or a film's playback) the game's clock
  does not run meanwhile (lt2_bake_hold_seconds: no tick, no script, no AI;
  the players' controls read no time): the first tick after the hold is the
  one that came next, so a demo and the determinism gates play the same
  ticks as a run whose bake was read from its file;
- in a network game the clock runs as before: this machine's bake never
  holds the host or the other players. The level plays on while this
  player's screen holds, as for a slow map load: their player is in the
  game, idle unless they press something, until their screen comes up;
- the loading screen's line says "BAKING LIGHT n%" and the seconds left at
  the bake's pace so far (halo_loading_bake); the log says when it holds
  and when it lets go;
- it never hangs: the renderer lets the hold go after HALO_LT2_BAKE_HOLD
  seconds (300) or 20 s with no progress, and says so, the bake then going
  on as the level plays.

None where nothing is drawn or the lighting is off, no ray queries, the
bake read from its file (the renderer says no hold), a dedicated server,
or runs whose frames run fixed times (debug.frame_time, debug.fixed_step:
the tools' staged moments, whose frames are counted, which bake as they
play, as before).
*/

#include "cseries.h"
#include "game/game.h"
#include "main/main.h"

/* the platform layer's (port/linux/src/sdl_platform.c, xgpu_backend.h,
port_config.h) */
int halo_loading_map_shown(void);
void halo_loading_bake(float progress, unsigned long seconds_left);
void halo_loading_bake_end(void);
int xgpu_backend_lt2_bake_hold(float *progress, unsigned long *seconds_left);
double config_real(const char *name);
void platform_log(const char *format, ...);
int halo_server_mode(void);
int lt_lights_pass_on(void);
int halo_fixed_step(void);
unsigned long long SDL_GetTicksNS(void);

static struct
{
	/* (whether this load's first picture has asked yet; whether it holds) */
	boolean decided, held;
	unsigned long long began;
	short connection;
} lt2_bake_hold;

/* whether this frame's picture may hold the screen: a level's load (not
the menus' map), with the ray-traced lighting on, drawn by a run whose
frames are real time */
static boolean lt2_bake_hold_possible(
	void)
{
	static int fixed = -1;

	if (fixed < 0)
		fixed = config_real("debug.frame_time") > 0.0 || halo_fixed_step();
	return !fixed && !halo_server_mode() && halo_loading_map_shown() && lt_lights_pass_on() && !main_menu_is_loaded();
}

int lt2_bake_hold_deferring(
	void)
{
	if (!lt2_bake_hold_possible())
	{
		lt2_bake_hold.decided = lt2_bake_hold.held = FALSE;
		return FALSE;
	}
	return lt2_bake_hold.held || !lt2_bake_hold.decided;
}

int lt2_bake_hold_frame(
	void)
{
	float progress;
	unsigned long seconds_left;

	/* (the map's screen gone meanwhile: a new load, the game left) */
	if (!lt2_bake_hold_possible())
	{
		lt2_bake_hold.decided = lt2_bake_hold.held = FALSE;
		return FALSE;
	}
	lt2_bake_hold.decided = TRUE;
	if (xgpu_backend_lt2_bake_hold(&progress, &seconds_left))
	{
		if (!lt2_bake_hold.held)
		{
			lt2_bake_hold.held = TRUE;
			lt2_bake_hold.began = SDL_GetTicksNS();
			lt2_bake_hold.connection = game_connection();
			platform_log("lt2 bake hold: the loading screen held for the lighting's bake at tick %ld (%s)",
				game_time_get(), lt2_bake_hold.connection == _game_connection_local ||
				lt2_bake_hold.connection == _game_connection_film_playback ?
				"the game's clock stopped meanwhile" : "a network game: its clock runs on");
		}
		halo_loading_bake(progress, seconds_left);
		return TRUE;
	}
	if (lt2_bake_hold.held)
	{
		lt2_bake_hold.held = FALSE;
		halo_loading_bake_end();
		platform_log("lt2 bake hold: the screen given back after %.1f s, at tick %ld",
			(double)(SDL_GetTicksNS() - lt2_bake_hold.began) * 1.0e-9, game_time_get());
	}
	return FALSE;
}

float lt2_bake_hold_seconds(
	float seconds)
{
	if (lt2_bake_hold.held && (game_connection() == _game_connection_local ||
		game_connection() == _game_connection_film_playback))
	{
		return 0.0f;
	}
	return seconds;
}

int lt2_bake_hold_active(
	void)
{
	return lt2_bake_hold.held;
}
