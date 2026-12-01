/*
MENU_TABLE_WHEEL.C (test)

A table's wheel="": the presses of up or down a desktop wheel's notches make
over its rows. The generated under_test.inc supplies tall_wheel_presses from
menu_screen_tall.inc.
*/

#include "harness.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#include "under_test.inc"

static void unset(void)
{
	long notches;

	for (notches = 1; notches <= 8; notches++)
		CHECK(tall_wheel_presses(notches, 1, 16) == MIN(notches, 4),
			"a table with no wheel steps other than a row a notch, up to 4");
	CHECK(tall_wheel_presses(2, 0, 16) == 2, "a wheel under 1 is not a row a notch");
	CHECK(tall_wheel_presses(2, -3, 16) == 2, "a negative wheel is not a row a notch");
}

static void rows(void)
{
	CHECK(tall_wheel_presses(1, 3, 16) == 3, "a notch does not step the wheel's rows");
	CHECK(tall_wheel_presses(2, 5, 16) == 10, "two notches do not step twice the wheel's rows");
	CHECK(tall_wheel_presses(1, 9, 16) == 5, "a wheel past 5 is not 5 rows");
	CHECK(tall_wheel_presses(6, 2, 16) == 8, "more than 4 notches are not 4 notches");
}

static void most(void)
{
	CHECK(tall_wheel_presses(4, 5, 16) == 16, "the presses go past the most");
	CHECK(tall_wheel_presses(3, 5, 16) == 15, "presses under the most are cut");
	CHECK(tall_wheel_presses(1, 1, 16) == 1, "a single press is cut");
}

int main(int argc, char **argv)
{
	char const *name = argc > 1 ? argv[1] : "";

	if (!strcmp(name, "unset"))
		unset();
	else if (!strcmp(name, "rows"))
		rows();
	else if (!strcmp(name, "most"))
		most();
	else
		return 2;
	return 0;
}
