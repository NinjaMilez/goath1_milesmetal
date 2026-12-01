"""A table's wheel="" (port/linux/game/menu_screen_tall.inc's tall_wheel_presses): the presses of up or down a
desktop wheel's notches make over its rows, a notch each its wheel's rows (1 to 5; 1 when it has none), no more
than 4 notches' and the presses' most."""

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, mutated, read, run  # noqa: E402

SOURCE = "port/linux/game/menu_screen_tall.inc"
FUNCTIONS = ("tall_wheel_presses",)
DEFINES = "#define TALL_WHEEL_MOST_ROWS 5\n#define TALL_WHEEL_MOST_NOTCHES 4\n\n"
CASES = ["unset", "rows", "most"]

# a fault in the code, and the case that must catch it
NEGATIVE_CONTROLS = {
    # the rows not multiplied: a notch a row whatever the wheel says
    "rows-ignored": ("MIN(MAX(rows, 1), TALL_WHEEL_MOST_ROWS)", "1", "rows"),
    # the rows not kept to 5
    "no-rows-cap": ("MIN(MAX(rows, 1), TALL_WHEEL_MOST_ROWS)", "MAX(rows, 1)", "rows"),
    # a wheel under 1 not taken as 1
    "no-floor": ("MIN(MAX(rows, 1), TALL_WHEEL_MOST_ROWS)", "MIN(rows, TALL_WHEEL_MOST_ROWS)", "unset"),
    # the stock 4 notches a frame dropped
    "no-notch-cap": ("MIN(notches, TALL_WHEEL_MOST_NOTCHES)", "notches", "unset"),
    # the presses' most ignored
    "most-ignored": ("return MIN(presses, most);", "return presses;", "most"),
    # one press short of the most
    "most-short": ("return MIN(presses, most);", "return MIN(presses, most - 1);", "most"),
}


def generated(fault=None):
    code = "\n\n".join(function(read(SOURCE), name) for name in FUNCTIONS)
    if fault:
        code = mutated(code, *NEGATIVE_CONTROLS[fault][:2])
    return (("under_test.inc", DEFINES + code + "\n"),)


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("menu_table_wheel", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    case = NEGATIVE_CONTROLS[control][2]
    status, output = run(build("menu_table_wheel", generated(control)), case)
    assert status == CHECK_FAILED, f"the code with a fault ({control}) passed '{case}': the test cannot see it"


def test_defines_match_the_source():
    source = read(SOURCE)
    for line in DEFINES.strip().splitlines():
        assert line in source, f"{line!r} is not the source's"
