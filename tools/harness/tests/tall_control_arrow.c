/*
TALL_CONTROL_ARROW.C (test)

A click on a tall screen's row's value's arrow steps it as the keys do
(menu_screen_tall.inc's tall_control_arrow, feedback 2026-11-24-b): before,
a click anywhere on the row ran its A, so its left arrow stepped right, and
at a list's end did nothing. Each arrow is as wide as the room the drawing
keeps for it at the place's ends: a plate's TALL_PLATE_ARROW_ROOM, a bar's
TALL_CONTROL_ARROW; none on a value opening a list, a page or the changes,
and none on segments. test_tall_control_arrow.py takes the game's code and
its sizes.
*/

#include "harness.h"

enum { MENU_TABLE_OPENS_NONE, MENU_TABLE_OPENS_LIST, MENU_TABLE_OPENS_PAGE, MENU_TABLE_OPENS_REVERT };
enum { MENU_TABLE_CONTROL_NONE, MENU_TABLE_CONTROL_SEGMENTS, MENU_TABLE_CONTROL_BAR, MENU_TABLE_CONTROL_PIP };

#include "sizes.inc"

struct widget_instance { int unused; };

struct screen_row_widgets
{
	struct widget_instance *text[TALL_MAXIMUM_COLUMNS];
	short control_x[TALL_MAXIMUM_COLUMNS], control_width[TALL_MAXIMUM_COLUMNS];
	short control_room[TALL_MAXIMUM_COLUMNS], control_grow[TALL_MAXIMUM_COLUMNS], control_move[TALL_MAXIMUM_COLUMNS];
	short control[TALL_MAXIMUM_COLUMNS], control_spin[TALL_MAXIMUM_COLUMNS], control_opens[TALL_MAXIMUM_COLUMNS];
};

/* (no wide layout: 4:3's place) */
static short tall_wide(short dx, boolean grows, boolean centred) { (void)grows; (void)centred; return dx; }

#include "under_test.inc"

static struct widget_instance words;
static struct screen_row_widgets row;

/* a row of a label and a value at 200 to 300, its pill's room 4: its place
204 to 300 */
static void make(short control, boolean spin, short opens)
{
	memset(&row, 0, sizeof(row));
	row.text[1] = &words;
	row.control_x[1] = 200;
	row.control_width[1] = 100;
	row.control_room[1] = 4;
	row.control[1] = control;
	row.control_spin[1] = (short)spin;
	row.control_opens[1] = opens;
}

int main(int argc, char **argv)
{
	char const *name = argc > 1 ? argv[1] : "";

	if (!strcmp(name, "plate"))
	{
		/* (a plate's choice: AUDIO MODE's) */
		make(MENU_TABLE_CONTROL_NONE, TRUE, MENU_TABLE_OPENS_NONE);
		CHECK(tall_control_arrow(&row, 204) == -1, "its left arrow's start");
		CHECK(tall_control_arrow(&row, 204 + TALL_PLATE_ARROW_ROOM - 1) == -1, "its left arrow's end");
		CHECK(tall_control_arrow(&row, 204 + TALL_PLATE_ARROW_ROOM) == 0, "its value, past its left arrow");
		CHECK(tall_control_arrow(&row, 252) == 0, "its value's middle");
		CHECK(tall_control_arrow(&row, 300 - TALL_PLATE_ARROW_ROOM) == 1, "its right arrow's start");
		CHECK(tall_control_arrow(&row, 299) == 1, "its right arrow's end");
		CHECK(tall_control_arrow(&row, 300) == 0 && tall_control_arrow(&row, 203) == 0, "past its place");
		CHECK(tall_control_arrow(&row, 100) == 0, "its label");
		/* (a plate's slider: its bar between the plate's arrows) */
		make(MENU_TABLE_CONTROL_BAR, TRUE, MENU_TABLE_OPENS_NONE);
		CHECK(tall_control_arrow(&row, 204 + TALL_PLATE_ARROW_ROOM - 1) == -1, "a plate's slider's left arrow");
		CHECK(tall_control_arrow(&row, 300 - TALL_PLATE_ARROW_ROOM) == 1, "a plate's slider's right arrow");
		return 0;
	}
	if (!strcmp(name, "bar"))
	{
		/* (a slider not on a plate: its arrows TALL_CONTROL_ARROW wide) */
		make(MENU_TABLE_CONTROL_BAR, FALSE, MENU_TABLE_OPENS_NONE);
		CHECK(tall_control_arrow(&row, 204 + TALL_CONTROL_ARROW - 1) == -1, "its left arrow's end");
		CHECK(tall_control_arrow(&row, 204 + TALL_CONTROL_ARROW) == 0, "its bar");
		CHECK(tall_control_arrow(&row, 300 - TALL_CONTROL_ARROW) == 1, "its right arrow's start");
		return 0;
	}
	if (!strcmp(name, "none"))
	{
		make(MENU_TABLE_CONTROL_NONE, TRUE, MENU_TABLE_OPENS_LIST);
		CHECK(tall_control_arrow(&row, 299) == 0 && tall_control_arrow(&row, 204) == 0, "a list's burger: its A");
		make(MENU_TABLE_CONTROL_NONE, TRUE, MENU_TABLE_OPENS_PAGE);
		CHECK(tall_control_arrow(&row, 204) == 0, "a page's arrow: its A");
		make(MENU_TABLE_CONTROL_NONE, TRUE, MENU_TABLE_OPENS_REVERT);
		CHECK(tall_control_arrow(&row, 299) == 0, "the changes' revert mark: its A");
		make(MENU_TABLE_CONTROL_SEGMENTS, FALSE, MENU_TABLE_OPENS_NONE);
		CHECK(tall_control_arrow(&row, 204) == 0 && tall_control_arrow(&row, 299) == 0, "segments: none");
		make(MENU_TABLE_CONTROL_NONE, FALSE, MENU_TABLE_OPENS_NONE);
		CHECK(tall_control_arrow(&row, 204) == 0, "words alone: none");
		return 0;
	}
	fprintf(stderr, "unknown case %s\n", name);
	return 2;
}
