"""A choice of rising numbers drawn as a slider's bar (goat_settings.inc's goat_choice_bar, feedback 2026-11-24-b:
"Some items don't have sliders that should"): which of the model's choices qualify, and how the bar is wired."""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import read  # noqa: E402

GOAT = "port/linux/game/goat_settings.inc"
END = "\n}\n"


def body(source, name):
    start = source.index(name + "(")
    start = source.rindex("\n", 0, start)
    return source[start:source.index(END, start)]


def test_bar_before_list():
    """goat_control draws a bar before it falls back to a list, and the bar's place is its value's index."""
    source = read(GOAT).replace("\r", "")
    control = body(source, "static void goat_control")
    assert 0 <= control.index("goat_choice_bar(") < control.index("goat_choice_listed("), "the list wins"
    assert "goat_choice_thousandths(setting, index)" in control


def test_nearest_stop():
    """A click on a bar picks the nearest value, not the segment under it."""
    source = read(GOAT).replace("\r", "")
    pick = body(source, "static boolean goat_pick")
    assert re.search(r"pick \* \(setting->value_count - 1\) \+ 500\) / 1000", pick), "not the nearest"
    for count in (5, 9, 17):
        for index in range(count):
            place = index * 1000 // (count - 1)
            assert (place * (count - 1) + 500) // 1000 == index, (count, index)


def test_bar_clicks_wired():
    """A bar's click waits as a slider's (its double click lists its values), and its drag moves it."""
    source = read(GOAT).replace("\r", "")
    assert source.count("goat_row_bar(listed)") >= 4
    assert "menu_table_control_pick = NONE;" in source


def test_excluded_rows():
    """Quality's CUSTOM and a stick's dead zone (its TEST) are never bars."""
    source = read(GOAT).replace("\r", "")
    bar = body(source, "static boolean goat_choice_bar")
    assert "goat_stick_dead_zone(" in bar and '"display.graphics"' in bar
    assert "number <= last" in bar, "falling values allowed"

