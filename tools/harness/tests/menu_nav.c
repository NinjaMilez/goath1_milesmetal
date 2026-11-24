#include "harness.h"

#include <string.h>

#include "under_test.inc"

int main(int argc, char **argv)
{
	char const *case_name;
	char long_id[80];
	int out[40], at;
	struct menu_nav_memory memory;
	struct menu_nav_row const rows[] = {
		{ MENU_NAV_HEADING, 0, "head" }, { MENU_NAV_ROW, 0, "video" }, { MENU_NAV_HIDDEN, 0, "old" },
		{ MENU_NAV_ROW, 0, "audio" }, { MENU_NAV_HEADING, 1, "head2" }, { MENU_NAV_HIDDEN, 1, "gone" },
		{ MENU_NAV_HEADING, 2, "head3" }, { MENU_NAV_ROW, 2, "keys" }, { MENU_NAV_ROW, 2, "mouse" },
		{ MENU_NAV_HEADING, 3, "head4" }, { MENU_NAV_HIDDEN, 3, "later" }, { MENU_NAV_ROW, 4, "misc" }
	};
	struct menu_nav_row hidden[] = { { MENU_NAV_HEADING, 0, "h" }, { MENU_NAV_HIDDEN, 0, "x" } };
	struct menu_nav_row many[40];
	case_name = argc > 1 ? argv[1] : "";

	CASE("tabs")
	{
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_CTRL, 0, 1) == 0 && menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_CTRL | MENU_NAV_SHIFT, 0, 1) == 0, "one tab takes next and previous");
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_PAGE_UP, MENU_NAV_CTRL | MENU_NAV_SHIFT, 0, 2) == 1 && menu_nav_tab_key(MENU_NAV_KEY_PAGE_DOWN, MENU_NAV_CTRL | MENU_NAV_SHIFT, 1, 2) == 0, "shift page keys ignore shift");
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_CTRL, 1, 2) == 0 && menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_CTRL | MENU_NAV_SHIFT, 0, 2) == 1, "two tab wrapping");
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_DIGIT_1, MENU_NAV_CTRL, 8, 9) == 0 && menu_nav_tab_key(MENU_NAV_KEY_DIGIT_8, MENU_NAV_CTRL, 0, 9) == 7 && menu_nav_tab_key(MENU_NAV_KEY_DIGIT_9, MENU_NAV_CTRL, 0, 9) == 8, "nine tab digits");
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_DIGIT_5, MENU_NAV_CTRL, 0, 4) == MENU_NAV_NONE && menu_nav_tab_key(MENU_NAV_KEY_DIGIT_9, MENU_NAV_CTRL, 0, 2) == 1, "missing digit and last digit");
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_ALT | MENU_NAV_CTRL, 0, 2) == MENU_NAV_NONE && menu_nav_tab_key(MENU_NAV_KEY_TAB, 0, 0, 2) == MENU_NAV_NONE && menu_nav_tab_key(MENU_NAV_KEY_OTHER, MENU_NAV_CTRL, 0, 2) == MENU_NAV_NONE, "modifiers and other");
		CHECK(menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_CTRL, 99, 2) == 1 && menu_nav_tab_key(MENU_NAV_KEY_PAGE_UP, MENU_NAV_CTRL, -1, 2) == 1 && menu_nav_tab_key(MENU_NAV_KEY_TAB, MENU_NAV_CTRL, 0, 0) == MENU_NAV_NONE, "bad tab and empty tabs");
	}
	CASE("step")
	{
		CHECK(menu_nav_first(rows, 12) == 1 && menu_nav_last(rows, 12) == 11, "first and last");
		CHECK(menu_nav_step(rows, 12, 1, 1, 0) == 3 && menu_nav_step(rows, 12, 3, 1, 0) == 7 && menu_nav_step(rows, 12, 7, -1, 0) == 3, "skips headings and hidden");
		CHECK(menu_nav_step(rows, 12, 11, 1, 0) == 11 && menu_nav_step(rows, 12, 11, 1, 1) == 1 && menu_nav_step(rows, 12, 1, -1, 1) == 11, "wrap choice");
		CHECK(menu_nav_step(rows, 12, MENU_NAV_NONE, 1, 0) == 1 && menu_nav_step(rows, 12, MENU_NAV_NONE, -1, 0) == 11, "no focus starts at edge");
		CHECK(menu_nav_first(hidden, 2) == MENU_NAV_NONE && menu_nav_last(hidden, 2) == MENU_NAV_NONE && menu_nav_step(hidden, 2, MENU_NAV_NONE, 1, 0) == MENU_NAV_NONE, "all hidden");
	}
	CASE("page")
	{
		CHECK(menu_nav_page(rows, 12, 1, 1, 2) == 7 && menu_nav_page(rows, 12, 7, 1, 20) == 11, "page forward and end");
		CHECK(menu_nav_page(rows, 12, 7, -1, 2) == 1 && menu_nav_page(rows, 12, 1, 1, 0) == 3, "page backward and zero");
	}
	CASE("group")
	{
		CHECK(menu_nav_group(rows, 12, 1, 1, 0) == 7 && menu_nav_group(rows, 12, 3, 1, 0) == 7, "forward skips empty group");
		CHECK(menu_nav_group(rows, 12, 8, -1, 0) == 7 && menu_nav_group(rows, 12, 7, -1, 0) == 1, "own first then prior group");
		CHECK(menu_nav_group(rows, 12, 1, -1, 0) == 1 && menu_nav_group(rows, 12, 1, -1, 1) == 11 && menu_nav_group(rows, 12, 11, 1, 1) == 1, "group wrap");
	}
	CASE("memory")
	{
		memset(&memory, 0, sizeof(memory));
		menu_nav_remember(&memory, 3, "mouse", 1);
		CHECK(memory.known && memory.tab == 3 && memory.index == 1 && menu_nav_restore(&memory, rows, 12) == 8, "id restore");
		menu_nav_remember(&memory, 2, "gone", 4);
		CHECK(menu_nav_restore(&memory, rows, 12) == 7, "gone id after index");
		menu_nav_remember(&memory, 2, "gone", 99);
		CHECK(menu_nav_restore(&memory, rows, 12) == 11, "gone id before index");
		memset(long_id, 'a', sizeof(long_id)); long_id[sizeof(long_id) - 1] = '\0';
		menu_nav_remember(&memory, 1, long_id, 0);
		CHECK(strlen(memory.id) == sizeof(memory.id) - 1 && !memory.id[sizeof(memory.id) - 1], "truncated id");
		menu_nav_forget(&memory);
		CHECK(!memory.known && menu_nav_restore(&memory, rows, 12) == 1, "forget");
	}
	CASE("reach")
	{
		for (at = 0; at < 40; at++) { many[at].kind = at % 7 == 0 ? MENU_NAV_HEADING : (at % 5 == 0 ? MENU_NAV_HIDDEN : MENU_NAV_ROW); many[at].group = at / 4; many[at].id = "row"; }
		CHECK(menu_nav_unreachable(many, 40, 4, out, 40) == 0, "mixed rows are reachable");
	}
	return 0;
}
