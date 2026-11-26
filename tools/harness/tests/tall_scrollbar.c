/*
TALL_SCROLLBAR.C (test)

A table scrolling by the pixel's scrollbar (menu_screen_tall.inc,
feedback 2026-11-24-b): the thumb dragged puts the view where its top is
along the track, its rows' most at the track's foot (tall_thumb_offset);
the middle button's autoscroll runs none within TALL_AUTO_DEAD of its
anchor, then faster further from it, up to TALL_AUTO_MOST
(tall_auto_speed). test_tall_scrollbar.py takes the game's code and its
sizes.
*/

#include "harness.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define PIN(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

#include "sizes.inc"
#include "under_test.inc"

static int near(real a, real b) { return a - b < 0.01f && b - a < 0.01f; }

int main(int argc, char **argv)
{
	char const *name = argc > 1 ? argv[1] : "";

	if (!strcmp(name, "thumb"))
	{
		/* (a track of 200, a thumb of 50: 150 to run; 600 rows past the window) */
		CHECK(near(tall_thumb_offset(0.0f, 0.0f, 200.0f, 50.0f, 600.0f), 0.0f), "its top: the view's");
		CHECK(near(tall_thumb_offset(0.0f, 75.0f, 200.0f, 50.0f, 600.0f), 300.0f), "half the run: half the rows");
		CHECK(near(tall_thumb_offset(0.0f, 150.0f, 200.0f, 50.0f, 600.0f), 600.0f), "its foot: the rows' most");
		CHECK(near(tall_thumb_offset(100.0f, 500.0f, 200.0f, 50.0f, 600.0f), 600.0f), "past its foot: held there");
		CHECK(near(tall_thumb_offset(100.0f, -500.0f, 200.0f, 50.0f, 600.0f), 0.0f), "past its top: held there");
		CHECK(near(tall_thumb_offset(30.0f, 0.0f, 200.0f, 50.0f, 600.0f), 120.0f), "grabbed below its top");
		CHECK(near(tall_thumb_offset(10.0f, 10.0f, 50.0f, 50.0f, 600.0f), 0.0f), "no run: the top");
		return 0;
	}
	if (!strcmp(name, "auto"))
	{
		CHECK(tall_auto_speed(0) == 0.0f, "at its anchor: still");
		CHECK(tall_auto_speed(TALL_AUTO_DEAD) == 0.0f && tall_auto_speed(-TALL_AUTO_DEAD) == 0.0f, "in its dead zone");
		CHECK(tall_auto_speed(TALL_AUTO_DEAD + 1) > 0.0f, "below it: down");
		CHECK(tall_auto_speed(-TALL_AUTO_DEAD - 1) < 0.0f, "above it: up");
		CHECK(tall_auto_speed(TALL_AUTO_DEAD + 20) > tall_auto_speed(TALL_AUTO_DEAD + 10), "further: faster");
		CHECK(tall_auto_speed(TALL_AUTO_DEAD + 10) == -tall_auto_speed(-TALL_AUTO_DEAD - 10), "as fast either way");
		CHECK(tall_auto_speed(30000) == TALL_AUTO_MOST && tall_auto_speed(-30000) == -TALL_AUTO_MOST, "its most");
		return 0;
	}
	fprintf(stderr, "unknown case %s\n", name);
	return 2;
}
