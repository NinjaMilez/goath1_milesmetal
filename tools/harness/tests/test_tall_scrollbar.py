"""A table scrolling by the pixel's scrollbar (menu_screen_tall.inc's tall_scrollbar, feedback 2026-11-24-b): the
thumb dragged by the left button (tall_thumb_offset), a middle click's autoscroll (tall_auto_speed); the middle
button carried from SDL to the menus (ui_widget_port_take_middle)."""

import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, mutated, read, run  # noqa: E402

TALL = "port/linux/game/menu_screen_tall.inc"
CR, END = chr(13), "\n}\n"
CASES = ["thumb", "auto"]

# a fault in the code, and the case that must catch it
NEGATIVE_CONTROLS = {
    # the view not held at its ends
    "unclamped": (("PIN(grab_top + moved, 0.0f, range)", "(grab_top + moved)"), "thumb"),
    # the thumb's own height not taken from its run
    "whole-track": (("real range = track - height;", "real range = track;"), "thumb"),
    # no dead zone
    "no-dead": (("from > TALL_AUTO_DEAD ? from - TALL_AUTO_DEAD", "from > 0 ? from"), "auto"),
    # no most
    "no-most": (("PIN(past * TALL_AUTO_RATE, -TALL_AUTO_MOST, TALL_AUTO_MOST)", "past * TALL_AUTO_RATE"), "auto"),
}


def sizes():
    source = read(TALL)
    lines = []
    for name in ("TALL_AUTO_DEAD", "TALL_AUTO_RATE", "TALL_AUTO_MOST"):
        match = re.search(r"^#define " + name + r" (\S+)\s*$", source, re.M)
        assert match, name
        lines.append(f"#define {name} {match.group(1)}")
    return "\n".join(lines) + "\n"


def generated(fault=None):
    source = read(TALL)
    code = function(source, "tall_thumb_offset") + "\n" + function(source, "tall_auto_speed")
    if fault:
        code = mutated(code, *NEGATIVE_CONTROLS[fault][0])
    return (("sizes.inc", sizes()), ("under_test.inc", code + "\n"))


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("tall_scrollbar", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    status, output = run(build("tall_scrollbar", generated(control)), NEGATIVE_CONTROLS[control][1])
    assert status == CHECK_FAILED, f"{control} was not caught: {output}"


def test_scrollbar_wired():
    """tall_rows_frame runs the scrollbar before the sliders' drag (whose last frame's hold it reads), and a held
    thumb drags no slider; the middle button comes through SDL, the shared pointer and the menus."""
    source = read(TALL).replace(CR, "")
    start = source.index("static void tall_rows_frame(")
    body = source[start:source.index(END, start)]
    assert 0 <= body.index("tall_scrollbar(") < body.index("tall_slider_drag("), "the scrollbar not first"
    assert "!tall->thumb_held" in body, "a held thumb drags a slider"
    assert "SDL_BUTTON_MIDDLE" in read("port/linux/src/sdl_platform.c")
    assert "middle_clicks" in read("port/linux/src/d3d8_device.c")
    assert "ui_widget_port_take_middle" in read("source/interface/ui_widget.c")
    assert re.search(r"goat_scroll_to,\s*\n\s*};", read("port/linux/game/goat_settings.inc").replace("\r", ""))
