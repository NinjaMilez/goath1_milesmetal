"""The menus' SVGs become GVP display lists (tools/svg2gvp.py) that the game draws on plutovg
(port/linux/src/gvp.c, menu_vector.c) as resvg draws the SVGs; strokes stay strokes, abutting fills of one paint
draw with no seam, a broken stream is refused whole, and hit tests follow fills, never strokes.

The reference comparisons draw every menu SVG the converter turns into GVP three ways: the game's player, the
plutosvg runtime the game drew SVG with before (the menus' look must not change), and resvg ($RESVG, else resvg on
PATH; skipped without it, or without Pillow and numpy). They report the worst files.

    python tools/test_svg2gvp.py --reference REPORT.md     the comparison alone, written as a report
"""
import os
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import svg2gvp  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
MENUS = ROOT / "port/assets/menus"
# the reference comparisons, at this many pixels per unit, on premultiplied
# channels: against resvg a file passes when they differ by at most MEAN on
# average and at most BAD of its pixels by more than FAR (antialiasing differs
# a little at the edges of small icons). A Gaussian blur is plutosvg's three
# box blurs, as before, and plutovg draws a gradient through a colour table,
# which softens hard stops (two at one offset) over a few pixels: these differ
# from resvg more, so files with them are reported, not held to it. Against the plutosvg runtime: at most SAME on
# average and no pixel more than FAR apart.
REFERENCE_SCALE = 2
MEAN = 2.5
FAR = 64
BAD = 0.01
SAME = 0.1


def svg(body, size="100 100", extra=""):
    width, height = size.split()
    return (f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" '
            f'width="{width}" height="{height}" viewBox="0 0 {size}" {extra}>{body}</svg>').encode()


def records(gvp):
    """[(op, a, b, payload)] of a GVP stream, checking its framing"""
    magic, version, header, width, height, count, flags, body, reserved = svg2gvp.HEADER.unpack_from(gvp)
    assert (magic, version, header, reserved) == (b"GVP2", 2, 32, 0)
    assert body == len(gvp) - 32
    out = []
    at = 32
    while at < len(gvp):
        op, a, b, size = svg2gvp.RECORD.unpack_from(gvp, at)
        assert size % 4 == 0
        out.append((op, a, b, gvp[at + 8:at + 8 + size]))
        at += 8 + size
    assert at == len(gvp) and len(out) == count
    return out


def ops(gvp):
    return [record[0] for record in records(gvp)]


# ---------- the converter

def test_paths_keep_their_curves_and_arcs_become_cubics():
    path = svg2gvp.parse_path("M10 10 C20 0 30 0 40 10 S60 20 70 10 Q80 0 90 10 T95 20 A5 5 0 0 1 95 30 z m5 5 h3 v3")
    commands = [command for command, _ in path]
    assert commands[:5] == [svg2gvp.CMD_MOVE, svg2gvp.CMD_CUBIC, svg2gvp.CMD_CUBIC, svg2gvp.CMD_QUAD,
                            svg2gvp.CMD_QUAD]
    assert svg2gvp.CMD_CLOSE in commands and commands.count(svg2gvp.CMD_MOVE) == 2
    # (S reflects the last control point; the arc ends where it says)
    assert path[2][1][:2] == (50.0, 20.0)
    arc = [c for command, c in path if command == svg2gvp.CMD_CUBIC][-1]
    assert arc[4:] == (95.0, 30.0)
    # (a relative move after a close starts from where the subpath began)
    move = [c for command, c in path if command == svg2gvp.CMD_MOVE][1]
    assert move == (15.0, 15.0)


def test_arc_flags_may_run_together_and_bad_data_stops_at_the_last_whole_command():
    joined = svg2gvp.parse_path("M0 0a5 5 0 015 5")
    spaced = svg2gvp.parse_path("M0 0 a5 5 0 0 1 5 5")
    assert joined == spaced
    assert svg2gvp.parse_path("M0 0 L10 10 L20 x L30 30") == [(svg2gvp.CMD_MOVE, (0.0, 0.0)),
                                                              (svg2gvp.CMD_LINE, (10.0, 10.0))]


