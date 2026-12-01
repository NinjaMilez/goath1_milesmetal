"""GOAT Settings' choices' pop-up (port/linux/game/goat_settings.inc's goat_choices_lists and goat_choices_first):
a choice of 5 values or more not drawn as a bar opens its values in a pop-up, the value chosen in the middle of its
rows as it opens, no row past either end."""

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, mutated, read, run  # noqa: E402

SOURCE = "port/linux/game/goat_settings.inc"
FUNCTIONS = ("goat_choices_lists", "goat_choices_first")
DEFINES = "#define GOAT_LIST_LEAST 5\n\n"
CASES = ["lists", "first"]

# a fault in the code, and the case that must catch it
NEGATIVE_CONTROLS = {
    # a bar opens the pop-up too
    "bar-listed": ("count >= GOAT_LIST_LEAST && !bar", "count >= GOAT_LIST_LEAST", "lists"),
    # one value fewer opens it
    "least-short": ("count >= GOAT_LIST_LEAST", "count >= GOAT_LIST_LEAST - 1", "lists"),
    # the value chosen at the top, not the middle
    "not-middle": ("(short)(chosen - shown / 2)", "chosen", "first"),
    # rows past the last value
    "past-end": ("if (first > count - shown)", "if (0)", "first"),
    # a row before the first value
    "before-start": ("return (short)(first < 0 ? 0 : first);", "return first;", "first"),
}


def generated(fault=None):
    code = "\n\n".join(function(read(SOURCE), name) for name in FUNCTIONS)
    if fault:
        code = mutated(code, *NEGATIVE_CONTROLS[fault][:2])
    return (("under_test.inc", DEFINES + code + "\n"),)


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("goat_choices_list", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    case = NEGATIVE_CONTROLS[control][2]
    status, output = run(build("goat_choices_list", generated(control)), case)
    assert status == CHECK_FAILED, f"the code with a fault ({control}) passed '{case}': the test cannot see it"


def test_defines_match_the_source():
    source = read(SOURCE)
    for line in DEFINES.strip().splitlines():
        assert line in source, f"{line!r} is not the source's"
