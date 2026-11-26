/* goat_settings.inc: GOAT H1's Settings screen (display.goat_menus;
docs/menu_screens.md, "GOAT H1's Settings"), screens/goat_settings.xml, in
the place of Settings' first page as SETTINGS opens it (menu_screen.c's
screen_places). Included in menu_functions.c, after Settings' search, whose
statics it uses.

Its rows are settings_spec.inc's (tools/settings_spec.py): the tab's, each a
row of the settings pages' model (port/assets/menus/model/settings.xml) shown
where its condition holds (when=) and dimmed where its other does not
(enabled=), a heading over each section. A row's value is its setting's as
Settings shows it (settings_value: the change kept, else config.toml's or the
profile's), and a change is kept as the pages keep theirs (settings_pending),
for OK to write and apply as Settings' OK does, or for BACK to let go of, as
Settings' Cancel does. A row of a page's own (its buttons, its bindings) and
a link open that page. */

#include "settings_spec.h"
#include "settings_spec.inc"
#include "menu_scroll.h" /* port: port/linux/game/menu_scroll.c */
#include "menu_nav.h" /* port: port/linux/game/menu_nav.c */
#include "goat_help.inc" /* port: HELP's pages (user 2026-11-24 item 15) */

/* (menu_tags.c's: a screen opened from a widget as a handler's open opens
one, and back to the screen before) */
boolean menu_tags_open(struct widget_instance *widget, struct event_record *event, char const *screen,
	boolean *deleted);
void menu_tags_back(struct widget_instance *widget, struct event_record *event, boolean *deleted);

/* the most rows a tab lists, its headings with them */
#define GOAT_ROWS 192
/* the page GOAT H1's Settings takes the place of (menu_screen.c's), which
none of its rows opens */
#define GOAT_SETTINGS_PAGE "main_menu/settings_select/player_setup/player_profile_edit/video_settings/video_settings_screen"
/* a dimmed row's words, 0xRRGGBBAA */
#define GOAT_DIMMED_COLOR 0x808080FFUL
/* port: a choice of at least this many values opens its values in a list pop-up (goat_choice_listed, M5) */
#define GOAT_LIST_LEAST 5
/* port: the pill on a list's default value (R540, B4) */
#define GOAT_DEFAULT_BADGE "DEFAULT"
/* a row that opens a page's value: an arrow (U+203A, as a link's label ends) */
#define GOAT_OPENS "\342\200\272"

/* a row listed: its spec's (settings_spec_rows), and the model's row and
screen it shows; or a section's heading (spec NONE) */
struct goat_row
{
	short spec;
	char const *heading;
	struct halo_menu_model_screen const *screen;
	struct halo_menu_model_row const *row;
	/* port: a HELP page's row (goat_help.inc): its line + 1 (0: not one;
	spec NONE, heading NULL) */
	short help;
	/* port: a long group's expand row (R583): its group's slot in
	goat_expand + 1 (0: not one; spec NONE, heading the group's), the group's
	rows, whether it is open (SHOW FEWER) and whether a row it hides has a
	change waiting */
	short expand;
	short expand_count;
	boolean expand_open;
	boolean expand_edited;
};

static struct
{
	/* the tab shown (of settings_spec_tabs), and its rows this frame */
	short tab;
	struct goat_row rows[GOAT_ROWS];
	short count;
	/* the first row on the table, the row chosen; whether the focus goes on
	the first row (a tab opened) */
	short first, chosen;
	boolean refocus;
	/* the row chosen as a tab opens: its spec's index + 1 (0: the tab's
	first row; a dimmed row's A jumps to the row that dims it) */
	short jump;
	/* while a page a row opened is open: the changes kept as it opened and
	the profile being edited (a tab's page's own BACK and OK let go of every
	change and of the profile: goat_returned puts them back) */
	boolean away;
	struct settings_pending kept[SETTINGS_PENDING_COUNT];
	char kept_stored[SETTINGS_PENDING_COUNT][80];
	short kept_count;
	long profile_index;
	/* a slider's number being typed: its row listed + 1 (0: none), in the
	text field, or on a controller's on-screen keyboard (up), its words
	there */
	short typing;
	boolean keyboard_up;
	wchar_t keyboard_text[16];
	/* port: the table scrolling by the pixel (M5, menu_scroll.c): its
	offset, the row chosen in it, and the pointer over it; the row the
	engine's focus was put on last frame (a change: a click's or the
	pointer's) */
	struct menu_scroll scroll;
	short scroll_told;
	/* port: (M7 item 12: the pointer's place in the window last frame) */
	float pointer_was;
	/* port: the slider row whose value the pointer changed last, + 1 (0:
	none), while the pointer stays on it: the wheel steps its value there,
	elsewhere it scrolls (R581, menu_readout_wheel_takes) */
	short engaged;
	/* the row under the cursor (NONE: none), whichever device moved the
	focus last */
	short cursor_row;
	/* port: a click on a slider's bar, taken at once (user 2026-11-26 item
	7; before, it waited a double click's time, 2026-11-24 item 12): its
	row + 1 (0: none), and the slider's change before it, so that a double
	click puts that back before its number is typed (goat_undo_click) */
	short undo_row;
	boolean undo_had;
	char undo_value[80];
} goat;

static struct halo_menu_model_screen const *goat_model_screen(char const *name)
{
	struct halo_menu_model const *model = menu_engine_model();
	long index;

	for (index = 0; model && index < model->screen_count; index++)
	{
		if (model->screens[index].name && !strcmp(model->screens[index].name, name))
			return &model->screens[index];
	}
	return NULL;
}

/* whether a model's row's condition holds (when=, enabled=): its terms of
another row's value read from its page's model, as Settings' search reads
them (settings_search_term) */
static boolean goat_model_condition(struct halo_menu_model_screen const *screen, char const *condition)
{
	boolean holds;

	if (!condition || !*condition)
		return TRUE;
	settings_search.condition_screen = screen;
	holds = settings_condition(NULL, condition);
	settings_search.condition_screen = NULL;
	return holds;
}

/* port: (BACKLOG B3, one rule: a row is dimmed with its reason, never
hidden, unless this machine can never have it) the condition terms of a
state the player changes as the game runs, a row they hide shown dimmed as
another row's value hides one: its reason where the term must hold, and
where it must not. R638 (user 2026-11-26): the renderer's and the graphics
card's terms too, an upscaler or effect this machine cannot draw shown
greyed out with why (goat_state_reason: the support check's own reason,
where it knows one). B16 (user): a device's terms too, the gyro's, the
touchscreen's and the headset's, their rows greyed out with why; the VR tab
stays hidden without a headset (goat_keys). Other platforms' terms still
hide theirs */
static struct
{
	char const *term, *with, *without;
} const goat_state_terms[] =
{
	{ "in_game", "Only during a game.", "Main menu only." },
	{ "hdr", "Only on an HDR display, with HDR on in the system.", "Not on an HDR display." },
	{ "vrr_system", "Only while the system's variable refresh is on.",
		"Not while the system's variable refresh is on." },
	{ "weapon_held", "Only with a weapon held, during a game.", "Not with a weapon held." },
	{ "dlss_addon_installed", "Only with the DLSS add-on installed.", "Not with the DLSS add-on installed." },
	{ "temporal_upscale", "This graphics card or its driver cannot run AMD FSR.", "Not with AMD FSR." },
	{ "temporal_dlss", "Only with NVIDIA DLSS.", "Not with NVIDIA DLSS." },
	{ "dlss_addon_offer", "Only while the DLSS add-on can be downloaded.", "Not while the DLSS add-on is offered." },
	{ "temporal_metalfx", "Only with Apple's MetalFX.", "Not with Apple's MetalFX." },
	{ "soft_effects", "Only with the Vulkan renderer.", "Not with the Vulkan renderer." },
	{ "ray_queries", "Needs a graphics card and driver with ray tracing (Vulkan ray queries).",
		"Not with ray tracing." },
	{ "refresh_rates", "The system sets this display's refresh rate.", "Not where the refresh rate can be set." },
	{ "displays", "Only one display is connected.", "Not with more than one display." },
	{ "gyro", "Needs a controller with a gyro (motion sensor), connected.", "Not with a gyro controller." },
	{ "touch", "Only on a touchscreen.", "Not on a touchscreen." },
	{ "vr", "Only while playing in VR.", "Not while playing in VR." },
};

int halo_dlss_gpu(void); /* port/linux/src/d3d8_device.c */

/* a state term's reason (goat_state_terms'): where the support check knows
why, its own (NVIDIA DLSS's card or add-on, as its screen says; the Metal
renderer's ray tracing) */
static char const *goat_state_reason(short state, boolean not)
{
	char const *term = goat_state_terms[state].term;

	if (not)
		return goat_state_terms[state].without;
	if (!strcmp(term, "temporal_dlss") || !strcmp(term, "dlss_addon_offer"))
	{
		if (!halo_dlss_gpu())
			return "NVIDIA DLSS needs an NVIDIA graphics card.";
		if (!dlss_addon_pinned())
			return "This build has no DLSS add-on.";
	}
#if defined(HALO_METAL)
	if (!strcmp(term, "ray_queries"))
		return "The Metal renderer has no ray tracing yet.";
	if (!strcmp(term, "temporal_upscale"))
		return "Needs Apple's MetalFX, which this Mac does not have.";
#endif
	return goat_state_terms[state].with;
}

/* a condition term's place in goat_state_terms ("!" left off), NONE if it
is none of them */
static short goat_state_term(char const *term, unsigned long length)
{
	short index;

	for (index = 0; index < (short)(sizeof(goat_state_terms) / sizeof(goat_state_terms[0])); index++)
	{
		if (strlen(goat_state_terms[index].term) == length && !strncmp(goat_state_terms[index].term, term, length))
			return index;
	}
	return NONE;
}

/* whether a model's row's condition (when=) holds but for its terms of
another row's value ("<key>=<value>", "!" or not, as holding) and of the
game's state (goat_state_terms, as holding): a row only those hide is shown,
dimmed (ce10: WINDOW SIZE under BORDERLESS; B3: the benchmark's rows during
a game), a platform's hiding it still */
static boolean goat_model_shown(char const *condition)
{
	if (!condition || !*condition)
		return TRUE;
	while (*condition)
	{
		unsigned long length = (unsigned long)strcspn(condition, " ");
		char const *end = condition + length;
		boolean all = length > 0;

		while (condition < end)
		{
			unsigned long term = (unsigned long)strcspn(condition, "+ ");
			boolean not = *condition == '!';

			if (!memchr(condition, '=', term) && goat_state_term(condition + not, term - not) == NONE &&
				settings_condition_term(NULL, condition + not, term - not) == not)
			{
				all = FALSE;
			}
			condition += term;
			if (*condition == '+')
				condition++;
		}
		if (all)
			return TRUE;
		while (*condition == ' ')
			condition++;
	}
	return FALSE;
}

/* a spec row's model's row: the first of its keys (a platform's or an
add-on's each its own row) whose row is shown, or (loose) only another row's
value hides (goat_model_shown), NULL if none is */
static struct halo_menu_model_row const *goat_model_row_of(struct halo_menu_model_screen const *screen,
	char const *keys, boolean loose)
{
	struct halo_menu_model const *model = menu_engine_model();

	while (*keys)
	{
		unsigned long length = (unsigned long)strcspn(keys, " ");
		long index;

		for (index = 0; index < screen->row_count; index++)
		{
			struct halo_menu_model_row const *row = &model->rows[screen->first_row + index];

			if (row->key && strlen(row->key) == length && !strncmp(row->key, keys, length) &&
				(loose ? goat_model_shown(row->when) : goat_model_condition(screen, row->when)))
			{
				return row;
			}
		}
		keys += length;
		while (*keys == ' ')
			keys++;
	}
	return NULL;
}

/* a spec row's model's row: the first of its keys shown, else the first
only another row's value hides (shown dimmed: goat_row_dimmed), NULL if
none is (or its page's profile is not there) */
static struct halo_menu_model_row const *goat_model_row(struct halo_menu_model_screen const *screen,
	char const *keys)
{
	struct halo_menu_model_row const *row;

	if (!menu_engine_model() || !screen || (screen->profile && !player_ui_get_edit_player_profile()))
		return NULL;
	row = goat_model_row_of(screen, keys, FALSE);
	return row ? row : goat_model_row_of(screen, keys, TRUE);
}

/* whether a spec row's keys (space-separated) have the key */
static boolean goat_keys_share(char const *keys, char const *key)
{
	unsigned long length = (unsigned long)strlen(key);

	while (*keys)
	{
		unsigned long each = (unsigned long)strcspn(keys, " ");

		if (each == length && !strncmp(keys, key, length))
			return TRUE;
		keys += each;
		while (*keys == ' ')
			keys++;
	}
	return FALSE;
}

/* where a key is among a spec row's keys (space-separated), counted from 0
(NONE: not there); count: how many keys there are */
static short goat_key_place(char const *keys, char const *key, short *count)
{
	unsigned long length = (unsigned long)strlen(key);
	short place = NONE;

	*count = 0;
	while (*keys)
	{
		unsigned long each = (unsigned long)strcspn(keys, " ");

		if (place == NONE && each == length && !strncmp(keys, key, length))
			place = *count;
		(*count)++;
		keys += each;
		while (*keys == ' ')
			keys++;
	}
	return place;
}

/* a spec row's model row, NULL where the row is not shown or another spec
row of its page is the same row. A platform's or an add-on's variants of one
setting share their keys: where there are as many variants as keys, each
variant is its key's (in order), so the machine's row brings its own
variant's flags and words (the DLSS add-on's restart); otherwise the first
is the one listed */
static struct halo_menu_model_row const *goat_spec_row(short spec)
{
	struct settings_spec_row const *spec_row = &settings_spec_rows[spec];
	struct halo_menu_model_screen const *screen = goat_model_screen(spec_row->screen);
	struct halo_menu_model_row const *row = goat_model_row(screen, spec_row->row);
	short earlier, keys, variants = 0, place = 0;

	if (row && row->key && strchr(spec_row->row, ' '))
	{
		for (earlier = 0; earlier < settings_spec_row_count; earlier++)
		{
			struct settings_spec_row const *other = &settings_spec_rows[earlier];

			if (!strcmp(other->row, spec_row->row) && !strcmp(other->screen, spec_row->screen))
			{
				place += (short)(earlier < spec);
				variants++;
			}
		}
		if (variants > 1 && goat_key_place(spec_row->row, row->key, &keys) != NONE && variants == keys)
			return goat_key_place(spec_row->row, row->key, &keys) == place ? row : NULL;
	}
	for (earlier = 0; row && earlier < spec; earlier++)
	{
		struct settings_spec_row const *other = &settings_spec_rows[earlier];

		if (goat_keys_share(other->row, row->key) && !strcmp(other->screen, spec_row->screen) &&
			goat_model_row(screen, other->row) == row)
		{
			return NULL;
		}
	}
	return row;
}

/* (submenu pages: goat_submenu.inc's, the hooks at this file's end) */
#include "goat_submenu.inc"
static void goat_submenu_frame(void);
static void goat_list_tab(char const **section);
static boolean goat_link(struct goat_row const *listed);
static boolean goat_link_edited(struct goat_row const *listed);
static void goat_link_cell(struct goat_row const *listed, char const *column, struct menu_table_cell *cell);
static boolean goat_link_value(struct goat_row const *listed, char const *name, char *value, unsigned long size);
static boolean goat_link_action(struct goat_row const *listed, char const *name);
static boolean goat_submenu_back(void);
static boolean goat_in_submenu(void);

/* (notices and config honesty: goat_notice.inc's, the hooks at this file's end) */
#include "goat_notice.inc"
static void goat_notice_clear(void);
static void goat_notice_set(char const *text);
static boolean goat_not_saved_stay(boolean editing, long profile_index);
static boolean goat_notice_value(char const *name, char *value, unsigned long size);
static void goat_notice_help_first(char *value, unsigned long size);
static void goat_about_copy(void);
/* (report.c's: REPORT A PROBLEM's help, naming the build and the OS) */
void report_version_os_text(char *text, size_t size);
static void goat_help_more(struct goat_row const *listed, char const *name, char *value, unsigned long size);
static void goat_help_add(char *value, unsigned long size, char const *line);
static void goat_help_lit(char *value, unsigned long size);
boolean shield_color_named(char const *name, real_rgb_color *color); /* port: port/linux/game/shield_color.c */
static boolean goat_restart_stay(short restart, boolean editing, long profile_index);
static boolean goat_restart_value(char *value, unsigned long size);
static boolean goat_restart_now(void);

/* port: KEEP or REVERT (B7, goat_keep_revert.inc): a saved change to a
display row (SETTINGS_SPEC_KEEP_REVERT's) asks, its old values kept to write
back; REVERT, B or the countdown's end writes them back, KEEP lets them go,
and any other key gives the countdown more time */
#include "goat_keep_revert.inc"
#define GOAT_KEEP_SETTINGS 8
static struct
{
	struct goat_keep_revert countdown;
	struct settings_pending before[GOAT_KEEP_SETTINGS];
	short count;
	short controller;
	/* (asking; B posted as the countdown ran out; KEEP leaves Settings, or
	goes back from a page, as OK would have) */
	boolean up, posted, leave, submenu;
	/* (the last key that gave it more time: one press's, not each frame's
	it is held) */
	long extended_at;
} goat_keep;

/* before OK's writes: the old values of the display settings it changes,
each once (those it leaves as they are left out); their count */
static short goat_keep_take(void)
{
	short spec;

	goat_keep.count = 0;
	for (spec = 0; spec < settings_spec_row_count && goat_keep.count < GOAT_KEEP_SETTINGS; spec++)
	{
		struct halo_menu_model_row const *row = goat_spec_row(spec);
		char now[80];
		short pending, index;

		if (!(settings_spec_rows[spec].flags & SETTINGS_SPEC_KEEP_REVERT) || !row || !row->setting)
			continue;
		pending = settings_pending_find(row->setting);
		if (pending == NONE || !setting_text(row->setting, now, sizeof(now), FALSE) ||
			!strcmp(now, settings_pending.entries[pending].value))
		{
			continue;
		}
		for (index = 0; index < goat_keep.count && strcmp(goat_keep.before[index].name, row->setting); index++)
			;
		if (index < goat_keep.count)
			continue;
		snprintf(goat_keep.before[index].name, sizeof(goat_keep.before[index].name), "%s", row->setting);
		snprintf(goat_keep.before[index].value, sizeof(goat_keep.before[index].value), "%s", now);
		goat_keep.count++;
	}
	return goat_keep.count;
}

