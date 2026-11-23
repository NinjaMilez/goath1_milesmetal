"""Hostile input for the build-time SVG converter (tools/svg2gvp.py): it either converts or raises SvgError, and
whatever it writes is a GVP stream the game's reader (port/linux/src/gvp.c) accepts. Deterministic. (First written
by Codex in a fuzz pass, then reviewed.)"""
import importlib.util
import math
import random
import struct
from pathlib import Path

import pytest


ROOT = Path(__file__).resolve().parent


def load_converter(path):
    spec = importlib.util.spec_from_file_location("svg2gvp_under_test", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


@pytest.fixture(scope="module")
def svg2gvp():
    return load_converter(ROOT / "svg2gvp.py")


def floats(data):
    assert len(data) % 4 == 0
    return struct.unpack("<%df" % (len(data) // 4), data)


def check_paint(payload):
    assert len(payload) >= 4
    kind, spread, stops = struct.unpack_from("<BBH", payload)
    assert kind in (1, 2, 3) and spread in (0, 1, 2) and stops <= 64
    at = 4
    if kind == 1:
        assert stops == 0
        values = floats(payload[at:at + 16])
        assert len(payload) == at + 16
        assert all(0 <= value <= 1 for value in values)
        return
    geometry = 16 if kind == 2 else 24
    values = floats(payload[at:at + geometry + 24])
    assert len(values) == (geometry + 24) // 4 and all(math.isfinite(value) for value in values)
    at += geometry + 24
    assert len(payload) == at + stops * 20
    previous = 0.0
    for _ in range(stops):
        offset, red, green, blue, alpha = struct.unpack_from("<5f", payload, at)
        assert previous <= offset <= 1 and all(0 <= value <= 1 for value in (red, green, blue, alpha))
        previous, at = offset, at + 20


def validate_gvp(data):
    """Subset of gvp_open's wire checks, including every converter invariant."""
    assert len(data) >= 32
    magic, version, header_size, width, height, records, flags, body_size, reserved = struct.unpack_from("<4sHHffIIII", data)
    assert (magic, version, header_size, reserved) == (b"GVP2", 2, 32, 0)
    assert math.isfinite(width) and math.isfinite(height) and width > 0 and height > 0
    assert body_size == len(data) - 32
    if flags & 1:
        assert len(data) == 32 and records == 0
        return
    at, count, previous, stack = 32, 0, None, []
    while at < len(data):
        assert at + 8 <= len(data)
        op, a, b, size = struct.unpack_from("<BBHI", data, at)
        at += 8
        assert size % 4 == 0 and at + size <= len(data)
        payload = data[at:at + size]
        at += size
        count += 1
        assert op in range(1, 8)
        if op == 1:  # PATH
            commands, coordinates, *matrix = struct.unpack_from("<II6f", payload)
            assert all(math.isfinite(value) for value in matrix)
            command_bytes = (commands + 3) & ~3
            assert len(payload) == 32 + command_bytes + coordinates * 4
            commands_data = payload[32:32 + commands]
            arities = (2, 2, 4, 6, 0)
            assert all(command < 5 for command in commands_data)
            assert coordinates == sum(arities[command] for command in commands_data)
            assert all(math.isfinite(value) for value in floats(payload[32 + command_bytes:]))
        elif op == 2:  # FILL
            assert previous == 1 and a in (0, 1) and b == 0
            check_paint(payload)
        elif op == 3:  # STROKE
            assert previous in (1, 2) and a in (0, 1, 2) and b in (0, 1, 2)
            width, miter, dashes, offset = struct.unpack_from("<ffIf", payload)
            assert all(math.isfinite(value) for value in (width, miter, offset)) and width > 0 and miter >= 1
            assert dashes <= 64 and len(payload) >= 16 + dashes * 4
            assert all(math.isfinite(value) and value >= 0 for value in floats(payload[16:16 + dashes * 4]))
            check_paint(payload[16 + dashes * 4:])
        elif op == 4:  # LAYER
            assert len(payload) == 32
            opacity, layer_flags, *values = struct.unpack("<fI2f4f", payload)
            assert 0 <= opacity <= 1 and layer_flags & ~15 == 0 and all(math.isfinite(value) for value in values)
            stack.append(op)
        elif op == 5:  # CLIP
            assert not payload and a == b == 0
            stack.append(op)
        elif op == 6:  # MASK
            assert len(payload) == 16 and a in (0, 1) and b in (0, 1)
            assert all(math.isfinite(value) for value in floats(payload))
            stack.append(op)
        else:
            assert not payload and a == b == 0 and stack
            stack.pop()
        assert len(stack) <= 16
        previous = op
    assert at == len(data) and count == records and not stack


def assert_convert_is_safe(module, svg):
    try:
        data, report = module.convert(svg.encode("utf-8"))
    except module.SvgError:
        return
    validate_gvp(data)
    if report["needs_bake"]:
        assert report["unsupported"]


@pytest.mark.parametrize("path", [
    "M0 0L1.5.5 2 2", "M0 0L1e+2-3e-2", "M0 0a1 1 0 015 5",
    "M0 0 C 1", "M0 0z 1 2", "M0 0A1e-300 1e-300 0 0 0 1 1",
    "M0 0L1e999 1", "M0 0A1e308 1e308 0 0 0 1 1", "M" + "0 " * 20000,
])
def test_path_parser_never_raises_or_returns_nonfinite(svg2gvp, path):
    result = svg2gvp.parse_path(path)
    assert all(math.isfinite(value) for _, coordinates in result for value in coordinates)
    assert_convert_is_safe(svg2gvp, f'<svg width="16" height="16"><path d="{path}"/></svg>')


def test_what_the_fuzz_pass_found_stays_fixed(svg2gvp):
    # (an arc too small to square: a line to its end; a number past f32: the path data ends there; more dashes
    # than the game reads: baked)
    assert svg2gvp.parse_path("M0 0A1e-300 1e-300 0 0 0 1 1") == [(0, (0.0, 0.0)), (1, (1.0, 1.0))]
    data, _ = svg2gvp.convert(b'<svg width="1" height="1"><path d="M0 0L1e999 1"/></svg>')
    validate_gvp(data)
    dashes = " ".join(["1"] * 65)
    data, report = svg2gvp.convert((f'<svg width="1" height="1"><path d="M0 0L1 1" '
                                    f'style="stroke:red;stroke-dasharray:{dashes}"/></svg>').encode())
    validate_gvp(data)
    assert report["needs_bake"]


def random_document(seed):
    rng = random.Random(seed)
    path_bits = ["M0 0", "L1.5.5", "a1 1 0 015 5", "z 3 4", "C1", "L1e999 0"]
    shapes = []
    for _ in range(25):
        d = " ".join(rng.choice(path_bits) for _ in range(rng.randint(1, 6)))
        transform = rng.choice(["", "scale(0)", "matrix(1 0 0 1 1e999 0)", "rotate(45)"])
        style = rng.choice(["fill:red", "fill:url(#g1);stroke:blue", "opacity:nan", "clip-path:url(#c)", "mask:url(#m)"])
        shapes.append(f'<path d="{d}" transform="{transform}" style="{style}"/>')
    nested = "<g opacity=\"0.5\">" * 18 + "<path d=\"M0 0L1 1\"/>" + "</g>" * 18
    return ("<svg width=\"20\" height=\"20\" viewBox=\"0 0 20 20\">"
            "<defs><symbol id=\"s\"><use href=\"#s\"/></symbol>"
            "<linearGradient id=\"g1\" href=\"#g2\"><stop offset=\"1\"/></linearGradient>"
            "<linearGradient id=\"g2\" href=\"#g1\"><stop offset=\"0\"/></linearGradient>"
            "<clipPath id=\"c\"><use href=\"#s\"/></clipPath><mask id=\"m\"><path d=\"M0 0L1 1\"/></mask></defs>"
            + nested + "".join(shapes) + "<unknown/><text>synthetic</text>&amp;</svg>")


def test_deterministic_document_fuzz(svg2gvp):
    for seed in range(40):
        assert_convert_is_safe(svg2gvp, random_document(seed))


def test_large_synthetic_document_and_needs_bake(svg2gvp):
    paths = "".join('<path d="M0 0L1 1"/>' for _ in range(1200))
    assert_convert_is_safe(svg2gvp, '<svg width="10" height="10">' + paths + '</svg>')
    data, report = svg2gvp.convert(b'<svg width="1" height="1"><text>synthetic</text></svg>')
    assert report["needs_bake"] and report["unsupported"] and len(data) == 32
    validate_gvp(data)


@pytest.mark.parametrize("width,height", [("0", "1"), ("-1", "1"), ("1", "0"), ("1", "-1")])
def test_zero_and_negative_document_sizes_are_svg_errors(svg2gvp, width, height):
    with pytest.raises(svg2gvp.SvgError):
        svg2gvp.convert(f'<svg width="{width}" height="{height}"/>'.encode())
