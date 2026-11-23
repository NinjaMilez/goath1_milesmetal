/* goat_keep_revert.inc: display-change keep/revert countdown. */
#include "harness.h"
#include "under_test.inc"

int main(int argc, char **argv)
{
	char const *case_name = argc > 1 ? argv[1] : "";
	struct goat_keep_revert keep_revert;
	long i;

	CASE("waiting") { goat_keep_revert_begin(&keep_revert, 20000L); CHECK(goat_keep_revert_input(&keep_revert, 1L, GOAT_KEEP_REVERT_KEEP) == GOAT_KEEP_REVERT_WAITING, "waiting input"); return 0; }
	CASE("guard") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 100L); CHECK(goat_keep_revert_input(&keep_revert, 599L, GOAT_KEEP_REVERT_REVERT) == GOAT_KEEP_REVERT_COUNTING, "guard"); return 0; }
	CASE("choices") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_input(&keep_revert, 500L, GOAT_KEEP_REVERT_KEEP) == GOAT_KEEP_REVERT_KEPT, "keep"); goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_input(&keep_revert, 500L, GOAT_KEEP_REVERT_REVERT) == GOAT_KEEP_REVERT_REVERTED, "revert"); goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_input(&keep_revert, 500L, GOAT_KEEP_REVERT_BACK) == GOAT_KEEP_REVERT_REVERTED, "back"); return 0; }
	CASE("other") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_input(&keep_revert, 500L, GOAT_KEEP_REVERT_OTHER) == GOAT_KEEP_REVERT_COUNTING, "other kept"); return 0; }
	CASE("timeout") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_update(&keep_revert, 20000L) == GOAT_KEEP_REVERT_REVERTED, "exact deadline"); return 0; }
	CASE("extend") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); for (i = 0L; i < 10L; i++) CHECK(goat_keep_revert_input(&keep_revert, 500L + i, GOAT_KEEP_REVERT_EXTEND) == GOAT_KEEP_REVERT_COUNTING, "extend %ld", i); CHECK(keep_revert.extensions == 10L, "count"); CHECK(goat_keep_revert_update(&keep_revert, 219999L) == GOAT_KEEP_REVERT_COUNTING, "early"); CHECK(goat_keep_revert_update(&keep_revert, 220000L) == GOAT_KEEP_REVERT_REVERTED, "extended deadline"); return 0; }
	CASE("label") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_seconds(&keep_revert, 0L) == 20L && goat_keep_revert_seconds(&keep_revert, 999L) == 20L && goat_keep_revert_seconds(&keep_revert, 19999L) == 1L, "rounding"); CHECK(goat_keep_revert_bar(&keep_revert, 0L) == 1000L && goat_keep_revert_bar(&keep_revert, 10000L) == 500L, "bar"); goat_keep_revert_input(&keep_revert, 10000L, GOAT_KEEP_REVERT_EXTEND); CHECK(goat_keep_revert_bar(&keep_revert, 10000L) == 1000L, "extended bar"); return 0; }
	CASE("off_lost") { goat_keep_revert_begin(&keep_revert, 0L); goat_keep_revert_landed(&keep_revert, 0L); CHECK(goat_keep_revert_update(&keep_revert, 999999L) == GOAT_KEEP_REVERT_COUNTING, "off timeout"); CHECK(goat_keep_revert_seconds(&keep_revert, 1L) == 0L, "off label"); CHECK(goat_keep_revert_input(&keep_revert, 1L, GOAT_KEEP_REVERT_DISPLAY_LOST) == GOAT_KEEP_REVERT_REVERTED, "lost off"); goat_keep_revert_begin(&keep_revert, 0L); CHECK(goat_keep_revert_input(&keep_revert, 0L, GOAT_KEEP_REVERT_DISPLAY_LOST) == GOAT_KEEP_REVERT_REVERTED, "lost waiting"); return 0; }
	CASE("sticky_valid") { goat_keep_revert_begin(&keep_revert, 20000L); goat_keep_revert_landed(&keep_revert, 0L); goat_keep_revert_input(&keep_revert, 500L, GOAT_KEEP_REVERT_KEEP); CHECK(goat_keep_revert_input(&keep_revert, 501L, GOAT_KEEP_REVERT_DISPLAY_LOST) == GOAT_KEEP_REVERT_KEPT, "final sticky"); CHECK(goat_keep_revert_timer_valid(0L) && goat_keep_revert_timer_valid(15000L) && goat_keep_revert_timer_valid(200000L) && !goat_keep_revert_timer_valid(1L), "valid"); return 0; }
	return 2;
}