/* after OK's writes: the question opened over widget's screen (FALSE: it
could not be, the change kept as before), the profile edited again while it
asks; leave: KEEP goes on as OK would have (back from a page, or out of
Settings) */
static boolean goat_keep_open(struct widget_instance *widget, struct event_record *event, boolean leave,
	boolean editing, long profile_index, int *deleted)
{
	boolean widget_deleted = FALSE;

	goat_keep_revert_begin(&goat_keep.countdown, GOAT_KEEP_REVERT_DEFAULT_MS);
	goat_keep.controller = widget->local_player_index;
	goat_keep.up = TRUE;
	goat_keep.posted = FALSE;
	goat_keep.extended_at = 0;
	goat_keep.submenu = leave && goat_in_submenu();
	goat_keep.leave = leave && !goat_keep.submenu;
	if (editing && !player_ui_get_edit_player_profile())
		player_ui_begin_editing_profile(profile_index);
	if (!menu_tags_open(widget, event, "screens/goat_keep", &widget_deleted))
	{
		platform_log("menus: GOAT settings: there is no screen screens/goat_keep");
		goat_keep.up = FALSE;
	}
	else
		platform_log("menus: GOAT settings: %d display changes: KEEP or REVERT", (int)goat_keep.count);
	if (deleted)
		*deleted = widget_deleted;
	return goat_keep.up;
}

/* each frame it is drawn: its countdown started as it is first seen, and B
posted once as it runs out (B is its REVERT: the screen's back) */
void pc_menu_goat_keep_frame(struct widget_instance *screen)
{
	long now = (long)ui_widget_port_milliseconds();

	(void)screen;
	if (!goat_keep.up)
		return;
	goat_keep_revert_landed(&goat_keep.countdown, now);
	if (goat_keep_revert_update(&goat_keep.countdown, now) == GOAT_KEEP_REVERT_REVERTED && !goat_keep.posted)
	{
		goat_keep.posted = TRUE;
		platform_log("menus: GOAT settings: KEEP or REVERT ran out");
		ui_widget_port_post_button(goat_keep.controller, BUTTON_B);
	}
}

/* a key on it: any but A and B gives the countdown more time, once a press
(a held key's repeats within GOAT_KEEP_REVERT_GUARD_MS of the last give
none); the engine takes them all as ever */
int pc_menu_goat_keep_key(short controller, int key)
{
	long now = (long)ui_widget_port_milliseconds();

	if (goat_keep.up)
	{
		goat_keep.controller = controller;
		if (key != MENU_SCREEN_KEY_A && key != MENU_SCREEN_KEY_B &&
			(!goat_keep.extended_at || now - goat_keep.extended_at >= GOAT_KEEP_REVERT_GUARD_MS))
		{
			goat_keep.extended_at = now;
			goat_keep_revert_input(&goat_keep.countdown, now, GOAT_KEEP_REVERT_EXTEND);
		}
		else if (key != MENU_SCREEN_KEY_A && key != MENU_SCREEN_KEY_B)
			goat_keep.extended_at = now;
	}
	return MENU_SCREEN_KEY_FREE;
}

/* goat.keep_text, goat.keep_revert and goat.keep_bar: its words, REVERT's
seconds, and its bar's thousandths */
static boolean goat_keep_value(char const *name, char *value, unsigned long size)
{
	long now = (long)ui_widget_port_milliseconds();
	boolean waiting = goat_keep.countdown.state == GOAT_KEEP_REVERT_WAITING;
	long seconds = waiting ? goat_keep.countdown.timer_ms / 1000L : goat_keep_revert_seconds(&goat_keep.countdown, now);

	if (strncmp(name, "goat.keep_", 10))
		return FALSE;
	if (!strcmp(name, "goat.keep_text"))
		snprintf(value, size, "The display goes back as it was in %ld second%s unless you keep it.", seconds,
			seconds == 1 ? "" : "s");
	else if (!strcmp(name, "goat.keep_revert"))
		snprintf(value, size, "REVERT (%ld)", seconds);
	else if (!strcmp(name, "goat.keep_bar"))
		snprintf(value, size, "%ld", waiting ? 1000L : goat_keep_revert_bar(&goat_keep.countdown, now));
	return TRUE;
}

/* KEEP and REVERT (B too): taken once past its guard; REVERT's writes the
old values back and stays on Settings, saying so; KEEP's goes on as OK */
static boolean goat_keep_action(struct widget_instance *widget, struct event_record *event, char const *name,
	int *deleted)
{
	short local_player_index = widget->local_player_index;
	boolean widget_deleted = FALSE;
	enum goat_keep_revert_state state;
	short index;

	if (!goat_keep.up)
	{
		menu_tags_back(widget, event, &widget_deleted);
		*deleted = widget_deleted;
		return TRUE;
	}
	state = goat_keep_revert_input(&goat_keep.countdown, (long)ui_widget_port_milliseconds(),
		!strcmp(name, "goat keep") ? GOAT_KEEP_REVERT_KEEP : GOAT_KEEP_REVERT_REVERT);
	if (state != GOAT_KEEP_REVERT_KEPT && state != GOAT_KEEP_REVERT_REVERTED)
		return TRUE;
	goat_keep.up = FALSE;
	menu_tags_back(widget, event, &widget_deleted);
	*deleted = widget_deleted;
	if (state == GOAT_KEEP_REVERT_REVERTED)
	{
		for (index = 0; index < goat_keep.count; index++)
		{
			if (setting_write(goat_keep.before[index].name, goat_keep.before[index].value))
				platform_log("menus: %s = %s (reverted)", goat_keep.before[index].name, goat_keep.before[index].value);
			else
				platform_log("menus: could not set %s back", goat_keep.before[index].name);
		}
		platform_display_apply();
		goat_notice_set("DISPLAY CHANGE REVERTED");
		platform_log("menus: GOAT settings: %d display changes reverted", (int)goat_keep.count);
		ui_play_audio_feedback_sound(SOUND_BACK);
		goat.refocus = TRUE;
		return TRUE;
	}
	platform_log("menus: GOAT settings: %d display changes kept", (int)goat_keep.count);
	ui_play_audio_feedback_sound(SOUND_CURSOR);
	if (goat_keep.submenu)
		return goat_submenu_back();
	if (goat_keep.leave)
	{
		struct widget_instance *settings = ui_widget_port_active_screen(local_player_index);

		player_ui_end_editing_profile();
		if (settings)
			menu_tags_back(settings, event, &widget_deleted);
	}
	return TRUE;
}

/* a spec row listed, after its section's heading where it is the first of
its section (QUICK's under none) */
static void goat_list_add(short spec, char const **section)
{
	struct settings_spec_row const *spec_row = &settings_spec_rows[spec];
	struct halo_menu_model_screen const *screen = goat_model_screen(spec_row->screen);
	struct halo_menu_model_row const *row = goat_spec_row(spec);
	struct goat_row *listed;

	if (!row || goat.count >= GOAT_ROWS - 1)
		return;
	if (section && spec_row->section[0] && (!*section || strcmp(*section, spec_row->section)))
	{
		listed = &goat.rows[goat.count++];
		listed->spec = NONE;
		listed->heading = spec_row->section;
		listed->screen = NULL;
		listed->row = NULL;
		*section = spec_row->section;
	}
	listed = &goat.rows[goat.count++];
	listed->spec = spec;
	listed->heading = NULL;
	listed->screen = screen;
	listed->row = row;
}

/* port: the rows pinned (user 2026-11-24 items 16 and 17): their spec ids in
display.menu_pins, space-separated, in the order pinned, read again as the
settings change; PINNED (settings_spec_tabs' first) lists them, shown only
while one is (goat.pins). While PINNED is shown its rows stay as they were as
it was shown, a row unpinned there kept in its place, its mark hollow, until
another tab is (or Settings opens again): a slip undone where it was made */
#define GOAT_PINS 64
unsigned long config_changes(void); /* port: port/linux/src/port_config.c */

static struct
{
	short pinned[GOAT_PINS], pinned_count;
	short listed[GOAT_PINS], listed_count;
	unsigned long changes;
	boolean known, held;
} goat_pins;

static boolean goat_pins_has(short spec)
{
	short index;

	for (index = 0; index < goat_pins.pinned_count; index++)
	{
		if (goat_pins.pinned[index] == spec)
			return TRUE;
	}
	return FALSE;
}

static void goat_pins_read(void)
{
	char const *text;

	if (goat_pins.known && goat_pins.changes == config_changes())
		return;
	goat_pins.known = TRUE;
	goat_pins.changes = config_changes();
	goat_pins.pinned_count = 0;
	for (text = config_string("display.menu_pins"); *text && goat_pins.pinned_count < GOAT_PINS; )
	{
		char id[16];
		unsigned long length = 0;
		short spec;

		while (*text == ' ' || *text == ',')
			text++;
		while (text[length] && text[length] != ' ' && text[length] != ',')
			length++;
		if (!length)
			break;
		snprintf(id, sizeof(id), "%.*s", (int)MIN(length, sizeof(id) - 1), text);
		text += length;
		for (spec = 0; spec < settings_spec_row_count && strcmp(settings_spec_rows[spec].id, id); spec++)
			;
		if (spec < settings_spec_row_count && !goat_pins_has(spec))
			goat_pins.pinned[goat_pins.pinned_count++] = spec;
	}
}

/* (PINNED's rows this frame: the pins, held as they were while it is shown) */
static void goat_pins_list(void)
{
	short index;

	goat_pins_read();
	if (goat.tab == 0 && goat_pins.held)
		return;
	for (index = 0; index < goat_pins.pinned_count; index++)
		goat_pins.listed[index] = goat_pins.pinned[index];
	goat_pins.listed_count = goat_pins.pinned_count;
	goat_pins.held = goat.tab == 0;
}

/* (whether PINNED is shown: a row pinned, or its rows held while it is) */
static boolean goat_pins_shown(void)
{
	goat_pins_list();
	return goat_pins.pinned_count > 0 || (goat.tab == 0 && goat_pins.listed_count > 0);
}

/* (a row pinned, or unpinned: written at once, as a pin is no setting that
waits for OK) */
static void goat_pin_switch(short spec)
{
	char text[GOAT_PINS * 8];
	boolean was;
	short index;

	goat_pins_read();
	was = goat_pins_has(spec);
	text[0] = 0;
	for (index = 0; index < goat_pins.pinned_count; index++)
	{
		if (goat_pins.pinned[index] != spec)
			snprintf(text + strlen(text), sizeof(text) - strlen(text), "%s%s", text[0] ? " " : "",
				settings_spec_rows[goat_pins.pinned[index]].id);
	}
	if (!was)
		snprintf(text + strlen(text), sizeof(text) - strlen(text), "%s%s", text[0] ? " " : "", settings_spec_rows[spec].id);
	if (!config_write("display.menu_pins", text))
		platform_log("menus: GOAT settings: the pins not written");
	goat_pins_read();
}

/* the tab's rows, as they are this frame */
/* port: HELP (user 2026-11-24 item 15): the pages of goat_help.inc, linked
as a web page's are. TOPICS first; A on a row with a link opens its page,
B goes back a page, on the row that opened it; another tab, or Settings
opening again, starts at TOPICS */
#define GOAT_HELP_DEPTH 8

static struct
{
	/* the pages open past TOPICS (goat_help_pages_all's), and the row (its
	line + 1) each was opened from */
	short stack[GOAT_HELP_DEPTH];
	short from[GOAT_HELP_DEPTH];
	short depth;
	/* the row chosen as the page shows (its line + 1; 0: its first) */
	short jump;
} goat_help;

/* HELP's tab (settings_spec_tabs'; NONE: none) */
static short goat_help_tab(void)
{
	static short tab = -2;
	short index;

	if (tab == -2)
	{
		tab = NONE;
		for (index = 0; index < settings_spec_tab_count; index++)
		{
			if (!_stricmp(settings_spec_tabs[index], "HELP"))
				tab = index;
		}
	}
	return tab;
}

static boolean goat_help_shown(void)
{
	return goat_help_tab() != NONE && goat.tab == goat_help_tab();
}

static struct goat_help_page const *goat_help_page(void)
{
	return &goat_help_pages_all[goat_help.depth ? goat_help.stack[goat_help.depth - 1] : 0];
}

/* a row listed's HELP line (NULL: not one) */
static struct goat_help_line const *goat_help_line_at(short index)
{
	if (index < 0 || index >= goat.count || !goat.rows[index].help)
		return NULL;
	return &goat_help_page()->lines[goat.rows[index].help - 1];
}

/* whether a row listed is a section's heading (not a setting's row, a
link's or a HELP line) */
static boolean goat_row_heading(short index)
{
	return goat.rows[index].spec == NONE && !goat.rows[index].help && !goat.rows[index].expand;
}

/* port: long groups (R583, user 2026-11-26): a group of more than
GOAT_EXPAND_MOST rows (a heading's rows, links among them; PINNED's all) shows
its first GOAT_EXPAND_SHOWN and an expand row, SHOW ALL (N), that A, Enter or
Space opens to every row, the row then at its end SHOW FEWER. The groups open
are kept while Settings is open (by tab, page and heading); a jump to a row
past the first ones, or Settings opening again on one, opens its group */
#define GOAT_EXPAND_MOST 12
#define GOAT_EXPAND_SHOWN 8
#define GOAT_EXPAND_GROUPS 16

static struct
{
	struct
	{
		short tab;
		char const *page, *heading;
	} open[GOAT_EXPAND_GROUPS];
	short count;
} goat_expand;

static boolean goat_expand_same(char const *a, char const *b)
{
	return (!a || !a[0]) ? (!b || !b[0]) : (b && !strcmp(a, b));
}

/* (a group's slot, its tab's, page's (a submenu's name, NULL on a tab's
page) and heading's; NONE where it is not open and add is FALSE) */
static short goat_expand_slot(char const *page, char const *heading, boolean add)
{
	short index;

	for (index = 0; index < goat_expand.count; index++)
	{
		if (goat_expand.open[index].tab == goat.tab && goat_expand_same(goat_expand.open[index].page, page) &&
			goat_expand_same(goat_expand.open[index].heading, heading))
		{
			return index;
		}
	}
	if (!add || goat_expand.count >= GOAT_EXPAND_GROUPS)
		return NONE;
	goat_expand.open[goat_expand.count].tab = goat.tab;
	goat_expand.open[goat_expand.count].page = page;
	goat_expand.open[goat_expand.count].heading = heading;
	return goat_expand.count++;
}

static boolean goat_spec_pending(short spec);
static boolean goat_row_edited(struct goat_row const *listed);
static char const *goat_expand_page(void);
static char const *goat_nav_wanted(void);
static void goat_list(void);

/* (the rows listed this frame, each long group's past its first ones let go
of, an expand row after; jump, a spec's index + 1, and wanted, a row's id
(goat_nav.memory's), open the group they are in) */
static void goat_expand_list(short jump, char const *wanted)
{
	struct goat_row rows[GOAT_ROWS];
	char const *page = goat_expand_page();
	short count = goat.count, from = 0, index;

	memcpy(rows, goat.rows, sizeof(rows));
	goat.count = 0;
	while (from < count)
	{
		short begin = from, end, slot;
		char const *heading = NULL;
		boolean open, edited = FALSE;

		/* (a heading, then its rows to the next heading) */
		if (rows[from].spec == NONE && !rows[from].help)
		{
			heading = rows[from].heading;
			goat.rows[goat.count++] = rows[from++];
			begin = from;
		}
		for (end = begin; end < count && !(rows[end].spec == NONE && !rows[end].help); end++)
			;
		from = end;
		if (end - begin <= GOAT_EXPAND_MOST)
		{
			for (index = begin; index < end; index++)
				goat.rows[goat.count++] = rows[index];
			continue;
		}
		for (index = (short)(begin + GOAT_EXPAND_SHOWN); index < end; index++)
		{
			struct goat_row const *row = &rows[index];

			if ((jump && row->spec == jump - 1) || (wanted && row->spec != NONE &&
				!strcmp(wanted, row->heading ? row->heading : settings_spec_rows[row->spec].id)))
			{
				goat_expand_slot(page, heading, TRUE);
			}
			if (row->spec != NONE && row->row && goat_row_edited(row))
				edited = TRUE;
		}
		slot = goat_expand_slot(page, heading, FALSE);
		open = slot != NONE;
		for (index = begin; index < (open ? end : begin + GOAT_EXPAND_SHOWN) && goat.count < GOAT_ROWS - 1; index++)
			goat.rows[goat.count++] = rows[index];
		if (goat.count >= GOAT_ROWS)
			continue;
		memset(&goat.rows[goat.count], 0, sizeof(goat.rows[goat.count]));
		goat.rows[goat.count].spec = NONE;
		goat.rows[goat.count].heading = heading;
		goat.rows[goat.count].expand = (short)(open ? slot + 1 : GOAT_EXPAND_GROUPS + 1);
		goat.rows[goat.count].expand_count = (short)(end - begin);
		goat.rows[goat.count].expand_open = open;
		goat.rows[goat.count].expand_edited = !open && edited;
		goat.count++;
	}
}

/* a row listed's expand row (NULL: not one) */
static struct goat_row const *goat_expand_at(short index)
{
	return index >= 0 && index < goat.count && goat.rows[index].expand ? &goat.rows[index] : NULL;
}

static void goat_expand_words(struct goat_row const *listed, char *text, unsigned long size)
{
	if (listed->expand_open)
		snprintf(text, size, "SHOW FEWER");
	else
		snprintf(text, size, "SHOW ALL (%d)", (int)listed->expand_count);
}

/* an expand row's cells: its words, its plate's bar while a row it hides
has a change waiting */
static void goat_expand_cell(struct goat_row const *listed, char const *column, struct menu_table_cell *cell)
{
	char text[48];

	cell->edited = (short)listed->expand_edited;
	if (strcmp(column, "label"))
		return;
	goat_expand_words(listed, text, sizeof(text));
	halo_menus_utf16(text, cell->text, MENU_TABLE_TEXT_LENGTH);
}

/* the chosen expand row's goat.* bindings (TRUE where they are its own) */
static boolean goat_expand_value(char const *name, char *value, unsigned long size)
{
	struct goat_row const *listed = goat_expand_at(goat.chosen);
	char const *group;

	if (!listed)
		return FALSE;
	group = listed->heading && listed->heading[0] ? listed->heading : "this list";
	if (!strcmp(name, "goat.title"))
		goat_expand_words(listed, value, size);
	else if (!strcmp(name, "goat.help"))
	{
		if (listed->expand_open)
			snprintf(value, size, "Shows the first %d rows of %s again.", GOAT_EXPAND_SHOWN, group);
		else
			snprintf(value, size, "Shows all %d rows of %s.", (int)listed->expand_count, group);
	}
	else if (!strcmp(name, "goat.crumb") || !strcmp(name, "goat.edited"))
		value[0] = 0;
	else
		return FALSE;
	return TRUE;
}

