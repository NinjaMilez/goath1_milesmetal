"""A click on a tall screen's row's value's arrow steps it as the keys do (menu_screen_tall.inc's tall_control_arrow,
feedback 2026-11-24-b: a click anywhere on a row ran its A, so its left arrow stepped right, and at a list's end did
nothing); tall_do reads the row's click once and runs the table's left or right on an arrow, before its A."""

import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, mutated, read, run  # noqa: E402

TALL = "port/linux/game/menu_screen_tall.inc"
CASES = ["plate", "bar", "none"]

# a fault in the code, and the case that must catch it
NEGATIVE_CONTROLS = {
    # the code before the change: no arrow taken, a click ran A
    "no-left": (("\t\t\treturn -1;\n", "\t\t\treturn 0;\n"), "plate"),
    # every arrow a plate's width
    "bar-plate-wide": (("(short)(row->control_spin[column_index] ? TALL_PLATE_ARROW_ROOM : TALL_CONTROL_ARROW)",
                        "(short)TALL_PLATE_ARROW_ROOM"), "bar"),
    # a list's, a page's and the changes' places given arrows
    "opens-arrows": (("\t\tif (row->control_opens[column_index] != MENU_TABLE_OPENS_NONE)\n\t\t\treturn 0;\n", ""),
                     "none"),
}


def sizes():
    source = read(TALL)
    lines = []
    for name in ("TALL_MAXIMUM_COLUMNS", "TALL_PLATE_ARROW_ROOM", "TALL_CONTROL_ARROW"):
        match = re.search(r"^#define " + name + r" (\d+)\s*$", source, re.M)
        assert match, name
        lines.append(f"#define {name} {match.group(1)}")
    return "\n".join(lines) + "\n"


def generated(fault=None):
    source = read(TALL)
    code = function(source, "tall_control_span") + "\n" + function(source, "tall_control_arrow")
    if fault:
        code = mutated(code, *NEGATIVE_CONTROLS[fault][0])
    return (("sizes.inc", sizes()), ("under_test.inc", code + "\n"))


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("tall_control_arrow", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    status, output = run(build("tall_control_arrow", generated(control)), NEGATIVE_CONTROLS[control][1])
    assert status == CHECK_FAILED, f"{control} was not caught: {output}"


def test_row_click_steps_by_its_arrow():
    """tall_do's row: its click read once (the pin's check took it before), an arrow's click the table's left or
    right ahead of its A."""
    body = function(read(TALL), "tall_do")
    row = body[body.index("case _target_row:"):body.index("case _target_chat:")]
    assert row.count("screen_take_click(") == 1, "the row's click read more than once"
    arrow, action = row.find("tall_control_arrow("), row.find("screen_action_run(widget, event, target->action")
    assert 0 <= arrow < action, "an arrow's click not taken before the row's A"
    assert "tall->table->left_action" in row and "tall->table->right_action" in row
