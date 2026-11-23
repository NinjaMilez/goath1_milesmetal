/* goat_submenu.inc: one-level Settings submenu page selection. */
#include "harness.h"
#include "under_test.inc"

static void goat_submenu_rows(struct goat_submenu_row *rows)
{
	short tabs[12] = { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1 };
	char const *names[12] = { "", "Video", "Audio", "Video", "Audio", "Hidden", "", "Video", "", "Video", "", "Hidden" };
	int shown[12] = { 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 0 };
	short i;

	for (i = 0; i < 12; i++)
	{
		rows[i].tab = tabs[i];
		rows[i].submenu = names[i];
		rows[i].shown = shown[i];
	}
}

int main(int argc, char **argv)
{
	char const *case_name = argc > 1 ? argv[1] : "";
	struct goat_submenu_row rows[12];
	struct goat_submenu_entry out[12];
	struct goat_submenu submenu;
	short count;

	goat_submenu_rows(rows);
	CASE("tab_page") { count = goat_submenu_list(rows, 12, 0, NULL, out, 12); CHECK(count == 4, "tab count"); CHECK(out[0].spec == 0 && !out[0].link, "plain first"); CHECK(out[1].spec == 1 && out[1].link, "video first link"); CHECK(out[2].spec == 4 && out[2].link, "audio moved link"); CHECK(out[3].spec == 6 && !out[3].link, "plain last"); return 0; }
	CASE("first_shown") { rows[1].shown = 0; count = goat_submenu_list(rows, 12, 0, "", out, 12); CHECK(count == 4 && out[1].spec == 3 && out[1].link, "video follows hidden first row"); return 0; }
	CASE("submenu_page") { count = goat_submenu_list(rows, 12, 0, "Video", out, 12); CHECK(count == 2 && out[0].spec == 1 && out[1].spec == 3 && !out[0].link && !out[1].link, "tab-local video rows"); return 0; }
	CASE("cross_tab") { count = goat_submenu_list(rows, 12, 0, "Video", out, 12); CHECK(count == 2, "other tab excluded"); return 0; }
	CASE("most") { count = goat_submenu_list(rows, 12, 0, NULL, out, 2); CHECK(count == 2 && out[0].spec == 0 && out[1].spec == 1, "list truncates"); return 0; }
	CASE("enter") { out[0].spec = 4; out[0].link = 1; out[1].spec = 0; out[1].link = 0; CHECK(goat_submenu_enter(&out[0]) == 5 && goat_submenu_enter(&out[1]) == 0 && goat_submenu_enter(NULL) == 0, "link only"); return 0; }
	CASE("refocus") { submenu.name = "Video"; submenu.back = 0; goat_submenu_refocus(&submenu, rows, 12, 4); CHECK(strcmp(submenu.name, "Video") == 0, "submenu jump"); goat_submenu_refocus(&submenu, rows, 12, 1); CHECK(submenu.name == NULL, "plain jump"); goat_submenu_refocus(&submenu, rows, 12, 0); CHECK(submenu.name == NULL, "no jump"); submenu.name = "Audio"; submenu.back = 1; goat_submenu_refocus(&submenu, rows, 12, 5); CHECK(submenu.name == NULL && !submenu.back, "back clears"); return 0; }
	CASE("leave") { submenu.name = NULL; submenu.back = 0; CHECK(goat_submenu_leave(&submenu, rows, 12, 0) == 0 && !submenu.back, "tab leave"); submenu.name = "Audio"; CHECK(goat_submenu_leave(&submenu, rows, 12, 0) == 5 && submenu.back, "shown audio link"); submenu.back = 0; rows[2].shown = 1; rows[4].shown = 0; CHECK(goat_submenu_leave(&submenu, rows, 12, 0) == 3 && submenu.back, "hidden first moves back link"); return 0; }
	CASE("member") { CHECK(goat_submenu_member(rows, 1, "Video") && !goat_submenu_member(rows, 0, "Video") && !goat_submenu_member(rows, 1, "") && !goat_submenu_member(rows, -1, "Video"), "membership"); return 0; }
	return 2;
}