/* A on an expand row: its group opened, the focus on the first row it
showed; or shut, the focus on it (TRUE: an expand row's, done) */
static boolean goat_expand_toggle(short index)
{
	struct goat_row const *listed = goat_expand_at(index);
	short slot, at, begin;
	char const *heading;
	boolean was_open;

	if (!listed)
		return FALSE;
	slot = (short)(listed->expand - 1);
	heading = listed->heading;
	was_open = listed->expand_open;
	for (begin = index; begin > 0 && !goat_row_heading((short)(begin - 1)); begin--)
		;
	if (was_open)
	{
		/* (shut: the slot let go of, the rest moved down) */
		for (at = slot; at + 1 < goat_expand.count; at++)
			goat_expand.open[at] = goat_expand.open[at + 1];
		goat_expand.count--;
		at = (short)(begin + GOAT_EXPAND_SHOWN);
	}
	else
	{
		goat_expand_slot(goat_expand_page(), heading, TRUE);
		at = index;
	}
	platform_log("menus: GOAT settings: %s %s", heading ? heading : "PINNED",
		was_open ? "shows its first rows" : "shows all its rows");
	goat_list();
	if (at < goat.count)
	{
		goat.scroll.chosen = at;
		menu_scroll_reveal(&goat.scroll, at);
	}
	ui_play_audio_feedback_sound(SOUND_CURSOR);
	return TRUE;
}

/* the page's rows: its title, then its lines */
static void goat_help_list(void)
{
	struct goat_help_page const *page = goat_help_page();
	short index;

	goat.rows[goat.count].spec = NONE;
	goat.rows[goat.count++].heading = page->title;
	for (index = 0; index < page->count && goat.count < GOAT_ROWS - 1; index++)
	{
		goat.rows[goat.count].spec = NONE;
		goat.rows[goat.count++].help = (short)(index + 1);
	}
}

/* the row a jump back chooses (fallback if there is none) */
static short goat_help_jump_row(short fallback)
{
	short index;

	for (index = 0; goat_help.jump && index < goat.count; index++)
	{
		if (goat.rows[index].help == goat_help.jump)
			return index;
	}
	return fallback;
}

static void goat_help_reset(void)
{
	goat_help.depth = 0;
	goat_help.jump = 0;
}

/* A on a HELP row: its link's page opened (TRUE: a HELP row's, done) */
static boolean goat_help_open(short index)
{
	struct goat_help_line const *line = goat_help_line_at(index);
	short page;

	if (!line)
		return FALSE;
	if (!line->link)
		return TRUE;
	for (page = 0; page < (short)NUMBEROF(goat_help_pages_all); page++)
	{
		if (!strcmp(goat_help_pages_all[page].id, line->link))
			break;
	}
	if (page >= (short)NUMBEROF(goat_help_pages_all) || goat_help.depth >= GOAT_HELP_DEPTH)
		return TRUE;
	goat_help.from[goat_help.depth] = goat.rows[index].help;
	goat_help.stack[goat_help.depth++] = page;
	goat_help.jump = 0;
	goat.refocus = TRUE;
	platform_log("menus: GOAT settings: help page %s", goat_help_pages_all[page].id);
	ui_play_audio_feedback_sound(SOUND_CURSOR);
	return TRUE;
}

/* B on a HELP page past TOPICS: back a page, on the row that opened it */
static boolean goat_help_back(void)
{
	if (!goat_help_shown() || !goat_help.depth)
		return FALSE;
	goat_help.depth--;
	goat_help.jump = goat_help.from[goat_help.depth];
	goat.refocus = TRUE;
	platform_log("menus: GOAT settings: help page %s", goat_help_page()->id);
	ui_play_audio_feedback_sound(SOUND_BACK);
	return TRUE;
}

/* a HELP row's cells: its words, and a link's arrow */
static void goat_help_cell(short index, char const *column, struct menu_table_cell *cell)
{
	struct goat_help_line const *line = goat_help_line_at(index);
	char text[96];

	if (!line)
		return;
	if (!strcmp(column, "label"))
		snprintf(text, sizeof(text), "%s", line->label);
	else if (!strcmp(column, "value") && line->link)
	{
		snprintf(text, sizeof(text), "%s", GOAT_OPENS);
		cell->opens = MENU_TABLE_OPENS_PAGE;
	}
	else
		return;
	halo_menus_utf16(text, cell->text, MENU_TABLE_TEXT_LENGTH);
}

/* the chosen HELP row's goat.* bindings (TRUE where they are its own) */
static boolean goat_help_value(char const *name, char *value, unsigned long size)
{
	struct goat_help_line const *line = goat_help_line_at(goat.chosen);

	if (!line)
		return FALSE;
	if (!strcmp(name, "goat.title"))
		snprintf(value, size, "%s", line->label);
	else if (!strcmp(name, "goat.crumb"))
		snprintf(value, size, "HELP \342\200\272 %s", goat_help_page()->title);
	else if (!strcmp(name, "goat.help"))
		snprintf(value, size, "%s", line->text);
	else if (!strcmp(name, "goat.edited"))
		value[0] = 0;
	else
		return FALSE;
	return TRUE;
}

static void goat_list(void)
{
	char const *section = NULL;
	short index;

	goat.count = 0;
	memset(goat.rows, 0, sizeof(goat.rows));
	goat_pins_list();
	if (goat_help_shown())
	{
		goat_help_list();
		return;
	}
	if (goat.tab == 0)
	{
		for (index = 0; index < goat_pins.listed_count; index++)
			goat_list_add(goat_pins.listed[index], NULL);
	}
	else
		goat_list_tab(&section);
	/* (R583: long groups shut; a jump, or Settings opening again on its tab,
	opens the group its row is in) */
	goat_expand_list(goat.refocus ? goat.jump : 0, goat.refocus ? goat_nav_wanted() : NULL);
}

static struct goat_row const *goat_row_at(short index)
{
	return index >= 0 && index < goat.count && goat.rows[index].spec != NONE ? &goat.rows[index] : NULL;
}

/* whether a row listed is dimmed: its row not enabled (enabled=), or
another row's value hiding it (when=, goat_model_row's second pass) */
static boolean goat_row_dimmed(struct goat_row const *listed)
{
	if (goat_link(listed))
		return FALSE;
	return (listed->row->enabled && !goat_model_condition(listed->screen, listed->row->enabled)) ||
		(listed->row->when && !goat_model_condition(listed->screen, listed->row->when)) ||
		(settings_spec_rows[listed->spec].enabled &&
			!goat_model_condition(listed->screen, settings_spec_rows[listed->spec].enabled));
}

/* whether a row listed has a change waiting (C15's marker) */
static boolean goat_row_edited(struct goat_row const *listed)
{
	if (goat_link(listed))
		return goat_link_edited(listed);
	return listed->row->setting && settings_pending_find(listed->row->setting) != NONE;
}

/* whether a spec row's setting has a change waiting (its page's row looked
up alone: a row listed twice is the one setting) */
static boolean goat_spec_pending(short spec)
{
	struct settings_spec_row const *spec_row = &settings_spec_rows[spec];
	struct halo_menu_model_row const *row = goat_model_row(goat_model_screen(spec_row->screen), spec_row->row);

	return row && row->setting && settings_pending_find(row->setting) != NONE;
}

/* the tabs (of settings_spec_tabs) with a row with a change waiting, in one
pass (PINNED's its rows'), the first most of them; none while nothing waits */
static void goat_tabs_edited(boolean *edited, short most)
{
	short index;

	for (index = 0; index < most; index++)
		edited[index] = FALSE;
	if (!settings_pending.count || most < 1)
		return;
	goat_pins_list();
	for (index = 0; index < goat_pins.listed_count && !edited[0]; index++)
		edited[0] = goat_spec_pending(goat_pins.listed[index]);
	for (index = 0; index < settings_spec_row_count; index++)
	{
		short tab = settings_spec_rows[index].tab;

		if (tab > 0 && tab < most && !edited[tab])
			edited[tab] = goat_spec_pending(index);
	}
}

/* the changes waiting that apply when the game restarts (C19's legend):
the settings of the listed spec rows marked so that have one, each once
(two rows of one setting one change) */
static short goat_restart_pending(void)
{
	short index, count = 0, seen[16];

	for (index = 0; settings_pending.count && index < settings_spec_row_count; index++)
	{
		struct settings_spec_row const *spec_row = &settings_spec_rows[index];
		struct halo_menu_model_row const *row;
		short pending, earlier;

		if (!(spec_row->flags & SETTINGS_SPEC_RESTART))
			continue;
		row = goat_spec_row(index);
		pending = (short)(row && row->setting ? settings_pending_find(row->setting) : NONE);
		for (earlier = 0; pending != NONE && earlier < count; earlier++)
		{
			if (seen[earlier] == pending)
				pending = NONE;
		}
		if (pending != NONE && count < (short)(sizeof(seen) / sizeof(seen[0])))
			seen[count++] = pending;
	}
	return count;
}

/* the spec row that dims a row (the first of its greyed_by; a row another's
value hides, shown dimmed, its hidden_by's), NONE if none */
static short goat_dimmed_by(struct goat_row const *listed)
{
	char const *ids = settings_spec_rows[listed->spec].greyed_by;
	short first = NONE;

	if ((!ids || !*ids) && listed->row->when && !goat_model_condition(listed->screen, listed->row->when))
		ids = settings_spec_rows[listed->spec].hidden_by;

	/* (of a setting's variants, the one this machine lists) */
	while (ids && *ids)
	{
		unsigned long length = (unsigned long)strcspn(ids, " ");
		short index;

		for (index = 0; index < settings_spec_row_count; index++)
		{
			char const *id = settings_spec_rows[index].id;

			if (strlen(id) == length && !strncmp(id, ids, length))
			{
				if (goat_spec_row(index))
					return index;
				if (first == NONE)
					first = index;
				break;
			}
		}
		ids += length;
		while (*ids == ' ')
			ids++;
	}
	return first;
}

/* a dimmed row's reason where the spec gives none (BACKLOG B3: every dimmed
row names what unlocks it): the first of its condition's terms of another
row's value that fails ("Only with DISPLAY MODE WINDOWED.", "Not with VSYNC
ON."), else the row that dims it ("Depends on UPSCALER."); "" if neither */
static void goat_dimmed_reason(struct goat_row const *listed, char *text, unsigned long size)
{
	struct halo_menu_model const *model = menu_engine_model();
	char const *spec = settings_spec_rows[listed->spec].enabled;
	/* (the failing one of the model's enabled, GOAT's own, the model's when) */
	char const *condition = listed->row->enabled && !goat_model_condition(listed->screen, listed->row->enabled) ?
		listed->row->enabled : spec && !goat_model_condition(listed->screen, spec) ? spec : listed->row->when;
	char const *label;
	short by;

	text[0] = 0;
	while (model && condition && *condition)
	{
		unsigned long term = (unsigned long)strcspn(condition, "+ ");
		char const *equals = memchr(condition, '=', term);
		char one[96], key[64], word[64];
		boolean not = *condition == '!';
		short state = equals ? NONE : goat_state_term(condition + not, term - not);

		/* (a term of the game's state that fails: its reason, B3) */
		if (state != NONE && term < sizeof(one))
		{
			memcpy(one, condition, term);
			one[term] = 0;
			if (!goat_model_condition(listed->screen, one))
			{
				snprintf(text, size, "%s", goat_state_reason(state, not));
				return;
			}
		}
		if (equals && term < sizeof(one))
		{
			unsigned long key_length = (unsigned long)(equals - condition) - not;
			struct halo_menu_model_row const *row;

			memcpy(one, condition, term);
			one[term] = 0;
			snprintf(key, sizeof(key), "%.*s", (int)key_length, condition + not);
			row = goat_model_row_of(listed->screen, key, TRUE);
			if (row && row->label && key_length < sizeof(key) && !goat_model_condition(listed->screen, one))
			{
				char const *wanted = equals + 1;
				long choice;

				snprintf(word, sizeof(word), "%.*s", (int)(term - (unsigned long)(wanted - condition)), wanted);
				for (choice = 0; choice < row->choice_count; choice++)
				{
					struct halo_menu_model_choice const *shown = &model->choices[row->first_choice + choice];

					if (shown->value && shown->shown && settings_values_same(shown->value, word))
					{
						snprintf(word, sizeof(word), "%s", shown->shown);
						break;
					}
				}
				if (choice == row->choice_count && (!strcmp(word, "true") || !strcmp(word, "false")))
					snprintf(word, sizeof(word), "%s", !strcmp(word, "true") ? "ON" : "OFF");
				/* (the GOAT row's label, the spec's, where it lists the row) */
				label = row->label;
				for (by = 0; by < settings_spec_row_count; by++)
				{
					if (!strcmp(settings_spec_rows[by].screen, listed->screen->name) &&
						goat_keys_share(settings_spec_rows[by].row, key))
					{
						label = settings_spec_rows[by].label;
						break;
					}
				}
				snprintf(text, size, "%s %s %s.", not ? "Not with" : "Only with", label, word);
				return;
			}
		}
		condition += term;
		while (*condition == '+' || *condition == ' ')
			condition++;
	}
	by = goat_dimmed_by(listed);
	if (by != NONE)
		snprintf(text, size, "Depends on %s.", settings_spec_rows[by].label);
}

/* (CE-STYLE C38) the sticks' dead zones' STICK TEST, -2, their default here
(port/linux/src/stick_dead_zone.inc): a choice before the stock ones, the
value of one the player has not set; -1 the game's own, RETAIL */
#define GOAT_STICK_TEST "-2"
#define GOAT_STICK_RETAIL "-1"

static boolean goat_stick_dead_zone(char const *name)
{
	return !strcmp(name, "input.left_stick_dead_zone") || !strcmp(name, "input.right_stick_dead_zone");
}

/* a stick's dead zone's help here: its own (the stock screen's), its
default's sentence (the game's own) the one STICK TEST has in its place
(stick_dead_zone.inc's: the Stick Test's step, else XInput's 24% left, 27%
right) */
#define GOAT_STICK_STOCK_DEFAULT "Default is the game's own, 27%."

static void goat_stick_help(char const *name, char const *help, char *value, unsigned long size)
{
	char const *stock = strstr(help, GOAT_STICK_STOCK_DEFAULT);

	if (!stock)
	{
		snprintf(value, size, "%s", help);
		return;
	}
	snprintf(value, size, "%.*sSTICK TEST: the next 5%% step above the drift the Stick Test "
		"measured, or %s before it has run. RETAIL is the game's own, 27%%.%s", (int)(stock - help), help,
		strstr(name, "right") ? "27%" : "24%", stock + strlen(GOAT_STICK_STOCK_DEFAULT));
}

/* a setting's value kept, not a change waiting (setting_text's): a stick's
dead zone the player has not set, STICK TEST */
static boolean goat_stored_text(char const *name, char *text, unsigned int size)
{
	if (goat_stick_dead_zone(name) && !halo_stick_dead_zone_set(settings_local_player, name))
	{
		snprintf(text, size, "%s", GOAT_STICK_TEST);
		return TRUE;
	}
	return setting_text(name, text, size, FALSE);
}

/* a setting's default (setting_text's): a stick's dead zone's, STICK TEST,
the value it has unset (user 2026-11-26 item 12: the panel's default said
RETAIL) */
static boolean goat_default_text(char const *name, char *text, unsigned int size)
{
	if (goat_stick_dead_zone(name))
	{
		snprintf(text, size, "%s", GOAT_STICK_TEST);
		return TRUE;
	}
	return setting_text(name, text, size, TRUE);
}

/* a choice row's value's index of its setting's values (NONE: none of
them), and its setting (a stick's dead zone's with STICK TEST first) */
static short goat_choice_index(struct goat_row const *listed, struct pc_menu_setting **setting)
{
	static struct pc_menu_setting sticks[2];
	char value[96];
	short index;

	*setting = settings_row_setting(listed->row);
	if (*setting && goat_stick_dead_zone((*setting)->setting) && (*setting)->value_count < MAXIMUM_STRINGS)
	{
		struct pc_menu_setting *own = &sticks[strstr((*setting)->setting, "right") ? 1 : 0];

		*own = **setting;
		own->values[0] = GOAT_STICK_TEST;
		memcpy(&own->values[1], (*setting)->values, (size_t)(*setting)->value_count * sizeof(own->values[0]));
		own->value_count++;
		*setting = own;
		if (!settings_pending_value(own->setting) && !goat_stored_text(own->setting, value, sizeof(value)))
			return NONE;
		if (settings_pending_value(own->setting) && !settings_value(own->setting, value, sizeof(value)))
			return NONE;
	}
	else if (!*setting || !settings_value(listed->row->setting, value, sizeof(value)))
		return NONE;
	for (index = 0; index < (*setting)->value_count; index++)
	{
		if (settings_values_same((*setting)->values[index], value))
			return index;
	}
	return NONE;
}

/* a choice row's value's shown word (UTF-8): the model's, else the value's
own */
static void goat_choice_word(struct goat_row const *listed, struct pc_menu_setting const *setting, short index,
	char *text, unsigned int size)
{
	struct halo_menu_model const *model = menu_engine_model();
	struct halo_menu_model_row const *row = listed->row;
	long choice;

	snprintf(text, size, "%s", setting->values[index]);
	if (goat_stick_dead_zone(setting->setting) && (!strcmp(setting->values[index], GOAT_STICK_TEST) ||
		!strcmp(setting->values[index], GOAT_STICK_RETAIL)))
	{
		snprintf(text, size, "%s", !strcmp(setting->values[index], GOAT_STICK_TEST) ? "STICK TEST" : "RETAIL (27%)");
		return;
	}
	for (choice = 0; model && choice < row->choice_count; choice++)
	{
		struct halo_menu_model_choice const *shown = &model->choices[row->first_choice + choice];

		if (shown->value && shown->shown && settings_values_same(shown->value, setting->values[index]))
		{
			snprintf(text, size, "%s", shown->shown);
			return;
		}
	}
}

/* a row's value as the table shows it (UTF-8): a choice's shown word, a
slider's, an arrow for a row that opens a page */
/* port: whether a row's value is its page's alone: a choice of no setting of
its own (KEY BINDINGS' SHOW, the group the stock page lists: menu_functions.c's
controls_group), shown and taken as a row that opens its page, as the rows
of no value are (user 2026-11-26 item 11: it drew no value and did nothing) */
static boolean goat_page_held(struct goat_row const *listed)
{
	return !strcmp(listed->row->kind, "choice") && !listed->row->setting;
}

