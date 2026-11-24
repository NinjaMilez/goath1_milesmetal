"""The menu navigation model keeps every visible settings choice reachable by keyboard."""

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, mutated, read, run  # noqa: E402

SOURCE = "port/linux/game/menu_nav.c"
HEADER = "port/linux/game/menu_nav.h"
CASES = ["tabs", "step", "page", "group", "memory", "reach"]
FUNCTIONS = ("menu_nav_focusable", "menu_nav_tab_key", "menu_nav_first", "menu_nav_last", "menu_nav_step",
             "menu_nav_page", "menu_nav_group_first", "menu_nav_next_group", "menu_nav_group",
             "menu_nav_remember", "menu_nav_forget", "menu_nav_restore", "menu_nav_reached", "menu_nav_unreachable")

NEGATIVE_CONTROLS = {
    "tab-does-not-wrap": ((": (tab + 1) % count;", ": tab + 1;"), "tabs"),
    "group-needs-focusable-start": (("if (!rows || at < 0 || at >= count)", "if (!menu_nav_focusable(rows, count, at))"), "group"),
    "step-takes-hidden": (("rows[at].kind == MENU_NAV_ROW", "rows[at].kind != MENU_NAV_HEADING"), "step"),
    "step-wraps-off": (("return wrap ? menu_nav_first(rows, count) : from;", "return menu_nav_first(rows, count);"), "step"),
    "page-wraps": (("if (next == at)\n\t\t\tbreak;", "if (next == at)\n\t\t\treturn menu_nav_first(rows, count);"), "page"),
    "group-skips-own-first": (("if (answer != from)\n\t\t\treturn answer;", "if (answer != from)\n\t\t\tanswer = from;"), "group"),
    "memory-id-ignored": (("&& !strcmp(memory->id, rows[at].id)", "&& 0"), "memory"),
    "memory-no-truncate": (("at + 1 < (int)sizeof(memory->id)", "at + 1 < 2"), "memory"),
    "reach-ignores-step": (("at = menu_nav_step(rows, count, at, 1, 0);", "at = menu_nav_last(rows, count);"), "reach"),
}


def generated(fault=None):
    source = read(SOURCE)
    header = read(HEADER)
    code = header + "\n\n#include <string.h>\n\n" + "\n\n".join(function(source, name) for name in FUNCTIONS)
    if fault:
        code = mutated(code, *fault)
    return (("under_test.inc", code + "\n"),)


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("menu_nav", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    fault, case = NEGATIVE_CONTROLS[control]
    status, output = run(build("menu_nav", generated(fault)), case)
    assert status == CHECK_FAILED, "the code with a fault (%s) passed '%s': %s" % (control, case, output)
