/*
SETTINGS_SPEC.H

GOAT H1's Settings screen's rows (display.goat_menus; docs/menu_screens.md,
"GOAT H1's Settings"), settings_spec.inc's, which tools/settings_spec.py
writes from the screen's spec (tools/settings_spec.json): the screen's tabs
in order, each tab's rows in order, and for each the row of the menu engine's
settings model (port/assets/menus/model/settings.xml) it shows. The row's
value, choices, range, conditions and help are that row's, so the table only
says where a row goes and how it is drawn. goat_settings.inc lists them.
*/

#ifndef SETTINGS_SPEC_H
#define SETTINGS_SPEC_H

/* the control a row is drawn as (the spec's control) */
enum
{
	SETTINGS_SPEC_SWITCH,
	SETTINGS_SPEC_SEGMENTED,
	SETTINGS_SPEC_SLIDER,
	SETTINGS_SPEC_CYCLER,
	SETTINGS_SPEC_DROPDOWN,
	SETTINGS_SPEC_ACTION,
	SETTINGS_SPEC_KEYBIND,
	SETTINGS_SPEC_PATH,
	SETTINGS_SPEC_LIST
};

/* a row's flags: applied when the game restarts; kept or put back after a
count (a display mode's); a number may be typed; a key is pressed for it; a
change the player is asked about first */
#define SETTINGS_SPEC_RESTART 1
#define SETTINGS_SPEC_KEEP_REVERT 2
#define SETTINGS_SPEC_TYPED_NUMBER 4
#define SETTINGS_SPEC_KEY_CAPTURE 8
#define SETTINGS_SPEC_RISKY 16

struct settings_spec_row
{
	/* the spec's id, the index of its tab (settings_spec_tabs), its
	section's title and its label */
	char const *id;
	short tab;
	char const *section;
	char const *label;
	/* the model's screen (its widget's path) and row (its key; more than
	one, space-separated, where a platform or an add-on has its own: the
	first shown is) */
	char const *screen;
	char const *row;
	short control;
	unsigned short flags;
	/* the rows (ids, space-separated) that dim and hide it, and the spec's
	words for when; its search words; the submenu page it sits on ("" for
	its tab's page) */
	char const *greyed_by;
	char const *greyed_state;
	char const *hidden_by;
	char const *hidden_state;
	char const *search;
	char const *submenu;
	/* GOAT's own condition for the row (the model's terms, on its screen;
	NULL: none), a dimming the stock screen does not have (BACKLOG B3) */
	char const *enabled;
};

extern struct settings_spec_row const settings_spec_rows[];
extern char const *const settings_spec_tabs[];
/* QUICK's rows (indexes of settings_spec_rows) */
extern short const settings_spec_quick[];
extern short const settings_spec_tab_count;
extern short const settings_spec_row_count;
extern short const settings_spec_quick_count;

#endif