static void goat_value_text(struct goat_row const *listed, char *text, unsigned int size)
{
	struct halo_menu_model_row const *row = listed->row;
	struct pc_menu_setting *setting;
	struct settings_slider const *slider;
	short index;

	text[0] = 0;
	if (!strcmp(row->kind, "choice") && !goat_page_held(listed))
	{
		index = goat_choice_index(listed, &setting);
		if (index == NONE)
		{
			/* (a choice row without a setting name of its own: none) */
			if (!row->setting || !settings_value(row->setting, text, size))
				text[0] = 0;
			return;
		}
		goat_choice_word(listed, setting, index, text, size);
		return;
	}
	if (!strcmp(row->kind, "slider") && (slider = settings_slider_made(row)) != NULL)
	{
		settings_slider_text(slider, settings_slider_value(slider), text, size);
		return;
	}
	snprintf(text, size, "%s", GOAT_OPENS);
}

/* port: whether a choice row is drawn as a slider's bar, its values its
stops (feedback 2026-11-24-b: "Some items don't have sliders that should"):
GOAT_LIST_LEAST values or more, each a number shown as one
(its word starting with a digit), rising, but words in a run at either end
(OFF, DEFAULT, AUTO; a stick's dead zone's STICK TEST, RETAIL: user
2026-11-26 item 13); not Quality's (its CUSTOM). A click or a drag on the
bar picks the nearest value (goat_pick), left and right step it, and A
opens its list */
static boolean goat_choice_bar(struct goat_row const *listed, struct pc_menu_setting const *setting)
{
	char word[96];
	double last = 0.0;
	short index, numbers = 0;
	boolean trailing = FALSE;

	if (!listed || !listed->row || !setting || strcmp(listed->row->kind, "choice") ||
		setting->value_count < GOAT_LIST_LEAST ||
		!strcmp(setting->setting, "display.graphics"))
	{
		return FALSE;
	}
	for (index = 0; index < setting->value_count; index++)
	{
		char *after;
		double number = strtod(setting->values[index], &after);

		goat_choice_word(listed, setting, index, word, sizeof(word));
		if (!setting->values[index][0] || *after || word[0] < '0' || word[0] > '9')
		{
			/* (a word: before the numbers, or after them all) */
			if (numbers)
				trailing = TRUE;
			continue;
		}
		if (trailing || (numbers && number <= last))
			return FALSE;
		last = number;
		numbers++;
	}
	return numbers >= GOAT_LIST_LEAST - 2;
}

/* port: a choice row's goat_choice_bar, its setting found */
static boolean goat_row_bar(struct goat_row const *listed)
{
	struct pc_menu_setting *setting;

	if (!listed || !listed->row || strcmp(listed->row->kind, "choice"))
		return FALSE;
	goat_choice_index(listed, &setting);
	return goat_choice_bar(listed, setting);
}

/* port: a choice bar's value's place along it, thousandths */
static short goat_choice_thousandths(struct pc_menu_setting const *setting, short index)
{
	if (index == NONE || setting->value_count < 2)
		return 0;
	return (short)((long)index * 1000 / (setting->value_count - 1));
}

/* port: whether a choice row's A (or a click on it) opens its values in a
list pop-up (screens/goat_choices.xml, M5): a list's (DROPDOWN), or a
choice of GOAT_LIST_LEAST values or more; its arrows
still step it */
static boolean goat_choice_listed(struct goat_row const *listed)
{
	struct settings_spec_row const *spec_row;
	struct pc_menu_setting *setting;

	if (!listed || listed->spec == NONE || strcmp(listed->row->kind, "choice"))
		return FALSE;
	spec_row = &settings_spec_rows[listed->spec];
	goat_choice_index(listed, &setting);
	if (!setting || setting->value_count < 2)
		return FALSE;
	return spec_row->control == SETTINGS_SPEC_DROPDOWN || setting->value_count >= GOAT_LIST_LEAST;
}

/* port: a choice row's default value (the setting's own default), or
NONE: marked in every list of its values (R540, B4) */
static short goat_choice_default(struct pc_menu_setting const *setting)
{
	char fallback[96];
	short index;

	if (!setting || !goat_default_text(setting->setting, fallback, sizeof(fallback)))
		return NONE;
	for (index = 0; index < setting->value_count; index++)
	{
		if (settings_values_same(setting->values[index], fallback))
			return index;
	}
	return NONE;
}

/* port: whether A wraps a choice row past its last value to its first: a
toggle's alone (two values, on and off: A flips it); every other choice (a
list, a cycler, segments shown as arrows) stops at its last value, as left,
right and its arrows (a click on them, tall_control_arrow) stop at its ends,
the arrow dimmed (feedback 2026-11-24-b: "loop back around to the first
option"; before, cyclers and segments wrapped on A, R385, B4) */
static boolean goat_choice_wraps(struct goat_row const *listed, struct pc_menu_setting const *setting)
{
	(void)listed;
	return setting && setting->value_count == 2;
}

/* a choice's value kept as a change, unless it is the setting's own */
static void goat_choice_set(struct pc_menu_setting const *setting, short next)
{
	char stored[96];

	if (goat_stored_text(setting->setting, stored, sizeof(stored)) &&
		settings_values_same(stored, setting->values[next]))
	{
		settings_pending_remove(setting->setting);
	}
	else
		settings_pending_set(setting->setting, setting->values[next]);
}

/* a choice row's value a step along (wrap: past the last to the first, as
A steps it), kept as a change unless it is the setting's own */
static boolean goat_choice_step(struct goat_row const *listed, short step, boolean wrap)
{
	struct pc_menu_setting *setting;
	short index = goat_choice_index(listed, &setting);
	short next;
	boolean custom;

	if (!setting || setting->value_count < 1)
		return FALSE;
	next = (short)(index == NONE ? 0 : index + step);
	if (wrap)
		next = (short)((next + setting->value_count) % setting->value_count);
	next = (short)PIN(next, 0, setting->value_count - 1);
	/* (Quality's CUSTOM is not a value of its own, setting_stash's: passed
	over, and at an end not taken) */
	custom = !strcmp(setting->setting, "display.graphics");
	if (custom && !strcmp(setting->values[next], "custom"))
	{
		next = (short)(next + step);
		next = (short)(wrap ? (next + setting->value_count) % setting->value_count :
			PIN(next, 0, setting->value_count - 1));
	}
	if (next == index || (custom && !strcmp(setting->values[next], "custom")))
		return FALSE;
	goat_choice_set(setting, next);
	return TRUE;
}

/* a slider row's value a step along: to its next stop, else by its step
(settings_slider_function's left and right) */
/* port: a step's scale from the keyboard (R581, R648): Shift ten steps,
Ctrl a tenth of one (never below 1 for a whole number's), else one */
/* port: big steps from a controller (user 2026-11-26): X held, left and
right step a slider ten steps, as Shift does. The triggers are not used, as
RT is RESTART NOW here. X alone is RESET still: it lets go of the row's
change as it is released, if no step was taken while it was held */
static struct
{
	boolean reset_waiting, stepped;
	short reset_row;
} goat_hold;

static boolean goat_x_held(void)
{
	short gamepad;

	for (gamepad = 0; gamepad < MAXIMUM_GAMEPADS; gamepad++)
	{
		struct gamepad_state const *state = input_get_gamepad_state(gamepad);

		if (state && state->buttons[FIRST_GAMEPAD_ANALOG_BUTTON + _gamepad_analog_button_x] > 0)
			return TRUE;
	}
	return FALSE;
}

static int goat_step_scale(void)
{
	if (goat_x_held())
	{
		goat_hold.stepped = TRUE;
		return MENU_READOUT_COARSE;
	}
	if (input_key_is_down(_key_left_shift) || input_key_is_down(_key_right_shift))
		return MENU_READOUT_COARSE;
	if (input_key_is_down(_key_left_control) || input_key_is_down(_key_right_control))
		return MENU_READOUT_FINE;
	return MENU_READOUT_NORMAL;
}

static boolean goat_slider_step(struct goat_row const *listed, short step)
{
	struct settings_slider const *slider = settings_slider_made(listed->row);
	double value;

	if (!slider)
		return FALSE;
	value = settings_slider_value(slider);
	if (slider->stop_count > 1)
	{
		double place = settings_slider_stop_place(slider, value);
		short at = (short)place;
		short stop = step < 0 ? (short)(place > at ? at : at - 1) : (short)(at + 1);

		settings_slider_set(slider, slider->stops[PIN(stop, 0, slider->stop_count - 1)].value);
		return TRUE;
	}
	/* (to the scaled step's next place along the track, stopping at its
ends: R390, R385) */
	settings_slider_set(slider, menu_readout_step(value, slider->step, slider->least, slider->most, step,
		goat_step_scale(), slider->whole));
	return TRUE;
}

/* a slider's place along it, in thousandths */
static short goat_slider_thousandths(struct settings_slider const *slider, double value)
{
	double fraction;

	if (slider->stop_count < 2 && slider->most <= slider->least)
		return 0;
	fraction = settings_slider_fraction(slider, value);
	return (short)(PIN(fraction, 0.0, 1.0) * 1000.0 + 0.5);
}

/* a value cell's control, as the spec's row has it (draft 9): a bar for a slider with a notch
at its default (D1c), a pip before an on/off row's words (C12); none for
a spinner of more, a row that opens a page */
static void goat_control(struct goat_row const *listed, struct menu_table_cell *cell)
{
	struct settings_spec_row const *spec_row = &settings_spec_rows[listed->spec];
	struct halo_menu_model_row const *row = listed->row;
	struct pc_menu_setting *setting;
	struct settings_slider const *slider;
	short index;

	cell->disabled = (short)goat_row_dimmed(listed);
	if (!strcmp(row->kind, "choice") && !goat_page_held(listed))
	{
		index = goat_choice_index(listed, &setting);
		if (!setting)
			return;
		/* (2 to 4 choices too: words between arrows, as an on/off row's;
		no segments, user 2026-11-26 item 8) */
		if (goat_choice_bar(listed, setting))
		{
			short fallback = goat_choice_default(setting);

			/* (a choice of numbers: a bar, its default marked) */
			cell->control = MENU_TABLE_CONTROL_BAR;
			cell->control_value = goat_choice_thousandths(setting, index);
			cell->control_limit = (short)(index == 0 ? -1 : index == setting->value_count - 1 ? 1 : 0);
			if (fallback != NONE)
				cell->control_mark = goat_choice_thousandths(setting, fallback);
		}
		else if (goat_choice_listed(listed))
			cell->opens = MENU_TABLE_OPENS_LIST;
		else
			cell->control_limit = (short)(index == 0 ? -1 : index == setting->value_count - 1 ? 1 : 0);
		return;
	}
	if (!strcmp(row->kind, "slider") && (slider = settings_slider_made(row)) != NULL)
	{
		double value = settings_slider_value(slider), fallback;
		char text[64];

		cell->control = MENU_TABLE_CONTROL_BAR;
		cell->control_value = goat_slider_thousandths(slider, value);
		cell->control_limit = (short)(value <= slider->least ? -1 : value >= slider->most ? 1 : 0);
		if (setting_text(slider->setting, text, sizeof(text), TRUE) &&
			settings_slider_text_value(slider, text, &fallback))
		{
			cell->control_mark = goat_slider_thousandths(slider, fallback);
		}
		return;
	}
	cell->opens = MENU_TABLE_OPENS_PAGE;
}

/* a click or a tap along a row's segments or bar (pick, in thousandths):
that segment's choice, or the bar's value there (its nearest stop, else to
its step); FALSE if it is the value already */
static boolean goat_pick(struct goat_row const *listed, short pick)
{
	struct pc_menu_setting *setting;
	struct settings_slider const *slider;

	if (!strcmp(listed->row->kind, "choice"))
	{
		short index = goat_choice_index(listed, &setting);
		boolean bar = goat_choice_bar(listed, setting);
		short next;

		if (!setting || setting->value_count < 2 || (!bar && setting->value_count > MENU_TABLE_CHOICES))
			return FALSE;
		/* (a bar's: its nearest value; segments': the one under it) */
		next = (short)(bar ? PIN(((long)pick * (setting->value_count - 1) + 500) / 1000, 0, setting->value_count - 1) :
			PIN((long)pick * setting->value_count / 1000, 0, setting->value_count - 1));
		/* (Quality's CUSTOM is not one to choose: goat_choice_step's) */
		if (next == index || (!strcmp(setting->setting, "display.graphics") && !strcmp(setting->values[next], "custom")))
			return FALSE;
		goat_choice_set(setting, next);
		return TRUE;
	}
	if ((slider = settings_slider_made(listed->row)) != NULL)
	{
		double fraction = PIN((double)pick / 999.0, 0.0, 1.0);
		double before = settings_slider_value(slider);

		goat.engaged = (short)(listed - goat.rows + 1);

		if (slider->stop_count > 1)
			settings_slider_set(slider, slider->stops[(short)(fraction * (slider->stop_count - 1) + 0.5)].value);
		else
			settings_slider_set(slider, PIN(settings_slider_round(slider->least + fraction * (slider->most -
				slider->least), slider->step), slider->least, slider->most));
		return settings_slider_value(slider) != before;
	}
	return FALSE;
}

/* the number typed for the slider being typed (the text field's, the
on-screen keyboard's): its value, as Settings' field takes it
(settings_slider_typed) */
static void goat_typed(char const *text)
{
	struct goat_row const *listed = goat_row_at((short)(goat.typing - 1));

	char message[96];

	goat.typing = 0;
	if (!listed || !listed->row || !(settings_slider.typed = settings_slider_made(listed->row)))
		return;
	/* (why a number was brought into range or not taken, in the band) */
	settings_slider_typed_status(text, message, sizeof(message));
	if (message[0])
		goat_notice_set(message);
}

/* a slider's number typed (TYPED_NUMBER's, its row's A): with a
controller's prompts on the on-screen keyboard, else (the keyboard's, a
touchscreen's own) in the row's field, its number chosen; A again (Enter)
keeps it, B lets go of it, the focus moved keeps it */
static void goat_type_begin(struct widget_instance *widget, struct goat_row const *listed)
{
	struct settings_slider const *slider = settings_slider_made(listed->row);
	char text[32];
	short index;

	if (!slider)
		return;
	settings_slider_field_text(slider, settings_slider_value(slider), text, sizeof(text));
	goat.typing = (short)(listed - goat.rows + 1);
	if (!halo_keyboard_prompts() && !ui_widget_port_touch_menus() && !keyboard_active())
	{
		for (index = 0; text[index] && index < (short)NUMBEROF(goat.keyboard_text) - 1; index++)
			goat.keyboard_text[index] = (wchar_t)(unsigned char)text[index];
		goat.keyboard_text[index] = 0;
		goat.keyboard_up = keyboard_field_launch(goat.keyboard_text, (word)sizeof(goat.keyboard_text), L"VALUE",
			L"The number for the setting");
		if (goat.keyboard_up)
			return;
	}
	text_field_begin_value(widget, text, 7, goat_typed, settings_slider_numbers_only(slider));
}

/* each frame: the number typed left as the focus moves off its row (kept),
or as the on-screen keyboard closes (kept unless cancelled) */
static void goat_type_frame(void)
{
	/* (X released: the RESET it held back, goat_hold) */
	if (goat_hold.reset_waiting && !goat_x_held())
	{
		struct goat_row const *listed = goat_row_at(goat_hold.reset_row);

		goat_hold.reset_waiting = FALSE;
		if (!goat_hold.stepped && goat_hold.reset_row == goat.chosen && listed && !goat_link(listed) &&
			goat_row_edited(listed))
		{
			settings_pending_remove(listed->row->setting);
			ui_play_audio_feedback_sound(SOUND_CURSOR);
		}
	}
	if (!goat.typing)
		return;
	if (goat.keyboard_up)
	{
		char text[32];
		short index;

		if (keyboard_active())
			return;
		goat.keyboard_up = FALSE;
		if (!keyboard_last_kept())
		{
			goat.typing = 0;
			return;
		}
		for (index = 0; goat.keyboard_text[index] && index < (short)sizeof(text) - 1; index++)
			text[index] = (char)goat.keyboard_text[index];
		text[index] = 0;
		goat_typed(text);
		return;
	}
	if (!text_field_editing(NULL))
		goat.typing = 0;
	else if (goat.chosen != goat.typing - 1)
		text_field_end(TRUE);
}

/* the page a row opens: a link's, else the page that has the row (none for
the page this screen takes the place of) */
static char const *goat_row_page(struct goat_row const *listed)
{
	char const *page = !strcmp(listed->row->kind, "link") ? listed->row->open : listed->screen->name;

	return page && strcmp(page, GOAT_SETTINGS_PAGE) ? page : NULL;
}

/* the focus off a section's heading, as the controller or keyboard moved it
there: on the row after it, or the row before it if the focus came up from
below (over a heading at the top, the column titles); the row then focused
(lobby_browser_off_heading's) */
static short goat_off_heading(struct menu_table_view *view, short focused, short shown)
{
	short index = (short)(goat.first + focused);

	if (focused == NONE || view->hover || index >= goat.count || !goat_row_heading(index))
		return focused;
	if (goat.chosen > index && index == 0)
	{
		if (view->titles)
		{
			view->focus_titles = TRUE;
			view->focus = NONE;
			return NONE;
		}
		index = 1;
	}
	else
		index = (short)(goat.chosen > index ? index - 1 : index + 1);
	index = (short)PIN(index, 0, goat.count - 1);
	goat.first = (short)PIN(goat.first, index - shown + 1, index);
	focused = (short)(index - goat.first);
	view->focus = focused;
	view->focus_titles = FALSE;
	return focused;
}

/* port: whether a row can take the focus: any row but a heading (a dimmed
row can, its panel saying why) */
static int goat_takes(void *data, short row)
{
	(void)data;
	return goat_row_at(row) != NULL || goat_help_line_at(row) != NULL || goat_expand_at(row) != NULL;
}

/* port: (M7 item 14: a row the pointer passes over takes the highlight
unless it is dimmed; a click, a step or a key still reaches a dimmed one) */
static int goat_hover_takes(void *data, short row)
{
	struct goat_row const *listed = goat_row_at(row);

	(void)data;
	return (listed && !goat_row_dimmed(listed)) || goat_help_line_at(row) != NULL || goat_expand_at(row) != NULL;
}

/* port: the keyboard's own keys on Settings (B5, menu_nav.c, which the
harness tests): the tabs' and the rows'. The row a key moves the focus to
this frame (goat_scroll_update); the row a tab had last, by its spec's id
(a page's link by its words), which Settings opening again chooses; and the
tab whose rows were checked all reachable by the keys, + 1 */
enum
{
	GOAT_NAV_NONE,
	GOAT_NAV_GROUP_ON,
	GOAT_NAV_GROUP_BACK,
	GOAT_NAV_PAGE_ON,
	GOAT_NAV_PAGE_BACK,
	GOAT_NAV_FIRST,
	GOAT_NAV_LAST
};

