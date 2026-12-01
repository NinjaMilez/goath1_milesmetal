/*
GOAT_CHOICE_ENDS.C (test)

GOAT Settings' choice rows at their ends (goat_settings.inc): A wraps a
toggle (two values) alone, and a choice's or a bar's arrow at the end its
value is at is dimmed. The generated under_test.inc supplies
goat_choice_wraps and goat_choice_limit.
*/

#include "harness.h"

#include <string.h>

#include "under_test.inc"

static void wraps(void)
{
	CHECK(goat_choice_wraps(2), "A does not flip a toggle (two values)");
	CHECK(!goat_choice_wraps(3), "A wraps a choice of three values (WINDOWED back to FULLSCREEN)");
	CHECK(!goat_choice_wraps(7), "A wraps a choice of seven values");
	CHECK(!goat_choice_wraps(1), "A wraps a choice of one value");
}

static void limits(void)
{
	CHECK(goat_choice_limit(0, 3) == -1, "the first value is not at the left end");
	CHECK(goat_choice_limit(2, 3) == 1, "the last value is not at the right end");
	CHECK(goat_choice_limit(1, 3) == 0, "a middle value is at an end");
	CHECK(goat_choice_limit(1, 2) == 1, "a toggle's second value is not at the right end");
}

static void unknown(void)
{
	CHECK(goat_choice_limit(-1, 3) == 0, "a value not among the choices is at an end");
	CHECK(goat_choice_limit(5, 3) == 0, "a value past the choices is at an end");
	CHECK(goat_choice_limit(-1, 0) == 0, "a choice of no values is at an end");
}

int main(int argc, char **argv)
{
	char const *name = argc > 1 ? argv[1] : "";

	if (!strcmp(name, "wraps"))
		wraps();
	else if (!strcmp(name, "limits"))
		limits();
	else if (!strcmp(name, "unknown"))
		unknown();
	else
		return 2;
	return 0;
}
