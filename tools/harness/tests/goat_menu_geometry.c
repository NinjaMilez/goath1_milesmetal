/* GOAT Settings M7 slider and tab geometry. */
#include "harness.h"
#include "under_test.inc"

static int close_enough(float left, float right)
{
	float difference;

	difference = left - right;
	if (difference < 0.0f)
		difference = -difference;
	return difference < 0.0001f;
}

static void check_slider_range(float least, float most)
{
	float span;
	float at_95;
	float at_middle;
	float at_end;
	float at_past;

	span = most - least;
	at_95 = least + span * 0.95f;
	at_middle = least + span * 0.975f;
	at_end = most;
	at_past = least + span * 1.1f;
	CHECK(goat_slider_corner(least, least, most, 8.0f) == 0.0f, "start is square");
	/* (95% worked out in floats lands a hair either side of the threshold:
	square within the tolerance) */
	CHECK(close_enough(goat_slider_corner(at_95, least, most, 8.0f), 0.0f), "95 percent is square");
	CHECK(goat_slider_corner(at_middle, least, most, 8.0f) > 0.0f, "middle starts rounding");
	CHECK(goat_slider_corner(at_middle, least, most, 8.0f) < 8.0f, "middle is not full radius");
	CHECK(close_enough(goat_slider_corner(at_middle, least, most, 8.0f), 4.0f), "middle is half radius");
	CHECK(close_enough(goat_slider_corner(at_end, least, most, 8.0f), 8.0f), "end is full radius");
	CHECK(close_enough(goat_slider_corner(at_past, least, most, 8.0f), 8.0f), "past end is full radius");
}

int main(int argc, char **argv)
{
	char const *case_name;

	CHECK(argc == 2, "case");
	case_name = argv[1];
	CASE("range_0_1") {
		CHECK(goat_slider_corner(0.0f, 0.0f, 1.0f, 8.0f) == 0.0f, "zero is square");
		CHECK(goat_slider_corner(0.5f, 0.0f, 1.0f, 8.0f) == 0.0f, "half is square");
		CHECK(goat_slider_corner(0.949f, 0.0f, 1.0f, 8.0f) == 0.0f, "94.9 percent is square");
		CHECK(goat_slider_corner(0.95f, 0.0f, 1.0f, 8.0f) == 0.0f, "95 percent is square");
		check_slider_range(0.0f, 1.0f);
	}
	else CASE("range_0_1000") {
		check_slider_range(0.0f, 1000.0f);
	}
	else CASE("range_fov") {
		check_slider_range(70.0f, 120.0f);
	}
	else CASE("range_reversed") {
		check_slider_range(120.0f, 70.0f);
	}
	else CASE("monotonic") {
		float a;
		float b;
		float c;
		float d;
		float e;
		float f;

		a = goat_slider_corner(0.95f, 0.0f, 1.0f, 8.0f);
		b = goat_slider_corner(0.96f, 0.0f, 1.0f, 8.0f);
		c = goat_slider_corner(0.97f, 0.0f, 1.0f, 8.0f);
		d = goat_slider_corner(0.98f, 0.0f, 1.0f, 8.0f);
		e = goat_slider_corner(0.99f, 0.0f, 1.0f, 8.0f);
		f = goat_slider_corner(1.0f, 0.0f, 1.0f, 8.0f);
		CHECK(a <= b && b <= c && c <= d && d <= e && e <= f, "rounding rises from 95 to 100 percent");
		CHECK(a == 0.0f && close_enough(f, 8.0f), "monotonic endpoints");
		CHECK(close_enough(b, 0.832f), "easing is smoothstep rather than linear");
	}
	else CASE("empty_and_zero_radius") {
		CHECK(goat_slider_corner(10.0f, 10.0f, 10.0f, 8.0f) == 0.0f, "empty range");
		CHECK(goat_slider_corner(1.0f, 0.0f, 1.0f, 0.0f) == 0.0f, "zero radius");
		CHECK(goat_slider_corner(1.0f, 0.0f, 1.0f, -2.0f) == 0.0f, "negative radius");
	}
	else CASE("tabs") {
		short plain;
		short marked;

		plain = goat_tab_width(40, 0, 5, 7);
		marked = goat_tab_width(40, 1, 5, 7);
		CHECK(plain == 50, "plain words and pads");
		CHECK(marked == 57, "marked adds dot exactly");
		CHECK(marked - plain == 7, "marked growth is dot");
		CHECK(goat_tab_width(0, 0, 5, 7) == 10, "zero words");
		CHECK(goat_tab_width(-3, 0, 5, 7) == 10, "negative words are zero");
		CHECK(goat_tab_width(0, 1, 5, 7) > goat_tab_width(0, 0, 5, 7), "marked tab is wider");
	}
	else
		return 2;
	return 0;
}