static struct
{
	short move;
	boolean restore;
	struct menu_nav_memory memory;
	short reached;
	struct menu_nav_row rows[GOAT_ROWS];
} goat_nav;

/* (the row Settings opening again chooses, by its id: NULL, none on the tab
shown) */
static char const *goat_nav_wanted(void)
{
	return goat_nav.restore && goat_nav.memory.known && goat_nav.memory.tab == goat.tab ? goat_nav.memory.id : NULL;
}

/* (the tab's rows as menu_nav.c reads them: a heading begins a group) */
static short goat_nav_list(void)
{
	short index, group = 0;

	for (index = 0; index < goat.count; index++)
	{
		struct goat_row const *listed = &goat.rows[index];

		if (goat_row_heading(index) && index)
			group++;
		goat_nav.rows[index].kind = goat_row_heading(index) ? MENU_NAV_HEADING : MENU_NAV_ROW;
		goat_nav.rows[index].group = group;
		goat_nav.rows[index].id = listed->expand ? "SHOW ALL" : listed->heading ? listed->heading : listed->help ?
			goat_help_line_at(index)->label : settings_spec_rows[listed->spec].id;
	}
	return goat.count;
}

/* (a tab shown: the tab's "goat tab <name>", a shoulder's and the
keyboard's; a number being typed in the field let go of, its row the
tab's) */
static void goat_tab_show(short tab)
{
	if (goat.tab == tab)
		return;
	if (goat.typing && !goat.keyboard_up)
	{
		if (text_field_editing(NULL))
			text_field_end(FALSE);
		goat.typing = 0;
	}
	goat.tab = tab;
	goat.refocus = TRUE;
	goat_help_reset();
}

/* (a key's code as menu_nav.c names it) */
static int goat_nav_key(short key_code)
{
	if (key_code == _key_tab)
		return MENU_NAV_KEY_TAB;
	if (key_code == _key_page_up)
		return MENU_NAV_KEY_PAGE_UP;
	if (key_code == _key_page_down)
		return MENU_NAV_KEY_PAGE_DOWN;
	if (key_code >= _key_1 && key_code <= _key_9)
		return MENU_NAV_KEY_DIGIT_1 + (key_code - _key_1);
	return MENU_NAV_KEY_OTHER;
}

/* port: a row pinned, or unpinned (items 16 and 17: R3, /, or a click on
its mark) */
static void goat_pin_row(struct goat_row const *listed)
{
	goat_pin_switch(listed->spec);
	platform_log("menus: GOAT settings: %s %s", settings_spec_rows[listed->spec].id,
		goat_pins_has(listed->spec) ? "pinned" : "unpinned");
	ui_play_audio_feedback_sound(SOUND_CURSOR);
}

/* each frame, while Settings is the top screen and no number is typed (its
keys passed to it then: halo_keyboard_menu_tabs): Ctrl+Tab and
Ctrl+Shift+Tab, Ctrl+Page Up and Page Down, and Ctrl+1 to 9 (9 the last) the
tabs shown, as a shoulder steps them; Tab and Shift+Tab a heading's group of
rows on or back, Page Up and Page Down a page of rows, Home and End the
first row and the last (goat_scroll_update moves the focus) */
static void goat_keys(struct menu_table_view *view)
{
	struct key_stroke key;
	/* (the tabs shown alone: PINNED while a row is pinned, VR with a
	headset; Ctrl+1 the first shown, 9 the last) */
	short shown_tabs[32], shown_count = 0, at = 0, index;

	for (index = 0; index < settings_spec_tab_count && shown_count < (short)NUMBEROF(shown_tabs); index++)
	{
		if ((index == 0 && !goat_pins_shown()) ||
			(!_stricmp(settings_spec_tabs[index], "VR") && halo_menus_platform("vr", 2) <= 0))
		{
			continue;
		}
		if (index == goat.tab)
			at = shown_count;
		shown_tabs[shown_count++] = index;
	}

	if (!view->screen || ui_widget_port_active_screen(view->screen->local_player_index) != view->screen ||
		(goat.typing && (goat.keyboard_up || text_field_editing(NULL))))
	{
		return;
	}
	halo_keyboard_menu_tabs();
	while (input_get_key(&key))
	{
		int modifiers = (TEST_FLAG(key.modifier_flags, 0) ? MENU_NAV_SHIFT : 0) |
			(TEST_FLAG(key.modifier_flags, KEY_MODIFIER_CONTROL_BIT) ? MENU_NAV_CTRL : 0) |
			(TEST_FLAG(key.modifier_flags, 2) ? MENU_NAV_ALT : 0);
		int nav = goat_nav_key(key.key_code);
		int tab = menu_nav_tab_key(nav, modifiers, at, shown_count);

		if (tab != MENU_NAV_NONE)
			tab = shown_tabs[tab];

		if (modifiers & MENU_NAV_ALT)
			continue;
		if (tab != MENU_NAV_NONE)
		{
			if (tab != goat.tab)
			{
				platform_log("menus: GOAT settings: tab %s by the keyboard", settings_spec_tabs[tab]);
				goat_tab_show((short)tab);
				goat_list();
				ui_play_audio_feedback_sound(SOUND_CURSOR);
			}
			continue;
		}
		if (modifiers & MENU_NAV_CTRL)
			continue;
		if (nav == MENU_NAV_KEY_TAB)
			goat_nav.move = (short)(modifiers & MENU_NAV_SHIFT ? GOAT_NAV_GROUP_BACK : GOAT_NAV_GROUP_ON);
		else if (nav == MENU_NAV_KEY_PAGE_UP || nav == MENU_NAV_KEY_PAGE_DOWN)
			goat_nav.move = (short)(nav == MENU_NAV_KEY_PAGE_UP ? GOAT_NAV_PAGE_BACK : GOAT_NAV_PAGE_ON);
		else if (key.key_code == _key_home || key.key_code == _key_end)
			goat_nav.move = (short)(key.key_code == _key_home ? GOAT_NAV_FIRST : GOAT_NAV_LAST);
	}
}

/* (the row a key moves the focus to, from the row chosen: NONE, none) */
static short goat_nav_target(short move, short from, short fit)
{
	short count = goat_nav_list();

	switch (move)
	{
	case GOAT_NAV_GROUP_ON: return (short)menu_nav_group(goat_nav.rows, count, from, 1, 0);
	case GOAT_NAV_GROUP_BACK: return (short)menu_nav_group(goat_nav.rows, count, from, -1, 0);
	case GOAT_NAV_PAGE_ON: return (short)menu_nav_page(goat_nav.rows, count, from, 1, fit);
	case GOAT_NAV_PAGE_BACK: return (short)menu_nav_page(goat_nav.rows, count, from, -1, fit);
	case GOAT_NAV_FIRST: return (short)menu_nav_first(goat_nav.rows, count);
	case GOAT_NAV_LAST: return (short)menu_nav_last(goat_nav.rows, count);
	}
	return NONE;
}

/* port: each frame of a table scrolling by the pixel (M5): the view eased
toward where the wheel or a step put it, never moved by the focus but to
reveal it; the row chosen the one under the pointer while the pointer is the
device last used, else the d-pad's (goat_step) */
static void goat_scroll_update(struct menu_table_view *view)
{
	struct menu_scroll *scroll = &goat.scroll;
	short shown = view->shown;
	short fit = (short)MAX(1, (short)(view->window / view->step));
	short index, focused;
	boolean centre;

	if (scroll->step != view->step)
		menu_scroll_init(scroll, goat.count, view->step, view->window);
	else
		menu_scroll_resize(scroll, goat.count, view->window);
	scroll->takes = goat_takes;
	scroll->takes_data = NULL;
	if (goat.refocus && goat.count > 0)
	{
		goat.refocus = FALSE;
		scroll->chosen = goat_help_jump_row((short)(goat_row_heading(0) && goat.count > 1 ? 1 : 0));
		goat_help.jump = 0;
		for (index = 0; goat.jump && index < goat.count; index++)
		{
			if (goat.rows[index].spec == goat.jump - 1)
				scroll->chosen = index;
		}
		/* (B5: Settings opened again, the tab's row it had last, in the
		middle as a jump's) */
		centre = goat.jump != 0;
		if (goat_nav.restore && !goat.jump && goat_nav.memory.known && goat_nav.memory.tab == goat.tab &&
			!goat_in_submenu())
		{
			index = (short)menu_nav_restore(&goat_nav.memory, goat_nav.rows, goat_nav_list());
			if (index != NONE && index != scroll->chosen)
			{
				scroll->chosen = index;
				centre = TRUE;
			}
		}
		goat_nav.restore = FALSE;
		menu_scroll_to(scroll, centre ? (float)(scroll->chosen - fit / 2) * scroll->step : 0.0f);
		scroll->offset = scroll->target;
		goat.jump = 0;
		goat_nav.move = GOAT_NAV_NONE;
	}
	/* (B5: a key's move, revealed as a step's) */
	else if (goat_nav.move != GOAT_NAV_NONE)
	{
		index = goat_nav_target(goat_nav.move, scroll->chosen, fit);
		goat_nav.move = GOAT_NAV_NONE;
		if (index != NONE)
		{
			menu_scroll_device(scroll);
			if (index != scroll->chosen)
				ui_play_audio_feedback_sound(SOUND_CURSOR);
			scroll->chosen = index;
			menu_scroll_reveal(scroll, index);
		}
	}
	/* (the engine's focus moved by a click or the pointer passing over a
	row: that row) */
	else if (view->focused != NONE && goat.first + view->focused != goat.scroll_told &&
		(ui_widget_port_hover_focused() ? goat_hover_takes : goat_takes)(NULL, (short)(goat.first + view->focused)))
	{
		scroll->chosen = (short)(goat.first + view->focused);
	}
	menu_scroll_tick(scroll, view->elapsed, !config_boolean("display.menu_smooth_scroll"));
	scroll->pointer_active = view->pointer >= 0.0f;
	if (scroll->pointer_active)
	{
		short was = scroll->chosen;

		scroll->pointer_y = view->pointer;
		menu_scroll_after_scroll(scroll, goat_hover_takes, NULL);
		/* (feedback 24-26: a row the pointer moved onto that takes the
		highlight sounds once, up or down, again only after it left; a
		heading or a dimmed row none, nor a row the wheel brought under it) */
		if (scroll->entered != MENU_SCROLL_NONE && view->pointer != goat.pointer_was)
			ui_play_audio_feedback_sound(SOUND_CURSOR);
		scroll->entered = MENU_SCROLL_NONE;
		/* (M7 item 12: a row only part in sight that the pointer moved onto
		scrolled whole into sight; not one the wheel brought under it) */
		if (scroll->chosen != was && scroll->chosen == scroll->hover && view->pointer != goat.pointer_was)
			menu_scroll_reveal(scroll, scroll->chosen);
	}
	goat.pointer_was = view->pointer;
	/* (the cursor off the slider it changed: the wheel scrolls again) */
	goat.cursor_row = view->cursor >= 0.0f ? menu_scroll_row_at(scroll, view->cursor) : NONE;
	if (goat.engaged && goat.cursor_row != goat.engaged - 1)
		goat.engaged = 0;
	if (scroll->chosen == MENU_SCROLL_NONE || !goat_takes(NULL, scroll->chosen))
		menu_scroll_step(scroll, 1, goat_takes, NULL);
	goat.first = menu_scroll_first(scroll);
	goat.chosen = (short)PIN(scroll->chosen, 0, MAX(0, goat.count - 1));
	focused = (short)(goat.chosen - goat.first);
	view->focus = (short)PIN(focused, 0, MAX(0, shown - 1));
	goat.scroll_told = (short)(goat.first + view->focus);
	view->count = goat.count;
	view->first = goat.first;
	view->chosen = goat.count ? goat.chosen : NONE;
	view->shift = menu_scroll_shift(scroll);
	view->offset = scroll->offset;
	view->content = scroll->content;
	/* (B5: the row the tab has, for Settings opening again; each tab's rows
	once checked all reachable by the keys, and said if not) */
	if (goat.count && !goat_in_submenu() && goat_row_at(goat.chosen))
	{
		struct goat_row const *listed = &goat.rows[goat.chosen];

		menu_nav_remember(&goat_nav.memory, goat.tab, listed->heading ? listed->heading :
			settings_spec_rows[listed->spec].id, goat.chosen);
	}
	if (goat.count && goat_nav.reached != goat.tab + 1 && !goat_in_submenu())
	{
		short count = goat_nav_list();
		int missing = menu_nav_unreachable(goat_nav.rows, count, fit, NULL, 0);

		goat_nav.reached = (short)(goat.tab + 1);
		if (missing)
			platform_log("menus: GOAT settings: tab %s has %d rows the keys do not reach", settings_spec_tabs[goat.tab],
				missing);
	}
	goat_type_frame();
}

/* port: a d-pad step of the focus on a table scrolling by the pixel: the
next row that takes it, no further than the ends (no wrap), revealed */
static int goat_step(short vertical)
{
	menu_scroll_device(&goat.scroll);
	menu_scroll_step(&goat.scroll, vertical, goat_takes, NULL);
	return TRUE;
}

/* port: a slider's bar held (M5) and moved along: its value where the
pointer is along it, at once (a click waiting is the drag's) */
static void goat_drag(short index, short pick)
{
	struct goat_row const *listed = goat_row_at(index);

	if (listed && !goat.typing && !goat_row_dimmed(listed) && (!strcmp(listed->row->kind, "slider") ||
		goat_row_bar(listed)))
	{
		goat.undo_row = 0;
		goat_pick(listed, pick);
	}
}

/* port: a slider's click kept to undo (goat.undo_row): its change before */
static void goat_undo_keep(struct goat_row const *listed)
{
	char const *value = settings_pending_value(listed->row->setting);

	goat.undo_row = (short)(listed - goat.rows + 1);
	goat.undo_had = value != NULL;
	snprintf(goat.undo_value, sizeof(goat.undo_value), "%s", value ? value : "");
}

/* port: a double click's first click on a slider undone (its change before
put back), as the second types its number */
static void goat_undo_click(struct goat_row const *listed)
{
	if (goat.undo_row != (short)(listed - goat.rows + 1))
		return;
	goat.undo_row = 0;
	if (goat.undo_had)
		settings_pending_set(listed->row->setting, goat.undo_value);
	else
		settings_pending_remove(listed->row->setting);
}

/* port: the rows a list scrolls a notch of the wheel: Menu Scroll Speed's,
1 to 5, 1 unless set (user 2026-11-24 item 14) */
static float goat_wheel_rows(void)
{
	long rows = config_integer("display.menu_scroll_speed");

	return (float)(rows < 1 ? 1 : rows > 5 ? 5 : rows);
}

/* port: the wheel over the table: the view, goat_wheel_rows a notch; over
the slider the pointer last changed, while it is the row chosen, its value
a step a notch (R581) */
static void goat_wheel(float notches)
{
	struct goat_row const *listed = goat.engaged ? goat_row_at((short)(goat.engaged - 1)) : NULL;

	if (listed && !goat.typing && notches != 0.0f && menu_readout_wheel_takes(goat.chosen == goat.engaged - 1,
		goat.cursor_row == goat.engaged - 1))
	{
		if (goat_slider_step(listed, (short)(notches > 0.0f ? 1 : -1)))
			ui_play_audio_feedback_sound(SOUND_CURSOR);
		return;
	}
	menu_scroll_wheel(&goat.scroll, notches, goat_wheel_rows());
}

/* each frame: the tab's rows, the first on the table and the row chosen
(scrolled on at the ends, the headings passed over) */
static void goat_update(struct menu_table_view *view)
{
	short shown = view->shown;
	short focused = view->focused;
	short index;

	goat_submenu_frame();
	goat_list();
	goat_keys(view);
	if (view->step > 0.0f)
	{
		goat_scroll_update(view);
		return;
	}
	if (goat.refocus && shown > 0 && goat.count > 0)
	{
		goat.refocus = FALSE;
		goat.first = 0;
		goat.chosen = goat_help_jump_row((short)(goat_row_heading(0) && goat.count > 1 ? 1 : 0));
		goat_help.jump = 0;
		for (index = 0; goat.jump && index < goat.count; index++)
		{
			if (goat.rows[index].spec == goat.jump - 1)
			{
				goat.chosen = index;
				goat.first = (short)PIN(index - shown / 2, 0, MAX(0, goat.count - shown));
			}
		}
		goat.jump = 0;
		focused = (short)(goat.chosen - goat.first);
		view->focus = focused;
	}
	if (focused != NONE && focused == shown - 1 && goat.first + shown < goat.count && list_scrolls_at_end())
	{
		goat.first++;
		view->focus = --focused;
	}
	else if (focused == 0 && goat.first > 0 && list_scrolls_at_end())
	{
		goat.first--;
		view->focus = ++focused;
	}
	goat.first = (short)PIN(goat.first, 0, MAX(0, goat.count - shown));
	focused = goat_off_heading(view, focused, shown);
	if (focused != NONE && focused >= 0 && focused < shown)
		goat.chosen = (short)(goat.first + focused);
	goat.chosen = (short)PIN(goat.chosen, 0, MAX(0, goat.count - 1));
	view->count = goat.count;
	view->first = goat.first;
	view->chosen = goat.count ? goat.chosen : NONE;
	goat_type_frame();
}

static int goat_heading(short index, unsigned short *words, short size)
{
	if (index < 0 || index >= goat.count || !goat_row_heading(index))
		return FALSE;
	halo_menus_utf16(goat.rows[index].heading, words, size);
	return TRUE;
}

/* a row's cells: its label (the spec's), its value; both dimmed while the
row is not enabled */
static void goat_cell(short index, char const *column, int focused, struct menu_table_cell *cell)
{
	struct goat_row const *listed = goat_row_at(index);
	char text[96];

	(void)focused;
	cell->frame = NONE;
	if (!listed)
	{
		if (goat_expand_at(index))
			goat_expand_cell(goat_expand_at(index), column, cell);
		else
			goat_help_cell(index, column, cell);
		return;
	}
	if (goat_link(listed))
	{
		goat_link_cell(listed, column, cell);
		return;
	}
	/* (C15: its plate's bar while a change waits; C16: both a third as
	strong while the row is not enabled) */
	cell->edited = (short)goat_row_edited(listed);
	cell->disabled = (short)goat_row_dimmed(listed);
	if (!strcmp(column, "label"))
	{
		snprintf(text, sizeof(text), "%s", settings_spec_rows[listed->spec].label);
		/* (its pin mark, items 16 and 17) */
		cell->pin = (short)(goat_pins_has(listed->spec) ? 2 : 1);
	}
	else if (!strcmp(column, "value"))
	{
		goat_value_text(listed, text, sizeof(text));
		goat_control(listed, cell);
		cell->editing = (short)(goat.typing == index + 1 && !goat.keyboard_up && text_field_editing(NULL));
		/* (C19: a change waiting that applies when the game restarts) */
		if ((settings_spec_rows[listed->spec].flags & SETTINGS_SPEC_RESTART) && goat_row_edited(listed))
			halo_menus_utf16("RESTART", cell->badge, MENU_TABLE_BADGE_LENGTH);
	}
	else
		return;
	halo_menus_utf16(text, cell->text, MENU_TABLE_TEXT_LENGTH);
	if (goat_row_dimmed(listed))
		cell->color = GOAT_DIMMED_COLOR;
}