def test_strokes_stay_strokes_and_fills_alone_are_in_document_space():
    gvp, report = svg2gvp.convert(svg('<g transform="translate(10 0) scale(2)">'
                                      '<rect x="1" y="1" width="4" height="4" fill="red"/>'
                                      '<path d="M0 0 L10 0" stroke="#0f0" stroke-width="3" stroke-linecap="round" '
                                      'stroke-dasharray="2 1" fill="none"/></g>'))
    assert not report["needs_bake"]
    found = records(gvp)
    assert [r[0] for r in found] == [svg2gvp.OP_PATH, svg2gvp.OP_FILL, svg2gvp.OP_PATH, svg2gvp.OP_STROKE]
    fill_path = found[0][3]
    matrix = struct.unpack_from("<6f", fill_path, 8)
    assert matrix == svg2gvp.IDENTITY
    commands = struct.unpack_from("<I", fill_path)[0]
    coordinates = struct.unpack_from("<2f", fill_path, 32 + (commands + 3) // 4 * 4)
    assert coordinates == (12.0, 2.0)
    stroke_path, stroke = found[2][3], found[3]
    assert struct.unpack_from("<6f", stroke_path, 8) == (2.0, 0.0, 0.0, 2.0, 10.0, 0.0)
    assert stroke[2] == 1  # (the cap: round)
    width, miter, dashes, offset, d0, d1 = struct.unpack_from("<ffIfff", stroke[3])
    assert (width, miter, dashes, d0, d1) == (3.0, 4.0, 2, 2.0, 1.0)


def test_record_lengths_are_32_bit():
    # (one path of more than 65535 bytes of coordinates: the prototype's 16-bit lengths broke on these)
    points = " ".join(f"L{i % 100} {i // 100}" for i in range(12000))
    gvp, _ = svg2gvp.convert(svg(f'<path d="M0 0 {points} z" fill="#123"/>'))
    path = records(gvp)[0]
    assert path[0] == svg2gvp.OP_PATH and len(path[3]) > 65535


def test_abutting_fills_of_one_paint_merge_and_others_do_not():
    halves = ('<rect x="0" y="0" width="50" height="100" fill="#fff"/>'
              '<rect x="50" y="0" width="50" height="100" fill="#fff"/>')
    gvp, report = svg2gvp.convert(svg(halves))
    assert ops(gvp) == [svg2gvp.OP_PATH, svg2gvp.OP_FILL] and report["merged"] == 1
    # (another paint, apart, or overlapping and see-through: drawn apart)
    for body in ('<rect width="50" height="100" fill="#fff"/><rect x="50" width="50" height="100" fill="#ffe"/>',
                 '<rect width="40" height="100" fill="#fff"/><rect x="50" width="50" height="100" fill="#fff"/>',
                 '<rect width="60" height="100" fill="#fff" fill-opacity=".5"/>'
                 '<rect x="40" width="60" height="100" fill="#fff" fill-opacity=".5"/>'):
        assert ops(svg2gvp.convert(svg(body))[0]).count(svg2gvp.OP_FILL) == 2, body
    # (overlapping, opaque, turning the same way: their union, one path)
    gvp, _ = svg2gvp.convert(svg('<rect width="60" height="100" fill="#fff"/>'
                                 '<rect x="40" width="60" height="100" fill="#fff"/>'))
    assert ops(gvp).count(svg2gvp.OP_FILL) == 1


def test_gradients_resolve_units_inheritance_and_stops():
    gvp, _ = svg2gvp.convert(svg('<defs><linearGradient id="a"><stop offset="0" stop-color="red"/>'
                                 '<stop offset="1" stop-color="blue" stop-opacity=".5"/></linearGradient>'
                                 '<linearGradient id="b" href="#a" x2="0" y2="1"/>'
                                 '<radialGradient id="c" gradientUnits="userSpaceOnUse" cx="50" cy="50" r="40" '
                                 'xlink:href="#a"/><linearGradient id="d"><stop stop-color="#0f0"/></linearGradient>'
                                 '</defs><rect x="10" y="20" width="30" height="40" fill="url(#b)"/>'
                                 '<circle cx="70" cy="70" r="20" fill="url(#c)"/>'
                                 '<rect x="80" width="10" height="10" fill="url(#d)"/>'))
    fills = [r for r in records(gvp) if r[0] == svg2gvp.OP_FILL]
    kind, spread, stops = struct.unpack_from("<BBH", fills[0][3])
    assert (kind, stops) == (svg2gvp.PAINT_LINEAR, 2)
    x1, y1, x2, y2, *matrix = struct.unpack_from("<10f", fills[0][3], 4)
    # (objectBoundingBox: the box's matrix; x2 y2 inherited past href)
    assert (x1, y1, x2, y2) == (0.0, 0.0, 0.0, 1.0)
    assert matrix == [30.0, 0.0, 0.0, 40.0, 10.0, 20.0]
    last_stop = struct.unpack_from("<5f", fills[0][3], 4 + 40 + 20)
    assert last_stop == (1.0, 0.0, 0.0, 1.0, 0.5)
    assert struct.unpack_from("<B", fills[1][3])[0] == svg2gvp.PAINT_RADIAL
    # (one stop: a solid)
    assert struct.unpack_from("<B3xffff", fills[2][3]) == (svg2gvp.PAINT_SOLID, 0.0, 1.0, 0.0, 1.0)


def test_use_symbol_viewbox_and_named_colours():
    gvp, report = svg2gvp.convert(svg('<defs><symbol id="s" viewBox="0 0 10 10"><rect width="10" height="10" '
                                      'fill="currentColor"/></symbol></defs>'
                                      '<use href="#s" x="20" y="30" width="40" height="40" color="teal"/>',
                                      size="200 100"))
    path, fill = records(gvp)
    assert struct.unpack_from("<4f", path[3], 32 + 8) == (20.0, 30.0, 60.0, 30.0)
    assert struct.unpack_from("<4x3f", fill[3])[1] == pytest.approx(128 / 255)


def test_layers_for_opacity_clips_masks_and_blur():
    gvp, report = svg2gvp.convert(svg(
        '<defs><clipPath id="c"><circle cx="50" cy="50" r="30"/></clipPath>'
        '<mask id="m" maskUnits="userSpaceOnUse" x="0" y="0" width="100" height="50">'
        '<rect width="100" height="100" fill="white"/></mask>'
        '<filter id="f" filterUnits="userSpaceOnUse" x="0" y="0" width="100" height="100">'
        '<feGaussianBlur stdDeviation="2"/></filter></defs>'
        '<g opacity=".5"><rect width="10" height="10"/><rect x="20" width="10" height="10" fill="red"/></g>'
        '<g clip-path="url(#c)" mask="url(#m)"><rect width="100" height="100" fill="#00f"/></g>'
        '<rect width="10" height="10" filter="url(#f)" transform="scale(2)"/>'
        '<rect width="10" height="10" opacity=".5" fill="#0f0"/>'))
    assert not report["needs_bake"] and report["layers"] == 3
    found = records(gvp)
    layers = [r for r in found if r[0] == svg2gvp.OP_LAYER]
    assert struct.unpack_from("<fI", layers[0][3]) == (0.5, 0)
    assert struct.unpack_from("<fI", layers[1][3])[1] == svg2gvp.LAYER_CLIP | svg2gvp.LAYER_MASK
    opacity, flags, bx, by = struct.unpack_from("<fIff", layers[2][3])
    assert flags == svg2gvp.LAYER_BLUR | svg2gvp.LAYER_REGION and (bx, by) == (4.0, 4.0)
    assert found.count(found[-1]) and ops(gvp).count(svg2gvp.OP_CLIP) == 1 and ops(gvp).count(svg2gvp.OP_MASK) == 1
    # (a shape's own opacity, of one paint: in its paint, no layer)
    assert struct.unpack_from("<B3xffff", found[-1][3])[4] == 0.5
    assert ops(gvp).count(svg2gvp.OP_END) == 5


def test_what_only_a_bake_draws_is_reported_never_dropped():
    for body, what in (('<filter id="f"><feColorMatrix type="saturate" values="0"/></filter>'
                        '<rect width="10" height="10" filter="url(#f)"/>', "feColorMatrix"),
                       ('<text x="0" y="10">hi</text>', "<text>"),
                       ('<image href="a.png" width="10" height="10"/>', "<image>")):
        gvp, report = svg2gvp.convert(svg(body))
        assert report["needs_bake"] and any(what in item for item in report["unsupported"]), body
        assert struct.unpack_from("<I", gvp, 20)[0] & svg2gvp.FLAG_NEEDS_BAKE and len(gvp) == 32


def test_unreadable_svgs_are_errors():
    for data in (b"<svg", b"<html/>", svg('<rect width="1" height="1" fill="nonsense"/>'),
                 svg('<g id="a"><use href="#a"/></g>')):
        with pytest.raises(svg2gvp.SvgError):
            svg2gvp.convert(data)


def test_every_menu_svg_converts_and_only_the_logo_needs_a_bake():
    baked = []
    for path in sorted(MENUS.rglob("*.svg")):
        gvp, report = svg2gvp.convert(path.read_bytes())
        records(gvp)
        if report["needs_bake"]:
            baked.append(path.name)
    assert baked == ["halo-logo-3bb24336857b.svg"]


# ---------- the game's reader and player

def compiler():
    found = os.environ.get("CC") or shutil.which("clang") or shutil.which("cc") or shutil.which("gcc")
    if not found:
        pytest.skip("a C compiler is required")
    return found.split()


PLAYER_SOURCES = [ROOT / "port/linux/src/gvp.c", ROOT / "port/linux/src/menu_vector.c",
                  *sorted((ROOT / "port/third_party/plutovg/src").glob("*.c"))]

PROBE = r'''
#include "gvp.h"
#include "menu_vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *slurp(const char *name, unsigned long *size)
{
    FILE *file = fopen(name, "rb");
    unsigned char *data;
    long length;

    if (!file || fseek(file, 0, SEEK_END) || (length = ftell(file)) < 0 || fseek(file, 0, SEEK_SET))
        exit(3);
    data = malloc((size_t)length + 1);
    if (!data || fread(data, 1, (size_t)length, file) != (size_t)length)
        exit(3);
    fclose(file);
    *size = (unsigned long)length;
    return data;
}

/* probe draw OUT WIDTH HEIGHT SCALE GVP: raw RGBA; probe open GVP: 1 or 0;
probe contains GVP SCALE X Y: 1 or 0 */
int main(int argc, char **argv)
{
    unsigned long size, width = 0, height = 0;
    unsigned char *data = slurp(argv[argc == 7 ? 6 : 2], &size), *texels;
    const void *layers[1];
    gvp_document document;
    FILE *file;

    if (!strcmp(argv[1], "open"))
        return printf("%d\n", gvp_open(data, size, &document)), 0;
    if (!strcmp(argv[1], "contains"))
        return printf("%d\n", menu_vector_contains(data, size, (float)atof(argv[3]), (float)atof(argv[4]),
            (float)atof(argv[5]))), 0;
    layers[0] = data;
    texels = menu_vector_pixels(1, layers, &size, atol(argv[3]), atol(argv[4]), (float)atof(argv[5]), NULL, &width,
        &height);
    if (!texels)
        return 1;
    file = fopen(argv[2], "wb");
    fwrite(&width, 1, 4, file);
    fwrite(&height, 1, 4, file);
    fwrite(texels, 4, width * height, file);
    fclose(file);
    return 0;
}
'''


@pytest.fixture(scope="module")
def probe(tmp_path_factory):
    folder = tmp_path_factory.mktemp("gvp")
    source = folder / "probe.c"
    source.write_text(PROBE)
    executable = folder / ("probe.exe" if os.name == "nt" else "probe")
    subprocess.run([*compiler(), "-O2", "-std=gnu11", "-Wall", "-Wno-unused-function", "-DPLUTOVG_BUILD_STATIC",
                    "-DPLUTOVG_DISABLE_FONT_FACE_CACHE_LOAD", f"-I{ROOT / 'port/linux/src'}",
                    f"-I{ROOT / 'port/third_party/plutovg/include'}", "-o", str(executable), str(source),
                    *map(str, PLAYER_SOURCES), *([] if os.name == "nt" else ["-lm"])], check=True)
    return executable, folder


def draw(probe, gvp, width, height, scale):
    executable, folder = probe
    source, out = folder / "in.gvp", folder / "out.rgba"
    source.write_bytes(gvp)
    subprocess.run([str(executable), "draw", str(out), str(width), str(height), str(scale), str(source)], check=True)
    raw = out.read_bytes()
    w, h = struct.unpack_from("<II", raw)
    return w, h, raw[8:]


def run(probe, *arguments):
    executable, folder = probe
    return subprocess.run([str(executable), *map(str, arguments)], capture_output=True, text=True,
                          check=True).stdout.strip()


def test_abutting_halves_draw_with_no_seam(probe):
    for body in ('<rect width="50.5" height="10" fill="#fff"/><rect x="50.5" width="49.5" height="10" fill="#fff"/>',
                 '<path d="M0 0 H33.3 V10 H0z" fill="#fff"/><path d="M33.3 0 H100 V10 H33.3z" fill="#fff"/>'):
        gvp, _ = svg2gvp.convert(svg(body, size="100 10"))
        w, h, texels = draw(probe, gvp, 100, 10, 1)
        assert min(texels[3::4]) == 255, body


def test_strokes_and_layers_draw(probe):
    gvp, _ = svg2gvp.convert(svg('<path d="M10 50 H90" stroke="#f00" stroke-width="10" fill="none"/>'
                                 '<g opacity=".5"><rect x="0" y="0" width="20" height="20" fill="#00f"/></g>'))
    w, h, texels = draw(probe, gvp, 100, 100, 1)
    at = lambda x, y: texels[(y * w + x) * 4:(y * w + x) * 4 + 4]
    assert tuple(at(50, 50)) == (255, 0, 0, 255)
    assert at(50, 40)[3] == 0
    assert abs(at(10, 10)[3] - 128) <= 1 and at(10, 10)[2] == 255


def test_hit_tests_follow_fills_never_strokes(probe):
    executable, folder = probe
    gvp, _ = svg2gvp.convert(svg('<circle cx="50" cy="50" r="20" fill="#fff"/>'
                                 '<path d="M0 90 H100" stroke="#fff" stroke-width="10"/>'))
    source = folder / "hit.gvp"
    source.write_bytes(gvp)
    assert run(probe, "contains", source, 2, 100, 100) == "1"
    assert run(probe, "contains", source, 2, 10, 10) == "0"
    assert run(probe, "contains", source, 2, 100, 180) == "0"


def test_broken_streams_are_refused_whole(probe):
    import random
    executable, folder = probe
    gvp, _ = svg2gvp.convert((MENUS / "svg/shell/main_menu/settings_select/multiplayer_setup/playlist_edit/"
                                       "game_type_select/rules_options__4.svg").read_bytes())
    source = folder / "bad.gvp"
    source.write_bytes(gvp)
    assert run(probe, "open", source) == "1"
    generator = random.Random(1)
    cases = [gvp[:-4], gvp[:31], gvp + b"\0" * 4, gvp[:8] + b"\0" * 8 + gvp[16:]]
    for _ in range(60):
        damaged = bytearray(gvp)
        for _ in range(generator.randint(1, 4)):
            damaged[generator.randrange(32, len(damaged))] = generator.randrange(256)
        cases.append(bytes(damaged))
    for case in cases[:4]:
        source.write_bytes(case)
        assert run(probe, "open", source) == "0"
    for case in cases[4:]:
        # (whatever it says, the reader neither crashes nor reads past the end)
        source.write_bytes(case)
        assert run(probe, "open", source) in ("0", "1")


# ---------- against resvg and the plutosvg runtime

def resvg():
    found = os.environ.get("RESVG") or shutil.which("resvg")
    if not found:
        pytest.skip("resvg is required ($RESVG or PATH)")
    return found


BAKE_SOURCES = [ROOT / "tools/menu_vector_bake.c", ROOT / "tools/menu_vector_svg.c", *PLAYER_SOURCES,
                ROOT / "port/third_party/plutosvg/plutosvg.c"]


def build_bake(folder):
    """tools/menu_vector_bake.c: draws GVP as the game does, and SVG with plutosvg as the game did"""
    executable = folder / ("bake.exe" if os.name == "nt" else "bake")
    subprocess.run([*compiler(), "-O2", "-std=gnu11", "-w", "-DPLUTOVG_BUILD_STATIC", "-DPLUTOSVG_BUILD_STATIC",
                    "-DPLUTOVG_DISABLE_FONT_FACE_CACHE_LOAD", f"-I{ROOT / 'port/linux/src'}",
                    f"-I{ROOT / 'port/third_party/plutovg/include'}", f"-I{ROOT / 'port/third_party/plutosvg'}",
                    "-o", str(executable), *map(str, BAKE_SOURCES), *([] if os.name == "nt" else ["-lm"])],
                   check=True)
    return executable


def compare_file(bake, resvg_path, path, folder):
    """(blurred, GVP against plutosvg, GVP against resvg) of the menu SVG at
    path, each (mean difference, share of pixels far apart); None if baked"""
    import zlib
    import numpy
    from PIL import Image

    gvp, report = svg2gvp.convert(path.read_bytes())
    if report["needs_bake"]:
        return None
    width, height = int(report["width"]), int(report["height"])
    # (short names: Windows' paths stop at 260 characters)
    stem = folder / ("%08x" % zlib.crc32(path.as_posix().encode()))
    gvp_path = stem.with_suffix(".gvp")
    gvp_path.write_bytes(gvp)
    pictures = []
    for suffix, source in ((".new", gvp_path), (".old", path)):
        subprocess.run([str(bake), str(stem) + suffix, str(width), str(height), str(REFERENCE_SCALE), str(source)],
                       check=True)
        raw = Path(str(stem) + suffix).read_bytes()
        w, h = struct.unpack_from("<II", raw, 4)
        pictures.append(numpy.frombuffer(raw, numpy.uint8, offset=12).reshape(h, w, 4).astype(numpy.int32))
    png = Path(str(stem) + ".png")
    subprocess.run([resvg_path, "-w", str(width * REFERENCE_SCALE), "-h", str(height * REFERENCE_SCALE), str(path),
                    str(png)], check=True, capture_output=True)
    pictures.append(numpy.asarray(Image.open(png).convert("RGBA")).astype(numpy.int32))

    def premultiplied(picture):
        return numpy.concatenate([picture[..., :3] * picture[..., 3:] // 255, picture[..., 3:]], -1)

    def difference(a, b):
        if a.shape != b.shape:
            return (255.0, 1.0)
        far = numpy.abs(premultiplied(a) - premultiplied(b)).max(-1)
        return (float(far.mean()), float((far > FAR).mean()))

    blurred = b"feGaussianBlur" in path.read_bytes() or hard_stops(path.read_text(encoding="utf-8"))
    return blurred, difference(pictures[0], pictures[1]), difference(pictures[0], pictures[2])


def hard_stops(text):
    """whether a gradient of the SVG has two stops at one offset"""
    import re
    for gradient in re.findall(r"<(?:linear|radial)Gradient\b.*?</(?:linear|radial)Gradient>", text, re.S):
        offsets = re.findall(r"<stop\b[^>]*?\boffset=\"([^\"]*)\"", gradient)
        if any(a == b for a, b in zip(offsets, offsets[1:])):
            return True
    return False


def reference(folder):
    resvg_path = resvg()
    pytest.importorskip("PIL")
    pytest.importorskip("numpy")
    bake = build_bake(folder)
    paths = sorted(MENUS.rglob("*.svg"))
    with ThreadPoolExecutor(max_workers=2) as pool:
        results = list(pool.map(lambda path: (path, compare_file(bake, resvg_path, path, folder)), paths))
    return [(path.relative_to(MENUS).as_posix(), *result) for path, result in results if result is not None]


def changed(before):
    return before[0] > SAME or before[1] > 0


def unlike(resvg_result):
    return resvg_result[0] > MEAN or resvg_result[1] > BAD


@pytest.fixture(scope="module")
def references(tmp_path_factory):
    return reference(tmp_path_factory.mktemp("reference"))


def test_menu_svgs_draw_as_the_plutosvg_runtime_drew_them(references):
    print("worst against the plutosvg runtime (mean difference, share far apart):")
    for name, _, before, _ in sorted(references, key=lambda item: item[2], reverse=True)[:5]:
        print(f"  {name}: {before[0]:.3f} {before[1]:.4f}")
    assert not [name for name, _, before, _ in references if changed(before)]


def test_menu_svgs_draw_as_resvg_draws_them(references):
    print("worst against resvg (mean difference, share far apart):")
    for name, blurred, _, against in sorted(references, key=lambda item: (item[3][1], item[3][0]), reverse=True)[:10]:
        print(f"  {name}: {against[0]:.3f} {against[1]:.4f}{' (blurred or hard stops)' if blurred else ''}")
    assert not [name for name, blurred, _, against in references if not blurred and unlike(against)]


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "--reference":
        import tempfile
        with tempfile.TemporaryDirectory() as temporary:
            results = reference(Path(temporary))
        results.sort(key=lambda item: (item[3][1], item[3][0]), reverse=True)
        lines = ["# GVP against the plutosvg runtime and resvg", "",
                 f"{len(results)} menu SVGs at {REFERENCE_SCALE} pixels per unit, premultiplied. Against the plutosvg "
                 f"runtime: changed if the mean difference is over {SAME} or any pixel is more than {FAR} apart. "
                 f"Against resvg: unlike if the mean is over {MEAN} or over {BAD:.0%} of pixels are more than {FAR} "
                 "apart (files with a blur or hard gradient stops are reported, not held to it).", "",
                 "| file | blur or hard stops | plutosvg mean | far | resvg mean | far | |", "|---|---|---|---|---|---|---|"]
        for name, blurred, before, against in results:
            verdict = "changed" if changed(before) else "unlike resvg" if unlike(against) and not blurred else ""
            lines.append(f"| {name} | {'yes' if blurred else ''} | {before[0]:.3f} | {before[1]:.4%} | "
                         f"{against[0]:.3f} | {against[1]:.4%} | {verdict} |")
        Path(sys.argv[2]).write_text("\n".join(lines) + "\n")
        print(f"{len(results)} files: {sum(changed(r[2]) for r in results)} changed from the plutosvg runtime, "
              f"{sum(unlike(r[3]) and not r[1] for r in results)} unblurred unlike resvg, "
              f"{sum(unlike(r[3]) and r[1] for r in results)} blurred unlike resvg")
    else:
        print(__doc__)
