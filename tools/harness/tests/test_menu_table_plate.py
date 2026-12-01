"""A <table>'s plate and list styles in the tall layout (port/linux/game/menu_screen_tall.inc): a disabled row's
words dimmed, a row's pin mark, a plate's look (rest="none": the focused row's plate the only one; its rows under folders by their gap, its strong
words and headings Custom Edition's blue at rest), a list's place in
the middle of the screen."""

import sys
from pathlib import Path
from xml.etree import ElementTree

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, enum_with, function, mutated, read, run  # noqa: E402

TALL = "port/linux/game/menu_screen_tall.inc"
SCREENS_C = "port/linux/src/menu_screens.c"
SCREENS = "port/linux/include/menu_screens.h"
CASES = ["dimmed", "pin-mark", "plate-look", "rows-top", "words", "heading", "list-place"]

# a fault in the code and the case that must catch it
NEGATIVE_CONTROLS = {
    # a dimmed color's alpha lost: a faded row drawn solid
    "alpha-lost": ("unsigned long dimmed = rgba & 0xFFUL;", "unsigned long dimmed = 0xFFUL;", "dimmed"),
    # dimmed a third of the way, not two thirds
    "dim-third": ("+ 2 * ((TALL_PLATE_SEEN", "* 2 + ((TALL_PLATE_SEEN", "dimmed"),
    # an unpinned row's hollow mark shown with the row not focused
    "hollow-unfocused": ("pin == 1 && focused ? 1 : 0", "pin == 1 ? 1 : 0", "pin-mark"),
    # rest="none" not kept: every row on a plate
    "rest-ignored": ("if (!focused && rest == MENU_SCREEN_REST_NONE)", "if (0)", "plate-look"),
    # the focused row's plate left out with its rest
    "focused-hidden": ("if (!focused && rest == MENU_SCREEN_REST_NONE)", "if (rest == MENU_SCREEN_REST_NONE)",
                       "plate-look"),
    # the focused plate's ring lost
    "ring-lost": ("*edge = focused ? TALL_PLATE_EDGE : 0.0f;", "*edge = 0.0f;", "plate-look"),
    # rows under folders moved for rest=fill too
    "rows-any-rest": ("if (rest == MENU_SCREEN_REST_NONE && folders)", "if (folders)", "rows-top"),
    # rows under folders without the gap
    "rows-gap-lost": ("+ TALL_FOLDER_ROWS_GAP);", ");", "rows-top"),
    # the focused label blue as well
    "words-focus-blue": ("frame == 0 ? TALL_CONTROL_WORDS_BLUE", "1 ? TALL_CONTROL_WORDS_BLUE", "words"),
    # the focused label white, as the split had it (P2)
    "words-focus-white": (": TALL_CONTROL_WORDS;", ": 0xFFFFFFFFUL;", "words"),
    # rest=fill's labels blue and grey too
    "words-any-rest": ("if (rest == MENU_SCREEN_REST_NONE)", "if (rest == MENU_SCREEN_REST_NONE || 1)", "words"),
    # a cell's own color overridden
    "words-own-lost": ("unsigned long color)\n{\n\tif (color)\n\t\treturn color;", "unsigned long color)\n{", "words"),
    # headings left their dim blue
    "heading-kept": ("rest == MENU_SCREEN_REST_NONE ? TALL_CONTROL_WORDS_BLUE", "0 ? TALL_CONTROL_WORDS_BLUE", "heading"),
    # a list of more rows than fit not clamped: taller than the screen
    "list-unclamped": ("listed > TALL_LIST_MOST ? TALL_LIST_MOST : listed", "listed", "list-place"),
    # a list narrower than the least
    "list-least-lost": ("columns > TALL_LIST_LEAST ? columns : TALL_LIST_LEAST", "columns", "list-place"),
    # the bar's room left out of the list's height: the list not centered with its buttons
    "bar-room-lost": ("(bar ? TALL_LIST_BAR_GAP + PROMPT_TOP + TALL_PROMPT_HEIGHT : 0)", "0", "list-place"),
    # a list's rest="none" refused, as before (P29)
    "list-rest-refused": (" || style == MENU_SCREEN_STYLE_LIST;", ";", "rest-fits"),
    # rest="none" taken on any table
    "rest-any-style": ("return rest == MENU_SCREEN_REST_FILL ||", "return 1 ||", "rest-fits"),
}

def generated(control=None):
    source = read(TALL)
    code = (enum_with(read(SCREENS), "MENU_SCREEN_REST_NONE") + "\n\n" +
            "\n\n".join(function(source, name) for name in
                        ("tall_plate_dimmed", "tall_plate_pin_mark", "tall_plate_look", "tall_plate_rows_top",
                         "tall_plate_words", "tall_plate_heading", "tall_list_place")) + "\n\n" +
            enum_with(read(SCREENS), "MENU_SCREEN_STYLE_LIST") + "\n\n" + function(read(SCREENS_C), "table_rest_fits"))
    if control:
        code = mutated(code, *NEGATIVE_CONTROLS[control][:2])
    return (("under_test.inc", code + "\n"),)


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("menu_table_plate", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    case = NEGATIVE_CONTROLS[control][2]
    status, output = run(build("menu_table_plate", generated(control)), case)
    assert status == CHECK_FAILED, f"the code with a fault ({control}) passed '{case}': the test cannot see it"