/* back from a page a row opened: the profile edited again if the page let
go of it, and each change kept as it opened that the page dropped and did
not write (its setting's own as it was then: a page's OK writes them, or
its own change to one) put back, the page's own kept as they are */
static void goat_returned(void)
{
	char stored[96];
	short index;

	if (goat.profile_index != NONE && !player_ui_get_edit_player_profile())
		player_ui_begin_editing_profile(goat.profile_index);
	for (index = 0; index < goat.kept_count; index++)
	{
		struct settings_pending const *entry = &goat.kept[index];

		if (settings_pending_find(entry->name) != NONE)
			continue;
		/* (written: the page's OK, at its value or the page's own) */
		if (!setting_text(entry->name, stored, sizeof(stored), FALSE) ||
			!settings_values_same(stored, goat.kept_stored[index]))
		{
			continue;
		}
		settings_pending_set(entry->name, entry->value);
	}
	goat.kept_count = 0;
}

/* opened: from Settings, on the tab's first row; back from a page a row
opened, where it was, with the changes kept */
static void goat_opened(void)
{
	if (goat.away)
	{
		goat.away = FALSE;
		goat_returned();
		return;
	}
	goat_notice_clear();
	goat.refocus = TRUE;
	goat_nav.restore = TRUE;
	goat_pins.held = FALSE;
	goat_expand.count = 0;
	goat_help_reset();
	goat_pins_list();
	if (goat.tab == 0 && !goat_pins.pinned_count)
		goat.tab = 1;
}

/* port: a list pop-up's scroll (screens/goat_choices.xml, M5; and
screens/goat_changes.xml, M7 item 4): the first row on its table and the one
chosen, scrolling by the pixel as the rows do; fresh as it opens (the row
given chosen, in the middle of its view) */
struct goat_popup
{
	struct menu_scroll scroll;
	short first, chosen, told;
	boolean fresh;
};

/* port: a choice's values in a list pop-up (screens/goat_choices.xml): the
row it is for and its scroll */
static struct
{
	struct goat_row listed;
	struct goat_popup at;
} goat_choices;

/* (a value the pop-up's focus takes: any but Quality's CUSTOM, as
goat_choice_step passes it, and a dead zone's STICK TEST, its own row's) */
static int goat_choices_takes(void *data, short row)
{
	struct pc_menu_setting *setting;

	(void)data;
	goat_choice_index(&goat_choices.listed, &setting);
	return setting && row >= 0 && row < setting->value_count &&
		!(!strcmp(setting->setting, "display.graphics") && !strcmp(setting->values[row], "custom")) &&
		!(goat_stick_dead_zone(setting->setting) && row == 0);
}

/* (a list pop-up's view each frame: count rows, current the one chosen as
it opens, takes the rows its focus takes) */
static void goat_popup_update(struct goat_popup *popup, struct menu_table_view *view, short count, short current,
	int (*takes)(void *data, short row))
{
	struct menu_scroll *scroll = &popup->scroll;
	short fit, focused;

	if (view->step <= 0.0f)
	{
		/* (a table by rows: a touchscreen's; the row given chosen first) */
		if (popup->fresh)
			popup->chosen = (short)MAX(0, current);
		popup->fresh = FALSE;
		if (view->focused != NONE)
			popup->chosen = (short)(popup->first + view->focused);
		popup->first = (short)PIN(popup->chosen - view->shown + 1, 0, MAX(0, count - view->shown));
		view->count = count;
		view->first = popup->first;
		view->chosen = count ? popup->chosen : NONE;
		return;
	}
	fit = (short)MAX(1, (short)(view->window / view->step));
	if (scroll->step != view->step || popup->fresh)
		menu_scroll_init(scroll, count, view->step, view->window);
	else
		menu_scroll_resize(scroll, count, view->window);
	scroll->takes = takes;
	scroll->takes_data = NULL;
	if (popup->fresh)
	{
		popup->fresh = FALSE;
		scroll->chosen = (short)MAX(0, current);
		menu_scroll_to(scroll, (float)(scroll->chosen - fit / 2) * scroll->step);
		scroll->offset = scroll->target;
		popup->told = NONE;
	}
	else if (view->focused != NONE && popup->first + view->focused != popup->told &&
		takes(NULL, (short)(popup->first + view->focused)))
	{
		scroll->chosen = (short)(popup->first + view->focused);
	}
	menu_scroll_tick(scroll, view->elapsed, !config_boolean("display.menu_smooth_scroll"));
	scroll->pointer_active = view->pointer >= 0.0f;
	if (scroll->pointer_active)
	{
		scroll->pointer_y = view->pointer;
		menu_scroll_after_scroll(scroll, takes, NULL);
	}
	if (scroll->chosen == MENU_SCROLL_NONE || !takes(NULL, scroll->chosen))
		menu_scroll_step(scroll, 1, takes, NULL);
	popup->first = menu_scroll_first(scroll);
	popup->chosen = (short)PIN(scroll->chosen, 0, MAX(0, count - 1));
	focused = (short)(popup->chosen - popup->first);
	view->focus = (short)PIN(focused, 0, MAX(0, view->shown - 1));
	popup->told = (short)(popup->first + view->focus);
	view->count = count;
	view->first = popup->first;
	view->chosen = count ? popup->chosen : NONE;
	view->shift = menu_scroll_shift(scroll);
	view->offset = scroll->offset;
	view->content = scroll->content;
}

static void goat_choices_update(struct menu_table_view *view)
{
	struct pc_menu_setting *setting;
	short current = goat_choice_index(&goat_choices.listed, &setting);

	goat_popup_update(&goat_choices.at, view, (short)(setting ? setting->value_count : 0), current,
		goat_choices_takes);
}

static int goat_choices_heading(short index, unsigned short *words, short size)
{
	(void)index;
	(void)words;
	(void)size;
	return FALSE;
}

/* (a value's words: the one the row has now white, one not to choose
dimmed) */
static void goat_choices_cell(short index, char const *column, int focused, struct menu_table_cell *cell)
{
	struct pc_menu_setting *setting;
	short current = goat_choice_index(&goat_choices.listed, &setting);
	char word[96];

	(void)column;
	(void)focused;
	if (!setting || index < 0 || index >= setting->value_count)
		return;
	goat_choice_word(&goat_choices.listed, setting, index, word, sizeof(word));
	halo_menus_utf16(word, cell->text, MENU_TABLE_TEXT_LENGTH);
	if (index == current)
		cell->color = 0xFFFFFFFFUL;
	/* (the default's marked, R540) */
	if (index == goat_choice_default(setting))
		halo_menus_utf16(GOAT_DEFAULT_BADGE, cell->badge, MENU_TABLE_BADGE_LENGTH);
	cell->disabled = (short)!goat_choices_takes(NULL, index);
	/* (a color's, its swatch: user 2026-11-24 item 10) */
	{
		real_rgb_color color;

		if (!strcmp(setting->setting, "display.shield_color") && shield_color_named(setting->values[index], &color))
			cell->swatch = (unsigned long)PIN(color.red * 255.0f + 0.5f, 0.0f, 255.0f) << 24 |
				(unsigned long)PIN(color.green * 255.0f + 0.5f, 0.0f, 255.0f) << 16 |
				(unsigned long)PIN(color.blue * 255.0f + 0.5f, 0.0f, 255.0f) << 8 | 0xFFUL;
	}
}

static int goat_choices_step(short vertical)
{
	menu_scroll_device(&goat_choices.at.scroll);
	menu_scroll_step(&goat_choices.at.scroll, vertical, goat_choices_takes, NULL);
	return TRUE;
}

/* port: a view put at offset at once (menu_table_source's scroll_to: the
thumb dragged, the autoscroll), the glide's target with it */
static void goat_scroll_at(struct menu_scroll *scroll, float offset)
{
	menu_scroll_to(scroll, offset);
	scroll->offset = scroll->target;
}

static void goat_scroll_to(float offset)
{
	goat_scroll_at(&goat.scroll, offset);
}

static void goat_choices_scroll_to(float offset)
{
	goat_scroll_at(&goat_choices.at.scroll, offset);
}

static void goat_choices_wheel(float notches)
{
	menu_scroll_wheel(&goat_choices.at.scroll, notches, goat_wheel_rows());
}

struct menu_table_source const pc_menu_goat_choices_source =
{
	goat_choices_update, goat_choices_heading, goat_choices_cell, NULL, NULL, goat_choices_step, goat_choices_wheel,
	NULL, goat_choices_scroll_to,
};

/* port: the changes waiting in a list pop-up (screens/goat_changes.xml, M7
item 4): a row each, in settings_pending's order; A on one lets go of it */
static struct goat_popup goat_changes;

/* (a change waiting's row: its setting's spec row, the first that shows it;
FALSE where none does) */
static boolean goat_pending_row(short pending, struct goat_row *listed)
{
	short spec;

	if (pending < 0 || pending >= settings_pending.count)
		return FALSE;
	for (spec = 0; spec < settings_spec_row_count; spec++)
	{
		struct halo_menu_model_row const *row = goat_spec_row(spec);

		if (row && row->setting && !strcmp(row->setting, settings_pending.entries[pending].name))
		{
			listed->spec = spec;
			listed->heading = NULL;
			listed->screen = goat_model_screen(settings_spec_rows[spec].screen);
			listed->row = row;
			return TRUE;
		}
	}
	return FALSE;
}

static int goat_changes_takes(void *data, short row)
{
	(void)data;
	return row >= 0 && row < settings_pending.count;
}

static void goat_changes_update(struct menu_table_view *view)
{
	goat_popup_update(&goat_changes, view, settings_pending.count, 0, goat_changes_takes);
}

/* (a change's words: its setting's label, and its new value as its row
shows it, the revert arrow at its right) */
static void goat_changes_cell(short index, char const *column, int focused, struct menu_table_cell *cell)
{
	struct goat_row listed;
	boolean found;
	char text[160];

	(void)focused;
	if (index < 0 || index >= settings_pending.count)
		return;
	found = goat_pending_row(index, &listed);
	cell->frame = NONE;
	if (!strcmp(column, "label"))
		snprintf(text, sizeof(text), "%s", found ? settings_spec_rows[listed.spec].label :
			settings_pending.entries[index].name);
	else if (!strcmp(column, "value"))
	{
		text[0] = 0;
		if (found)
			goat_value_text(&listed, text, sizeof(text));
		if (!text[0])
			snprintf(text, sizeof(text), "%s", settings_pending.entries[index].value);
		cell->control = MENU_TABLE_CONTROL_NONE;
		cell->opens = MENU_TABLE_OPENS_REVERT;
	}
	else
		return;
	halo_menus_utf16(text, cell->text, MENU_TABLE_TEXT_LENGTH);
}

static int goat_changes_step(short vertical)
{
	menu_scroll_device(&goat_changes.scroll);
	menu_scroll_step(&goat_changes.scroll, vertical, goat_changes_takes, NULL);
	return TRUE;
}

static void goat_changes_wheel(float notches)
{
	menu_scroll_wheel(&goat_changes.scroll, notches, goat_wheel_rows());
}

static void goat_changes_scroll_to(float offset)
{
	goat_scroll_at(&goat_changes.scroll, offset);
}

struct menu_table_source const pc_menu_goat_changes_source =
{
	goat_changes_update, goat_choices_heading, goat_changes_cell, NULL, NULL, goat_changes_step, goat_changes_wheel,
	NULL, goat_changes_scroll_to,
};

static int goat_heading_click(short index, int go);

struct menu_table_source const pc_menu_goat_source =
{
	goat_update, goat_heading, goat_cell, goat_opened, NULL, goat_step, goat_wheel, goat_drag, goat_scroll_to,
	goat_heading_click,
};

/* whether GOAT H1's Settings takes the place of Settings' first page */
int pc_menu_goat_takes(void)
{
	return config_boolean("display.goat_menus");
}

/* a goat.* binding's value (UTF-8; nonzero if it has one): the tab shown
(its id: its name in lower case), the chosen row's label, the way to it
(its crumb) and its help, and the changes kept */
int pc_menu_goat_value(char const *name, char *value, unsigned long size)
{
	struct goat_row const *listed = goat_row_at(goat.chosen);

	value[0] = 0;
	if (goat_link_value(listed, name, value, size))
		return value[0] != 0;
	if (goat_help_value(name, value, size) || goat_expand_value(name, value, size))
		return value[0] != 0;
	if (goat_notice_value(name, value, size))
		return value[0] != 0;
	/* (KEEP or REVERT's, B7) */
	if (!strcmp(name, "goat.keep_text") || !strcmp(name, "goat.keep_revert") || !strcmp(name, "goat.keep_bar"))
		return goat_keep_value(name, value, size) && value[0] != 0;
	if (!strcmp(name, "goat.can_restart"))
		return goat_restart_value(value, size);
	/* (M6 item 8: BACK alone while nothing waits; APPLY too once a change
	does, feedback 2026-11-24-b) */
	if (!strcmp(name, "goat.changed") || !strcmp(name, "goat.unchanged"))
	{
		if ((settings_pending.count > 0) == !strcmp(name, "goat.changed"))
			snprintf(value, size, "1");
		return value[0] != 0;
	}
	if (!strcmp(name, "goat.tab"))
	{
		char const *tab = settings_spec_tabs[PIN(goat.tab, 0, settings_spec_tab_count - 1)];
		unsigned long index;

		for (index = 0; tab[index] && index + 1 < size; index++)
			value[index] = (char)tolower((unsigned char)tab[index]);
		value[index] = 0;
	}
	else if (!strcmp(name, "goat.title"))
	{
		if (listed)
			snprintf(value, size, "%s", settings_spec_rows[listed->spec].label);
	}
	else if (!strcmp(name, "goat.crumb"))
	{
		if (listed && listed->row->crumb)
			snprintf(value, size, "%s", listed->row->crumb);
	}
	else if (!strcmp(name, "goat.help"))
	{
		if (listed && listed->row->help && listed->row->setting && goat_stick_dead_zone(listed->row->setting))
			goat_stick_help(listed->row->setting, listed->row->help, value, size);
		else if (listed && listed->row->help)
			snprintf(value, size, "%s", listed->row->help);
		/* (and its note after, as the stock panel has it: menu_engine_row_help) */
		if (listed && listed->row->note)
			snprintf(value + strlen(value), size - strlen(value), "%s%s", value[0] ? " " : "", listed->row->note);
		/* (ABOUT's copy, R646: GOAT's alone, stock Settings' row unchanged) */
		if (listed && listed->row->key && !strcmp(listed->row->key, "about"))
			snprintf(value + strlen(value), size - strlen(value), "%sSelect it to copy this build's and your "
				"computer's details in one line, to paste into a problem report.", value[0] ? " " : "");
		/* (REPORT A PROBLEM's report names the build and the OS, R646:
		which, here) */
		if (listed && listed->row->key && !strcmp(listed->row->key, "report"))
		{
			char named[320];

			report_version_os_text(named, sizeof(named));
			goat_help_add(value, size, named);
		}
		/* (what a volume slider's % means, R650: its place, evenly louder to
		the ear, to 100; past it, the master's, the amplitude: settings_volume_amplitude) */
		if (listed && listed->row->curve && !strcmp(listed->row->curve, "volume"))
		{
			goat_help_add(value, size, "The % is the slider's place: each step sounds equally louder, and 0% mutes.");
			if (listed->row->most > 100.0)
				goat_help_add(value, size, "Past 100% it is the volume itself: 200% is double 100%'s.");
		}
		/* (a greyed-out row's reason first, R638: a long help is cut short
		at the panel's foot, and the reason is what the player needs) */
		if (listed && goat_row_dimmed(listed))
		{
			char reason[160];
			char rest[1024];

			if (settings_spec_rows[listed->spec].greyed_state[0])
				snprintf(reason, sizeof(reason), "Only with %s.", settings_spec_rows[listed->spec].greyed_state);
			else
				goat_dimmed_reason(listed, reason, sizeof(reason));
			if (reason[0])
			{
				snprintf(rest, sizeof(rest), "%s", value);
				snprintf(value, size, "%s%s%s", reason, rest[0] ? " " : "", rest);
			}
		}
	}
	else if (!strcmp(name, "goat.pins"))
	{
		/* (PINNED shown: items 16 and 17) */
		if (goat_pins_shown())
			snprintf(value, size, "1");
	}
	else if (!strcmp(name, "goat.can_pin"))
	{
		if (listed && !goat_link(listed))
			snprintf(value, size, "1");
	}
	else if (!strcmp(name, "goat.edited"))
	{
		/* (the chosen row has a change waiting: its RESET shown) */
		if (listed && goat_row_edited(listed))
			snprintf(value, size, "1");
	}
	else if (!strcmp(name, "goat.tab_edited"))
	{
		/* (the tabs with a change waiting, their ids: QUICK's its rows') */
		boolean edited[32];
		short tab, most = (short)PIN(settings_spec_tab_count, 0, (short)NUMBEROF(edited));

		goat_tabs_edited(edited, most);
		for (tab = 0; tab < most; tab++)
		{
			char const *id = settings_spec_tabs[tab];
			unsigned long at = strlen(value), letter;

			if (!edited[tab] || at + strlen(id) + 2 > size)
				continue;
			if (at)
				value[at++] = ' ';
			for (letter = 0; id[letter]; letter++)
				value[at++] = (char)tolower((unsigned char)id[letter]);
			value[at] = 0;
		}
	}
	/* (the row's default, on the panel's line under its title where the
	crumb was: goat_help_more; user 2026-11-26 item 9) */
	else if (!strcmp(name, "goat.default"))
		value[0] = 0;
	else if (!strcmp(name, "goat.pending"))
	{
		short restart = goat_restart_pending();

		if (settings_pending.count == 1)
			snprintf(value, size, "1 CHANGE");
		else if (settings_pending.count > 1)
			snprintf(value, size, "%d CHANGES", (int)settings_pending.count);
		if (restart)
			snprintf(value + strlen(value), size - strlen(value), " \302\267 %d AT RESTART", (int)restart);
	}
	else
		return FALSE;
	goat_help_more(listed, name, value, size);
	/* (OK's NOT SAVED: its cause and fix before the row's help, R630) */
	if (!strcmp(name, "goat.help"))
		goat_notice_help_first(value, size);
	if (!strcmp(name, "goat.help") || !strcmp(name, "goat.default"))
		goat_help_lit(value, size);
	return value[0] != 0;
}

