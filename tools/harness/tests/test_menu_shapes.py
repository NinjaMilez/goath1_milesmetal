"""The shapes the menus draw at the display's resolution (port/linux/game/menu_shapes.c): a rounded box (the key caps:
issue 596's corners a pixel past the caps' sides) has nothing showing past its sides, drawn as one path, its rim
blended over the pixel about it; a picture with its corners cut round (the campaign's mission pictures, issue 687: a picture of what was round
their corners laid over them let them show through) is textured over the whole of it, its corners cut and blended to
nothing. The widgets with a radius draw so (source/interface/ui_widget.c), and the campaign's pictures have one."""

import re
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, menu_layout, mutated, read, run  # noqa: E402

SOURCE = "port/linux/game/menu_shapes.c"
CASES = ["inside", "texture", "cut", "triangle"]
FUNCTIONS = ("menu_shape_rectangle", "menu_shape_outline_point", "menu_shape_outline_arc", "menu_shape_outline_close",
             "menu_shape_outline_offset", "menu_shape_quad_turned", "menu_shape_fill_triangle", "menu_shape_inside",
             "menu_shape_fill", "menu_shape_strip", "menu_shape_outline_draw", "menu_shape_box_outline",
             "menu_shape_open", "menu_shape_rounded", "menu_shape_pixel_edge", "menu_shape_rounded_picture",
             "menu_shape_triangle_pixels")
DEFINES = ("MENU_SHAPE_OUTLINE_MAXIMUM", "MENU_SHAPE_MITRE", "MENU_SHAPE_QUARTER_TURN")

# a fault in the code, and the case that must catch it
NEGATIVE_CONTROLS = {
    # the rim blended a pixel further out, as before issue 596: past the straight sides
    "edge-outside": (("menu_shape_outline_offset(outline, -0.5f, ax, ay);",
                      "menu_shape_outline_offset(outline, -1.5f, ax, ay);"), "inside"),
    # the picture's fill drawn white: only its rim textured
    "corners-untextured": (("menu_shape_fill(white, texture, pixels, ax, ay, count, fill);",
                            "menu_shape_fill(white, NULL, pixels, ax, ay, count, fill);"), "texture"),
    # the picture square: no radius
    "picture-square": (("\t\tfloorf(radius * pixels + 0.5f), 0.0f, color, 0);", "\t\t0.0f, 0.0f, color, 0);"),
                       "cut"),
    # a path's corners kept as given: one given the other way round drawn inside out
    "triangle-unturned": (("\tif (area < 0.0f)\n\t{\n\t\tfor (index = 0; index < outline->count / 2;",
                           "\tif (area < -1.0e30f)\n\t{\n\t\tfor (index = 0; index < outline->count / 2;"), "triangle"),
    # its rim blended inward, from its colour out to nothing over its fill
    "triangle-inward": (("count, rim & 0x00FFFFFFUL, rim);", "count, rim, rim & 0x00FFFFFFUL);"), "triangle"),
}


def generated(fault=None):
    source = read(SOURCE)
    structure = re.search(r"^struct menu_shape_texture\n\{.*?^\};", source, re.M | re.S).group(0)
    defines = "\n".join(re.search(r"^#define %s .*$" % name, source, re.M).group(0) for name in DEFINES)
    outline = re.search(r"^struct menu_shape_outline\n\{.*?^\};", source, re.M | re.S).group(0)
    code = structure + "\n\n" + defines + "\n\n" + outline + "\n\n" + "\n\n".join(
        function(source, name) for name in FUNCTIONS)
    if fault:
        code = mutated(code, *fault)
    return (("under_test.inc", code + "\n"),)


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("menu_shapes", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    fault, case = NEGATIVE_CONTROLS[control]
    status, output = run(build("menu_shapes", generated(fault)), case)
    assert status == CHECK_FAILED, f"the code with a fault ({control}) passed '{case}': the test cannot see it"


def test_campaign_pictures_are_cut_round():
    """Every picture of a mission (CONTINUE's, the panel's, the cards', a Custom Edition map's) is cut round, and no
    picture of corners is laid over one (issue 687)."""
    widgets = menu_layout.widgets()
    port_settings = menu_layout.port_settings
    pictures = [name for name, widget in widgets.items()
                if re.search(r"/(art|mp_map_grafix)", widget.attributes.get("bitmap", "")) and
                name.startswith(port_settings.CAMPAIGN) and "art_back" not in widget.attributes.get("bitmap", "")]
    pictures += [name for name, widget in widgets.items() if name.startswith(port_settings.CAMPAIGN) and
                 widget.attributes.get("bitmap") == port_settings.CAMPAIGN_CUSTOM_PICTURES]
    assert len(set(pictures)) >= 5, pictures
    for name in set(pictures):
        assert widgets[name].attributes.get("radius") == str(port_settings.ART_CORNER_RADIUS), name
    assert not [name for name in widgets if "corners" in name], "a picture of corners laid over a mission's"