/* an action of GOAT H1's Settings ("goat <what>"; row: the table's row it
is for, of those shown, NONE for the chosen one's): a tab shown, a row's value stepped
(left, right; A a choice's on, wrapping) or its page opened, OK (the changes
written and applied, as Settings' OK) and BACK (let go of, as Settings'
Cancel), then back to the screen before. FALSE if it did nothing */
int pc_menu_goat_action(struct widget_instance *widget, struct event_record *event, char const *name, short row,
	int *deleted)
{
	struct goat_row const *listed;
	boolean changed = FALSE;
	boolean widget_deleted = FALSE;

	*deleted = FALSE;
	/* port: (a value of the list pop-up chosen: the row's, kept as a change;
	then the pop-up closed, M5) */
	if (!strcmp(name, "goat choose"))
	{
		struct pc_menu_setting *setting;
		short current = goat_choice_index(&goat_choices.listed, &setting);
		short index = (short)(row == NONE ? goat_choices.at.chosen : goat_choices.at.first + row);

		if (!goat_choices_takes(NULL, index))
		{
			ui_play_audio_feedback_sound(SOUND_ERROR);
			return TRUE;
		}
		if (index != current)
			goat_choice_set(setting, index);
		ui_play_audio_feedback_sound(SOUND_CURSOR);
		menu_tags_back(widget, event, &widget_deleted);
		*deleted = widget_deleted;
		return TRUE;
	}
	/* port: (the changes waiting: their pop-up, as the band's "N CHANGES"
	or View opens it; A on a row lets go of its change, the pop-up closed
	with the last; REVERT and SAVE ask first, then let go of or save them
	all, staying on Settings; M7 item 4) */
	if (!strcmp(name, "goat changes"))
	{
		if (!settings_pending.count || (goat.typing && !goat.keyboard_up && text_field_editing(NULL)))
			return TRUE;
		goat_changes.fresh = TRUE;
		menu_table_popup_anchor.rows = settings_pending.count;
		menu_table_popup_anchor.width = 0;
		if (!menu_tags_open(widget, event, "screens/goat_changes", &widget_deleted))
			platform_log("menus: GOAT settings: there is no screen screens/goat_changes");
		*deleted = widget_deleted;
		return TRUE;
	}
	if (!strcmp(name, "goat changes row"))
	{
		short index = (short)(row == NONE ? goat_changes.chosen : goat_changes.first + row);

		if (!goat_changes_takes(NULL, index))
		{
			ui_play_audio_feedback_sound(SOUND_ERROR);
			return TRUE;
		}
		settings_pending_remove(settings_pending.entries[index].name);
		ui_play_audio_feedback_sound(SOUND_CURSOR);
		if (!settings_pending.count)
		{
			menu_tags_back(widget, event, &widget_deleted);
			*deleted = widget_deleted;
		}
		return TRUE;
	}
	if (!strcmp(name, "goat changes revert") || !strcmp(name, "goat changes save"))
	{
		char const *asks = !strcmp(name, "goat changes revert") ? "screens/goat_revert_all" : "screens/goat_save_all";

		if (!menu_tags_open(widget, event, asks, &widget_deleted))
			platform_log("menus: GOAT settings: there is no screen %s", asks);
		*deleted = widget_deleted;
		return TRUE;
	}
	if (!strcmp(name, "goat changes revert ok") || !strcmp(name, "goat changes save ok"))
	{
		boolean editing = player_ui_get_edit_player_profile() != NULL;
		long profile_index = player_ui_get_edit_profile_index();
		short local_player_index = widget->local_player_index;

		/* (the question closed: Settings under it, the changes pop-up gone as
		the question took its place, one pop-up at a time) */
		menu_tags_back(widget, event, &widget_deleted);
		*deleted = widget_deleted;
		if (!strcmp(name, "goat changes revert ok"))
		{
			platform_log("menus: GOAT settings: %d changes reverted", (int)settings_pending.count);
			settings_pending_clear();
			ui_play_audio_feedback_sound(SOUND_CURSOR);
		}
		else
		{
			short restart = goat_restart_pending();
			short keep = goat_keep_take();
			struct widget_instance *settings;

			platform_log("menus: GOAT settings: %d changes saved", (int)settings_pending.count);
			settings_pending_write(TRUE);
			if (!goat_not_saved_stay(editing, profile_index) && !goat_restart_stay(restart, editing, profile_index))
			{
				if (editing && !player_ui_get_edit_player_profile())
					player_ui_begin_editing_profile(profile_index);
				ui_play_audio_feedback_sound(SOUND_CURSOR);
			}
			/* (a display change: KEEP or REVERT, over Settings, B7) */
			settings = keep ? ui_widget_port_active_screen(local_player_index) : NULL;
			if (settings)
				goat_keep_open(settings, event, FALSE, editing, profile_index, NULL);
		}
		goat.kept_count = 0;
		goat.refocus = TRUE;
		return TRUE;
	}
	if (!strncmp(name, "goat tab ", 9))
	{
		short tab;

		for (tab = 0; tab < settings_spec_tab_count; tab++)
		{
			if (!_stricmp(settings_spec_tabs[tab], name + 9))
			{
				goat_tab_show(tab);
				return TRUE;
			}
		}
		return FALSE;
	}
	/* port: (B5: the question as B leaves, screens/goat_leave.xml: SAVE saves
	the changes as APPLY does, DISCARD lets go of them, then back from
	Settings, the question closed first) */
	/* port: (screens/goat_keep.xml's KEEP and REVERT, B7) */
	if (!strcmp(name, "goat keep") || !strcmp(name, "goat keep revert"))
		return goat_keep_action(widget, event, name, deleted);
	if (!strcmp(name, "goat leave save") || !strcmp(name, "goat leave discard"))
	{
		short local_player_index = widget->local_player_index;
		struct widget_instance *settings;

		menu_tags_back(widget, event, &widget_deleted);
		*deleted = widget_deleted;
		settings = ui_widget_port_active_screen(local_player_index);
		if (!settings)
			return TRUE;
		goat.away = FALSE;
		goat.kept_count = 0;
		if (!strcmp(name, "goat leave save"))
		{
			boolean editing = player_ui_get_edit_player_profile() != NULL;
			long profile_index = player_ui_get_edit_profile_index();
			short restart = goat_restart_pending();
			short keep = goat_keep_take();
			boolean stays;

			platform_log("menus: GOAT settings: leaving, %d changes saved", (int)settings_pending.count);
			settings_pending_write(TRUE);
			stays = goat_not_saved_stay(editing, profile_index) || goat_restart_stay(restart, editing, profile_index);
			/* (a display change: KEEP or REVERT first, B7) */
			if (keep && goat_keep_open(settings, event, !stays, editing, profile_index, NULL))
				return TRUE;
			if (stays)
				return TRUE;
		}
		else
		{
			platform_log("menus: GOAT settings: leaving, %d changes let go of", (int)settings_pending.count);
			settings_pending_clear();
			player_ui_end_editing_profile();
		}
		menu_tags_back(settings, event, &widget_deleted);
		return TRUE;
	}
	/* (B: back; at a tab's list with changes waiting, the question first,
	B5; in a page, back to the tab's list, the changes kept; while a number
	is typed, only it, M6 item 8) */
	if (!strcmp(name, "goat cancel"))
	{
		if (!(goat.typing && !goat.keyboard_up && text_field_editing(NULL)) && !goat_in_submenu() &&
			!(goat_help_shown() && goat_help.depth) && settings_pending.count)
		{
			platform_log("menus: GOAT settings: leaving with %d changes: asked", (int)settings_pending.count);
			if (!menu_tags_open(widget, event, "screens/goat_leave", &widget_deleted))
				platform_log("menus: GOAT settings: there is no screen screens/goat_leave");
			*deleted = widget_deleted;
			return TRUE;
		}
		name = "goat back";
	}
	/* (B while a number is typed: let go of, on the screen still; OK: kept
	first) */
	if (goat.typing && !goat.keyboard_up && text_field_editing(NULL) && strncmp(name, "goat tab ", 9))
	{
		if (!strcmp(name, "goat back"))
		{
			text_field_end(FALSE);
			ui_play_audio_feedback_sound(SOUND_BACK);
			return TRUE;
		}
		if (strcmp(name, "goat ok") && strcmp(name, "goat apply") && strcmp(name, "goat row"))
			return TRUE;
		if (strcmp(name, "goat row"))
			text_field_end(TRUE);
	}
	if (!strcmp(name, "goat back") && (goat_submenu_back() || goat_help_back()))
		return TRUE;
	if (!strcmp(name, "goat restart"))
		return goat_restart_now();
	/* (feedback 2026-11-24-b: APPLY (Y, F) saves every change waiting as the
	changes pop-up's SAVE does, Settings staying up on the page or the tab's
	list; none waiting, nothing, held, so a second press never leaves nor
	types into search. B leaves, asking first: "goat cancel") */
	if (!strcmp(name, "goat apply"))
	{
		boolean editing = player_ui_get_edit_player_profile() != NULL;
		long profile_index = player_ui_get_edit_profile_index();
		short restart, keep;

		if (!settings_pending.count)
			return TRUE;
		restart = goat_restart_pending();
		keep = goat_keep_take();
		goat.kept_count = 0;
		platform_log("menus: GOAT settings: APPLY, %d changes saved", (int)settings_pending.count);
		settings_pending_write(TRUE);
		if (!goat_not_saved_stay(editing, profile_index) && !goat_restart_stay(restart, editing, profile_index))
		{
			if (editing && !player_ui_get_edit_player_profile())
				player_ui_begin_editing_profile(profile_index);
			ui_play_audio_feedback_sound(SOUND_CURSOR);
		}
		/* (a display change: KEEP or REVERT, over Settings, B7) */
		if (keep)
			goat_keep_open(widget, event, FALSE, editing, profile_index, deleted);
		return TRUE;
	}
	if (!strcmp(name, "goat ok") || !strcmp(name, "goat back"))
	{
		goat.away = FALSE;
		goat.kept_count = 0;
		if (!strcmp(name, "goat ok"))
		{
			boolean editing = player_ui_get_edit_player_profile() != NULL;
			long profile_index = player_ui_get_edit_profile_index();
			short restart = goat_restart_pending();
			short keep = goat_keep_take();
			boolean stays;

			platform_log("menus: GOAT settings OK, %d changes", (int)settings_pending.count);
			settings_pending_write(TRUE);
			stays = goat_not_saved_stay(editing, profile_index) || goat_restart_stay(restart, editing, profile_index);
			/* (a display change: KEEP or REVERT first, B7) */
			if (keep && goat_keep_open(widget, event, !stays, editing, profile_index, deleted))
				return TRUE;
			if (stays)
				return TRUE;
			/* (OK in a page: back to the tab's list, the profile
			still being edited, M6 item 8) */
			if (goat_in_submenu())
			{
				if (editing && !player_ui_get_edit_player_profile())
					player_ui_begin_editing_profile(profile_index);
				return goat_submenu_back();
			}
		}
		else
		{
			settings_pending_clear();
			player_ui_end_editing_profile();
		}
		menu_tags_back(widget, event, &widget_deleted);
		*deleted = widget_deleted;
		return TRUE;
	}
	/* (the action's row is the table's shown one: after goat.first) */
	/* port: (A on a HELP row: its link's page, item 15) */
	if (!strcmp(name, "goat row") && goat_help_shown())
		return goat_help_open(row == NONE ? goat.chosen : (short)(goat.first + row));
	/* port: (A, Enter or Space on a long group's expand row, R583) */
	if (goat_expand_at(row == NONE ? goat.chosen : (short)(goat.first + row)))
	{
		if (!strcmp(name, "goat row"))
			return goat_expand_toggle(row == NONE ? goat.chosen : (short)(goat.first + row));
		return FALSE;
	}
	listed =goat_row_at(row == NONE ? goat.chosen : (short)(goat.first + row));
	if (!listed)
		return FALSE;
	if (goat_link(listed))
		return goat_link_action(listed, name);
	if (!strcmp(name, "goat pin"))
	{
		goat_pin_row(listed);
		return TRUE;
	}
	if (!strcmp(name, "goat reset"))
	{
		/* (C15: X lets go of the row's change waiting) */
		if (!goat_row_edited(listed))
			return FALSE;
		/* (the controller's X: as it is released, unless it stepped a
		slider ten steps while held, goat_hold) */
		if (goat_x_held())
		{
			goat_hold.reset_waiting = TRUE;
			goat_hold.stepped = FALSE;
			goat_hold.reset_row = goat.chosen;
			return TRUE;
		}
		settings_pending_remove(listed->row->setting);
		ui_play_audio_feedback_sound(SOUND_CURSOR);
		return TRUE;
	}
	if (goat_row_dimmed(listed))
	{
		short by = goat_dimmed_by(listed);

		/* (C16: A on a dimmed row chooses the row that dims it, on its tab;
		not the VR tab's while the headset is not running, the tab hidden) */
		if (!strcmp(name, "goat row") && by != NONE &&
			(_stricmp(settings_spec_tabs[settings_spec_rows[by].tab], "vr") || halo_menus_platform("vr", 2) > 0))
		{
			goat.tab = settings_spec_rows[by].tab;
			goat.jump = (short)(by + 1);
			goat.refocus = TRUE;
			ui_play_audio_feedback_sound(SOUND_CURSOR);
			return TRUE;
		}
		ui_play_audio_feedback_sound(SOUND_ERROR);
		return TRUE;
	}
	if (!strcmp(name, "goat left") || !strcmp(name, "goat right"))
	{
		short step = (short)(!strcmp(name, "goat left") ? -1 : 1);

		/* (a step with X held: X's RESET not taken as it is released) */
		if (goat_x_held())
			goat_hold.stepped = TRUE;
		if (!strcmp(listed->row->kind, "choice"))
			changed = goat_choice_step(listed, step, FALSE);
		else if (!strcmp(listed->row->kind, "slider"))
			changed = goat_slider_step(listed, step);
		if (changed)
			ui_play_audio_feedback_sound(SOUND_CURSOR);
		return TRUE;
	}
	if (!strcmp(name, "goat row"))
	{
		char const *page;
		short index;

		/* (a click or a tap on its segments or bar: the choice, the value
		there) */
		/* port: (a double click on a slider's bar: its number typed, any
		slider's, M5) */
		if (menu_table_control_pick == MENU_TABLE_CONTROL_TYPED)
		{
			/* (its first click undone; a choice bar's: nothing more, its
			first click taken, no list, user 2026-11-26 item 15) */
			if (!goat.typing && !strcmp(listed->row->kind, "slider"))
			{
				goat_undo_click(listed);
				goat_type_begin(widget, listed);
			}
			goat.undo_row = 0;
			return TRUE;
		}
		/* (Ctrl and a click on a slider's bar: its number typed, R581) */
		if (menu_table_control_pick != NONE && !goat.typing && !strcmp(listed->row->kind, "slider") &&
			goat_step_scale() == MENU_READOUT_FINE)
		{
			goat_type_begin(widget, listed);
			return TRUE;
		}
		/* port: (a click on a slider's bar: the bar moved there at once, its
		change before kept for a double click, user 2026-11-26 item 7) */
		if (menu_table_control_pick != NONE && !goat.typing && !strcmp(listed->row->kind, "slider"))
		{
			goat_undo_keep(listed);
			goat.engaged = goat.undo_row;
			if (goat_pick(listed, menu_table_control_pick))
				ui_play_audio_feedback_sound(SOUND_CURSOR);
			return TRUE;
		}
		if (menu_table_control_pick != NONE && !goat.typing)
		{
			if (goat_pick(listed, menu_table_control_pick))
				ui_play_audio_feedback_sound(SOUND_CURSOR);
			return TRUE;
		}
		if (!strcmp(listed->row->kind, "choice") && !goat_page_held(listed))
		{
			/* port: (a choice of many, or a list's: its values in a pop-up
			under it, M5) */
			if (!goat.typing && goat_choice_listed(listed))
			{
				struct pc_menu_setting *setting;

				goat_choice_index(listed, &setting);
				goat_choices.listed = *listed;
				goat_choices.at.fresh = TRUE;
				menu_table_popup_anchor.rows = (short)(setting ? setting->value_count : 0);
				if (!menu_tags_open(widget, event, "screens/goat_choices", &widget_deleted))
					platform_log("menus: GOAT settings: there is no screen screens/goat_choices");
				*deleted = widget_deleted;
				return TRUE;
			}
			{
				struct pc_menu_setting *setting;

				goat_choice_index(listed, &setting);
				if (goat_choice_step(listed, 1, goat_choice_wraps(listed, setting)))
					ui_play_audio_feedback_sound(SOUND_CURSOR);
			}
			return TRUE;
		}
		if (!strcmp(listed->row->kind, "slider"))
		{
			/* (TYPED_NUMBER's: A types its number, A again keeps it) */
			if (goat.typing && text_field_editing(NULL))
				text_field_end(TRUE);
			else if (!goat.typing && (settings_spec_rows[listed->spec].flags & SETTINGS_SPEC_TYPED_NUMBER))
				goat_type_begin(widget, listed);
			return TRUE;
		}
		/* (ABOUT: its details copied, R646) */
		if (listed->row->key && !strcmp(listed->row->key, "about"))
		{
			goat_about_copy();
			return TRUE;
		}
		page = goat_row_page(listed);
		if (!page)
			return FALSE;
		memcpy(goat.kept, settings_pending.entries, sizeof(goat.kept));
		goat.kept_count = settings_pending.count;
		for (index = 0; index < goat.kept_count; index++)
		{
			if (!setting_text(goat.kept[index].name, goat.kept_stored[index], sizeof(goat.kept_stored[index]), FALSE))
				goat.kept_stored[index][0] = 0;
		}
		goat.profile_index = player_ui_get_edit_profile_index();
		goat.away = TRUE;
		if (!menu_tags_open(widget, event, page, &widget_deleted))
		{
			goat.away = FALSE;
			platform_log("menus: GOAT settings: there is no screen %s", page);
		}
		*deleted = widget_deleted;
		return TRUE;
	}
	return FALSE;
}

/* ---- submenu pages (BACKLOG B0: a cluster of a tab's rows on its own
page, one level deep; goat_submenu.inc lists them). On a tab's page a
submenu is one row, its link (heading: the submenu's name; spec, screen and
row: its first row shown's), at its first row's place; A opens its page, B
there comes back to the link. Kept apart from the code above while M5
rewrites it. ---- */

/* the most spec rows the submenu lists look over (settings_spec_rows: past
it, a row is not shown) */
#define GOAT_SUBMENU_SPEC_ROWS 512

static struct goat_submenu goat_sub;
/* whether this refocus's page was chosen (once per refocus: back clears) */
static boolean goat_sub_refocused;
static struct goat_submenu_row goat_sub_rows[GOAT_SUBMENU_SPEC_ROWS];

/* each spec row's tab and submenu; shown: of the tab shown (goat_spec_row's) */
static short goat_submenu_rows(boolean shown)
{
	short count = (short)MIN(settings_spec_row_count, GOAT_SUBMENU_SPEC_ROWS);
	short index;

	for (index = 0; index < count; index++)
	{
		struct settings_spec_row const *spec_row = &settings_spec_rows[index];

		goat_sub_rows[index].tab = spec_row->tab;
		goat_sub_rows[index].submenu = spec_row->submenu ? spec_row->submenu : "";
		goat_sub_rows[index].shown = shown && spec_row->tab == goat.tab && goat_spec_row(index) != NULL;
	}
	return count;
}

/* each frame, before the rows are listed: on a refocus, the page it is on
(a jump to a submenu's row opens its page; back, a tab or the screen opened
its tab's) */
static void goat_submenu_frame(void)
{
	if (!goat.refocus)
	{
		goat_sub_refocused = FALSE;
		return;
	}
	if (goat_sub_refocused)
		return;
	goat_sub_refocused = TRUE;
	if (goat.tab == 0 || goat_help_shown())
	{
		goat_sub.name = NULL;
		goat_sub.back = FALSE;
		return;
	}
	goat_submenu_refocus(&goat_sub, goat_sub_rows, goat_submenu_rows(FALSE), goat.jump);
}

/* port: a submenu's page's first heading: the tab it was opened from, a
back arrow (U+2039) before it, "< GRAPHICS" (user 2026-11-26 items 3, 5: not
the submenu's own name, which its link already gave; B goes back there) */
static char goat_sub_back[64];

/* port: a submenu's first heading, "< GRAPHICS", is the way back: a click
or a tap on it goes back to its tab as B does (user 2026-11-26) */
static int goat_heading_click(short index, int go)
{
	if (index < 0 || index >= goat.count || !goat_in_submenu() || goat.rows[index].heading != goat_sub_back)
		return FALSE;
	return go ? goat_submenu_back() : TRUE;
}

/* the tab's rows (not QUICK's): its page's, or the submenu's page's under
its tab's name, as back */
static void goat_list_tab(char const **section)
{
	struct goat_submenu_entry entries[GOAT_ROWS];
	short count = goat_submenu_list(goat_sub_rows, goat_submenu_rows(TRUE), goat.tab, goat_sub.name, entries,
		GOAT_ROWS);
	short index;

	if (goat_sub.name && goat_sub.name[0] && goat.count < GOAT_ROWS - 1)
	{
		struct goat_row *listed = &goat.rows[goat.count++];

		snprintf(goat_sub_back, sizeof(goat_sub_back), "\342\200\271 %s", settings_spec_tabs[goat.tab]);
		listed->spec = NONE;
		listed->heading = goat_sub_back;
		listed->screen = NULL;
		listed->row = NULL;
	}
	for (index = 0; index < count; index++)
	{
		struct settings_spec_row const *spec_row = &settings_spec_rows[entries[index].spec];
		struct goat_row *listed;

		if (!entries[index].link)
		{
			goat_list_add(entries[index].spec, section);
			continue;
		}
		if (goat.count >= GOAT_ROWS - 1)
			break;
		/* (a link: under the heading before it) */
		listed = &goat.rows[goat.count++];
		listed->spec = entries[index].spec;
		listed->heading = spec_row->submenu;
		listed->screen = goat_model_screen(spec_row->screen);
		listed->row = goat_spec_row(entries[index].spec);
	}
}

/* whether a row listed is a submenu's link */
static boolean goat_link(struct goat_row const *listed)
{
	return listed && listed->spec != NONE && listed->heading != NULL;
}

/* whether a link's submenu has a change waiting */
static boolean goat_link_edited(struct goat_row const *listed)
{
	short count = goat_submenu_rows(FALSE);
	short index;

	for (index = 0; index < count; index++)
	{
		if (goat_submenu_member(goat_sub_rows, index, listed->heading) && goat_spec_pending(index))
			return TRUE;
	}
	return FALSE;
}

/* a link's cells: the submenu's name, and the mark of a row opening a page */
static void goat_link_cell(struct goat_row const *listed, char const *column, struct menu_table_cell *cell)
{
	char text[96];

	cell->edited = (short)goat_link_edited(listed);
	cell->disabled = FALSE;
	if (!strcmp(column, "label"))
		snprintf(text, sizeof(text), "%s", listed->heading);
	else if (!strcmp(column, "value"))
	{
		snprintf(text, sizeof(text), "%s", GOAT_OPENS);
		cell->opens = MENU_TABLE_OPENS_PAGE;
	}
	else
		return;
	halo_menus_utf16(text, cell->text, MENU_TABLE_TEXT_LENGTH);
}

/* a link's goat.* binding (TRUE where it is the link's own: value then
set): its title, crumb and help the submenu's, and its RESET never shown */
static boolean goat_link_value(struct goat_row const *listed, char const *name, char *value, unsigned long size)
{
	if (!goat_link(listed))
		return FALSE;
	if (!strcmp(name, "goat.title"))
		snprintf(value, size, "%s", listed->heading);
	else if (!strcmp(name, "goat.crumb"))
		snprintf(value, size, "%s \342\200\272 %s", settings_spec_tabs[PIN(goat.tab, 0, settings_spec_tab_count - 1)],
			listed->heading);
	else if (!strcmp(name, "goat.help"))
		snprintf(value, size, "Opens %s.", listed->heading);
	else if (!strcmp(name, "goat.edited"))
		value[0] = 0;
	else
		return FALSE;
	return TRUE;
}

/* a link's action: A opens its submenu's page on its first row; nothing
else does anything */
static boolean goat_link_action(struct goat_row const *listed, char const *name)
{
	struct goat_submenu_entry link;

	if (strcmp(name, "goat row"))
		return FALSE;
	link.spec = listed->spec;
	link.link = TRUE;
	goat.jump = goat_submenu_enter(&link);
	goat.refocus = TRUE;
	ui_play_audio_feedback_sound(SOUND_CURSOR);
	return TRUE;
}

/* B on a submenu's page: back to its tab's page, on its link (FALSE on a
tab's page: B leaves the screen) */
/* whether a tab's page is open (B goes back to the tab's list) */
static boolean goat_in_submenu(void)
{
	return goat.tab != 0 && goat_sub.name && goat_sub.name[0];
}

/* (the page shown, for a long group's slot: its submenu's name, NULL on a
tab's page) */
static char const *goat_expand_page(void)
{
	return goat_in_submenu() ? goat_sub.name : NULL;
}

static boolean goat_submenu_back(void)
{
	short jump;

	if (!goat_in_submenu())
		return FALSE;
	jump = goat_submenu_leave(&goat_sub, goat_sub_rows, goat_submenu_rows(TRUE), goat.tab);
	goat.jump = jump;
	goat.refocus = TRUE;
	ui_play_audio_feedback_sound(SOUND_BACK);
	return TRUE;
}

/* ---- notices and config honesty (BACKLOG B1; goat_notice.inc words them).
OK's settings that could not be written stay waiting, the screen stays, and
the band says which. The help gives the row's default and whether the player
set it, and a value hand-set in config.toml that the row cannot show. ---- */

int config_is_set(char const *name);
int config_write_error(void);
void report_about_text(char *text, size_t size);
void platform_clipboard_set(char const *text);

/* the band's notice, in the place of the changes' count (empty: none),
and the changes waiting as it was made */
static char goat_notice[96];
static short goat_notice_changes;
/* while OK's NOT SAVED notice stands: its cause and fix, first in the help
panel (R630) */
static char goat_notice_help[192];

/* the screen opened: no notice */
static void goat_notice_clear(void)
{
	goat_notice[0] = 0;
	goat_notice_help[0] = 0;
}

/* a notice for the band, the changes waiting now its own */
static void goat_notice_set(char const *text)
{
	snprintf(goat_notice, sizeof(goat_notice), "%s", text);
	goat_notice_help[0] = 0;
	goat_notice_changes = settings_pending.count;
}

/* A on ABOUT: the build and system details copied, for a problem report
(R646, V246; report.c's report_about_text; nothing is sent, and a test run
leaves the clipboard alone: sdl_platform.c's platform_clipboard_left_alone) */
static void goat_about_copy(void)
{
	char text[640];

	report_about_text(text, sizeof(text));
	platform_clipboard_set(text);
	platform_log("menus: GOAT settings ABOUT: build and system details copied");
	goat_notice_set("COPIED: BUILD AND SYSTEM DETAILS");
	ui_play_audio_feedback_sound(SOUND_CURSOR);
}

/* after OK's writes: the settings not written kept waiting, the profile
edited again, and the band saying so; FALSE (all written): the screen goes */
static boolean goat_not_saved_stay(boolean editing, long profile_index)
{
	char const *label = NULL;
	short index;

	if (!settings_write_failed.count)
	{
		goat_notice_clear();
		return FALSE;
	}
	for (index = 0; index < settings_write_failed.count; index++)
		settings_pending_set(settings_write_failed.entries[index].name, settings_write_failed.entries[index].value);
	/* (the first's label, its spec row's) */
	for (index = 0; index < settings_spec_row_count && !label; index++)
	{
		struct halo_menu_model_row const *row = goat_spec_row(index);

		if (row && row->setting && !strcmp(row->setting, settings_write_failed.entries[0].name))
			label = settings_spec_rows[index].label;
	}
	goat_notice_not_saved(settings_write_failed.count, label, goat_notice, sizeof(goat_notice));
	goat_notice_not_saved_help(config_write_error(), goat_notice_help, sizeof(goat_notice_help));
	goat_notice_changes = settings_pending.count;
	platform_log("menus: GOAT settings OK: %s (%s)", goat_notice, goat_notice_help);
	if (editing && !player_ui_get_edit_player_profile())
		player_ui_begin_editing_profile(profile_index);
	goat.refocus = TRUE;
	ui_play_audio_feedback_sound(SOUND_ERROR);
	return TRUE;
}

/* the band's text while there is a notice (TRUE: goat.pending's); a change
made since lets it go, the count back */
static boolean goat_notice_value(char const *name, char *value, unsigned long size)
{
	if (goat_notice[0] && settings_pending.count != goat_notice_changes)
		goat_notice_clear();
	if (strcmp(name, "goat.pending") || !goat_notice[0])
		return FALSE;
	snprintf(value, size, "%s", goat_notice);
	return TRUE;
}

/* the help panel's text with OK's NOT SAVED cause and fix before it, while
that notice stands (R630) */
static void goat_notice_help_first(char *value, unsigned long size)
{
	char row_help[1024];

	if (!goat_notice[0] || !goat_notice_help[0])
		return;
	snprintf(row_help, sizeof(row_help), "%s", value);
	snprintf(value, size, "%s%s%s", goat_notice_help, row_help[0] ? " " : "", row_help);
}

/* port: the help's *words* lit white (user 2026-11-24 item 9: a few that
matter, its default and the player's value among them): each pair of stars
about them, the first before a letter and the second after one, made the
mark that lights words (U+E000, draw_string.c's DRAW_STRING_PORT_LIT); a
star alone, or one with a space after it, stays a star */
static void goat_help_lit(char *value, unsigned long size)
{
	char lit[1024];
	unsigned long at = 0, index, close;

	for (index = 0; value[index] && at + 4 < sizeof(lit); index++)
	{
		if (value[index] == '*' && value[index + 1] && value[index + 1] != ' ' && value[index + 1] != '*' &&
			(close = (unsigned long)(strchr(value + index + 1, '*') ? strchr(value + index + 1, '*') - value : 0)) &&
			value[close - 1] != ' ')
		{
			unsigned long letter;

			lit[at++] = '\xEE'; lit[at++] = '\x80'; lit[at++] = '\x80';
			for (letter = index + 1; letter < close && at + 4 < sizeof(lit); letter++)
				lit[at++] = value[letter];
			lit[at++] = '\xEE'; lit[at++] = '\x80'; lit[at++] = '\x80';
			index = close;
			continue;
		}
		lit[at++] = value[index];
	}
	lit[at] = 0;
	snprintf(value, size, "%s", lit);
}

/* a line added to the help (after a space) */
static void goat_help_add(char *value, unsigned long size, char const *line)
{
	unsigned long at = strlen(value);

	if (!line[0] || at + 2 >= size)
		return;
	snprintf(value + at, size - at, "%s%s", at ? " " : "", line);
}

/* the help's lines before the row's own (the panel's lines cut its end): a
value hand-set in config.toml the row cannot show (none while a change
waits), then its default and whether the player set it */
static void goat_help_more(struct goat_row const *listed, char const *name, char *value, unsigned long size)
{
	struct pc_menu_setting *setting = NULL;
	struct settings_slider const *slider = NULL;
	char const *key;
	char fallback[96], word[96], shown[96], stored[96], line[192], more[400];
	boolean choice, set_by_you;
	double number;
	short index;

	boolean on_default = !strcmp(name, "goat.default");

	if ((strcmp(name, "goat.help") && !on_default) || !listed || goat_link(listed) || !listed->row ||
		!(key = listed->row->setting))
		return;
	more[0] = 0;
	choice = !strcmp(listed->row->kind, "choice");
	if (!choice && (slider = settings_slider_made(listed->row)) == NULL)
		return;
	if (!on_default && !settings_pending_value(key) && goat_stored_text(key, stored, sizeof(stored)))
	{
		line[0] = 0;
		if (choice)
			goat_notice_unshown(stored, 0, 0.0, 0.0, goat_choice_index(listed, &setting) != NONE, line, sizeof(line));
		else if (!settings_slider_text_value(slider, stored, &number))
			goat_notice_unshown(stored, 1, slider->typed_least, slider->typed_most, 0, line, sizeof(line));
		/* (a volume's kept as an amplitude, its range a place's: not said) */
		else if (!slider->volume && !settings_slider_valid(slider, number))
			goat_notice_unshown(stored, 1, slider->typed_least, slider->typed_most, 0, line, sizeof(line));
		goat_help_add(more, sizeof(more), line);
	}
	if (!goat_default_text(key, fallback, sizeof(fallback)))
		fallback[0] = 0;
	word[0] = 0;
	if (choice)
	{
		goat_choice_index(listed, &setting);
		for (index = 0; setting && index < setting->value_count; index++)
		{
			if (settings_values_same(setting->values[index], fallback))
			{
				goat_choice_word(listed, setting, index, word, sizeof(word));
				break;
			}
		}
	}
	else if (settings_slider_text_value(slider, fallback, &number))
		settings_slider_text(slider, number, word, sizeof(word));
	goat_value_text(listed, shown, sizeof(shown));
	/* (set by you: config.toml has it, or a profile's value is not its default) */
	if (strncmp(key, "profile.", 8) && !config_per_player(key))
		set_by_you = config_is_set(key) != 0;
	else
		set_by_you = goat_stored_text(key, stored, sizeof(stored)) && !settings_values_same(stored, fallback);
	/* (a value the row cannot show: its line says what was set; the
	default's and the player's value's words lit, goat_help_lit) */
	if (word[0])
	{
		char marked[100];

		snprintf(marked, sizeof(marked), "*%s*", word);
		snprintf(word, sizeof(word), "%s", marked);
		snprintf(marked, sizeof(marked), "*%s*", shown);
		snprintf(shown, sizeof(shown), "%s", marked);
	}
	/* (the default on its own line, goat.default; the body says set by you
	alone, user 2026-11-26 item 9) */
	if (on_default)
	{
		goat_notice_default(word, shown, FALSE, value, size);
		return;
	}
	if (set_by_you && !more[0] && word[0])
	{
		if (!shown[0] || !strcmp(word, shown))
			snprintf(line, sizeof(line), "Set by you.");
		else
			snprintf(line, sizeof(line), "Set by you: %s.", shown);
		goat_help_add(more, sizeof(more), line);
	}
	if (more[0])
	{
		goat_help_add(more, sizeof(more), value);
		snprintf(value, size, "%s", more);
	}
}

/* ---- restart and apply (BACKLOG B2). OK that saved a change that applies
at restart stays once and says so; RESTART NOW (RT) starts the game again
where dlss_addon.c's may (at the menus, no game played nor hosted). ---- */

int pc_menu_restart_allowed(void);

/* a change that applies at restart was saved this session */
static boolean goat_restart_owed;

/* after OK's writes (all written): restart's changes among them stay the
screen, the band saying so (FALSE: none, the screen goes) */
static boolean goat_restart_stay(short restart, boolean editing, long profile_index)
{
	if (restart <= 0)
		return FALSE;
	goat_restart_owed = TRUE;
	goat_notice_set(pc_menu_restart_allowed() ? "SAVED: RESTART TO APPLY" : "SAVED: APPLIES AT NEXT START");
	platform_log("menus: GOAT settings OK: %d at restart", (int)restart);
	if (editing && !player_ui_get_edit_player_profile())
		player_ui_begin_editing_profile(profile_index);
	goat.refocus = TRUE;
	return TRUE;
}

/* goat.can_restart: RESTART NOW's, while a saved change waits for it and
the game may start again */
static boolean goat_restart_value(char *value, unsigned long size)
{
	if (goat_restart_owed && pc_menu_restart_allowed())
		snprintf(value, size, "yes");
	return value[0] != 0;
}

/* RESTART NOW: the game started again (as dlss_addon_restart does); returns
only if it could not be, the band saying so */
static boolean goat_restart_now(void)
{
	if (!goat_restart_owed || !pc_menu_restart_allowed())
		return FALSE;
#if !defined(HALO_ANDROID) && !defined(HALO_IOS)
	{
		int update_relaunch(void);

		platform_log("menus: GOAT settings: restarting the game");
		report_session_handover(1);
		if (update_relaunch())
			exit(EXIT_SUCCESS);
		report_session_handover(0);
	}
#endif
	platform_log("menus: GOAT settings: the game could not be restarted");
	goat_notice_set("COULD NOT RESTART: QUIT AND START AGAIN");
	ui_play_audio_feedback_sound(SOUND_ERROR);
	return TRUE;
}
