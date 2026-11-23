#!/usr/bin/env python3
"""svg2gvp: an SVG turned into a GVP display list, when the game is built.

The menus' vector art (port/assets/menus) is drawn by the game from GVP, a
small little-endian display list of its own (port/linux/src/gvp.h), never
from SVG: no SVG parser runs in the game. This converter resolves what SVG
leaves to a renderer (use and symbol, inheritance, transforms, units,
objectBoundingBox units, arcs) and keeps the rest as records: paths with
their curves, fills, strokes as strokes (widths, joins, caps, dashes; the
game's stroker draws them), solid, linear and radial paints, and layers only
for group opacity, clip paths, masks and Gaussian blur. Abutting fills of
one paint become one compound path, so that their shared edge shows no seam.

Anything it cannot convert exactly (any other filter, text, images,
patterns, markers) marks the picture needs_bake: tools/embed_assets.py then
draws it when the game is built (tools/menu_vector_bake.c), as the title
logo is. Nothing is dropped silently: each such feature is reported.

    python tools/svg2gvp.py IN.svg OUT.gvp     one file (prints its report)
    python tools/svg2gvp.py --tree DIR OUTDIR  every SVG under DIR

Python's standard library only. The design: tools/svg2gvp-DESIGN.md.
"""
import math
import re
import struct
import sys
import xml.etree.ElementTree as ElementTree
from pathlib import Path

VERSION = 2
MAGIC = b"GVP2"
HEADER = struct.Struct("<4sHHffIIII")
RECORD = struct.Struct("<BBHI")
FLAG_NEEDS_BAKE = 1

# records (port/linux/src/gvp.h)
OP_PATH, OP_FILL, OP_STROKE, OP_LAYER, OP_CLIP, OP_MASK, OP_END = 1, 2, 3, 4, 5, 6, 7
# path commands
CMD_MOVE, CMD_LINE, CMD_QUAD, CMD_CUBIC, CMD_CLOSE = 0, 1, 2, 3, 4
CMD_COORDS = {CMD_MOVE: 2, CMD_LINE: 2, CMD_QUAD: 4, CMD_CUBIC: 6, CMD_CLOSE: 0}
# paints
PAINT_SOLID, PAINT_LINEAR, PAINT_RADIAL = 1, 2, 3
SPREADS = {"pad": 0, "reflect": 1, "repeat": 2}
JOINS = {"miter": 0, "miter-clip": 0, "arcs": 0, "round": 1, "bevel": 2}
CAPS = {"butt": 0, "round": 1, "square": 2}
# layer flags
LAYER_CLIP, LAYER_MASK, LAYER_BLUR, LAYER_REGION = 1, 2, 4, 8
# the deepest layers nest (the game refuses deeper)
MAX_DEPTH = 16
MAX_STOPS = 64
MAX_DASHES = 64
IDENTITY = (1.0, 0.0, 0.0, 1.0, 0.0, 0.0)
# abutting: shapes whose boxes are this close (document units)
TOUCH = 1e-3

SVG_NS = "{http://www.w3.org/2000/svg}"
XLINK_HREF = "{http://www.w3.org/1999/xlink}href"

# properties that inherit (SVG 1.1's, those the converter reads)
INHERITED = {"fill", "fill-opacity", "fill-rule", "stroke", "stroke-opacity", "stroke-width", "stroke-linejoin",
             "stroke-linecap", "stroke-miterlimit", "stroke-dasharray", "stroke-dashoffset", "clip-rule", "color",
             "visibility", "paint-order"}
DEFAULTS = {"fill": "black", "fill-opacity": "1", "fill-rule": "nonzero", "stroke": "none", "stroke-opacity": "1",
            "stroke-width": "1", "stroke-linejoin": "miter", "stroke-linecap": "butt", "stroke-miterlimit": "4",
            "stroke-dasharray": "none", "stroke-dashoffset": "0", "clip-rule": "nonzero", "color": "black",
            "visibility": "visible", "paint-order": "normal"}
PROPERTIES = INHERITED | {"opacity", "clip-path", "mask", "filter", "display", "stop-color", "stop-opacity",
                          "mask-type", "transform"}
# elements drawn, and those that only define
SHAPES = {"path", "rect", "circle", "ellipse", "line", "polyline", "polygon"}
CONTAINERS = {"g", "svg", "a", "switch"}
IGNORED = {"defs", "title", "desc", "metadata", "style", "linearGradient", "radialGradient", "clipPath", "mask",
           "filter", "symbol", "stop"}
# drawn only by the bake (needs_bake)
UNSUPPORTED = {"text", "image", "pattern", "marker", "foreignObject", "tspan", "textPath"}

COLORS = {
    "aliceblue": "f0f8ff", "antiquewhite": "faebd7", "aqua": "00ffff", "aquamarine": "7fffd4", "azure": "f0ffff",
    "beige": "f5f5dc", "bisque": "ffe4c4", "black": "000000", "blanchedalmond": "ffebcd", "blue": "0000ff",
    "blueviolet": "8a2be2", "brown": "a52a2a", "burlywood": "deb887", "cadetblue": "5f9ea0", "chartreuse": "7fff00",
    "chocolate": "d2691e", "coral": "ff7f50", "cornflowerblue": "6495ed", "cornsilk": "fff8dc", "crimson": "dc143c",
    "cyan": "00ffff", "darkblue": "00008b", "darkcyan": "008b8b", "darkgoldenrod": "b8860b", "darkgray": "a9a9a9",
    "darkgreen": "006400", "darkgrey": "a9a9a9", "darkkhaki": "bdb76b", "darkmagenta": "8b008b",
    "darkolivegreen": "556b2f", "darkorange": "ff8c00", "darkorchid": "9932cc", "darkred": "8b0000",
    "darksalmon": "e9967a", "darkseagreen": "8fbc8f", "darkslateblue": "483d8b", "darkslategray": "2f4f4f",
    "darkslategrey": "2f4f4f", "darkturquoise": "00ced1", "darkviolet": "9400d3", "deeppink": "ff1493",
    "deepskyblue": "00bfff", "dimgray": "696969", "dimgrey": "696969", "dodgerblue": "1e90ff",
    "firebrick": "b22222", "floralwhite": "fffaf0", "forestgreen": "228b22", "fuchsia": "ff00ff",
    "gainsboro": "dcdcdc", "ghostwhite": "f8f8ff", "gold": "ffd700", "goldenrod": "daa520", "gray": "808080",
    "grey": "808080", "green": "008000", "greenyellow": "adff2f", "honeydew": "f0fff0", "hotpink": "ff69b4",
    "indianred": "cd5c5c", "indigo": "4b0082", "ivory": "fffff0", "khaki": "f0e68c", "lavender": "e6e6fa",
    "lavenderblush": "fff0f5", "lawngreen": "7cfc00", "lemonchiffon": "fffacd", "lightblue": "add8e6",
    "lightcoral": "f08080", "lightcyan": "e0ffff", "lightgoldenrodyellow": "fafad2", "lightgray": "d3d3d3",
    "lightgreen": "90ee90", "lightgrey": "d3d3d3", "lightpink": "ffb6c1", "lightsalmon": "ffa07a",
    "lightseagreen": "20b2aa", "lightskyblue": "87cefa", "lightslategray": "778899", "lightslategrey": "778899",
    "lightsteelblue": "b0c4de", "lightyellow": "ffffe0", "lime": "00ff00", "limegreen": "32cd32", "linen": "faf0e6",
    "magenta": "ff00ff", "maroon": "800000", "mediumaquamarine": "66cdaa", "mediumblue": "0000cd",
    "mediumorchid": "ba55d3", "mediumpurple": "9370db", "mediumseagreen": "3cb371", "mediumslateblue": "7b68ee",
    "mediumspringgreen": "00fa9a", "mediumturquoise": "48d1cc", "mediumvioletred": "c71585",
    "midnightblue": "191970", "mintcream": "f5fffa", "mistyrose": "ffe4e1", "moccasin": "ffe4b5",
    "navajowhite": "ffdead", "navy": "000080", "oldlace": "fdf5e6", "olive": "808000", "olivedrab": "6b8e23",
    "orange": "ffa500", "orangered": "ff4500", "orchid": "da70d6", "palegoldenrod": "eee8aa", "palegreen": "98fb98",
    "paleturquoise": "afeeee", "palevioletred": "db7093", "papayawhip": "ffefd5", "peachpuff": "ffdab9",
    "peru": "cd853f", "pink": "ffc0cb", "plum": "dda0dd", "powderblue": "b0e0e6", "purple": "800080",
    "rebeccapurple": "663399", "red": "ff0000", "rosybrown": "bc8f8f", "royalblue": "4169e1",
    "saddlebrown": "8b4513", "salmon": "fa8072", "sandybrown": "f4a460", "seagreen": "2e8b57",
    "seashell": "fff5ee", "sienna": "a0522d", "silver": "c0c0c0", "skyblue": "87ceeb", "slateblue": "6a5acd",
    "slategray": "708090", "slategrey": "708090", "snow": "fffafa", "springgreen": "00ff7f", "steelblue": "4682b4",
    "tan": "d2b48c", "teal": "008080", "thistle": "d8bfd8", "tomato": "ff6347", "turquoise": "40e0d0",
    "violet": "ee82ee", "wheat": "f5deb3", "white": "ffffff", "whitesmoke": "f5f5f5", "yellow": "ffff00",
    "yellowgreen": "9acd32"}

UNITS = {"": 1.0, "px": 1.0, "pt": 4.0 / 3.0, "pc": 16.0, "mm": 96.0 / 25.4, "cm": 96.0 / 2.54, "in": 96.0,
         "em": 16.0, "ex": 8.0}
NUMBER = r"[+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?"
NUMBER_RE = re.compile(NUMBER)
LENGTH_RE = re.compile(r"\s*(" + NUMBER + r")\s*(px|pt|pc|mm|cm|in|em|ex|%)?\s*$")
FLOAT32_MAX = 3.4028234663852886e38


class SvgError(ValueError):
    """an SVG the converter cannot read at all"""


# ---------- matrices: (a, b, c, d, e, f), x' = a x + c y + e, y' = b x + d y + f

def mul(m, n):
    """m after n: the point mapped by n, then by m"""
    a, b, c, d, e, f = m
    p, q, r, s, t, u = n
    return (a * p + c * q, b * p + d * q, a * r + c * s, b * r + d * s, a * t + c * u + e, b * t + d * u + f)


def apply(m, x, y):
    return m[0] * x + m[2] * y + m[4], m[1] * x + m[3] * y + m[5]


def translate(x, y):
    return (1.0, 0.0, 0.0, 1.0, x, y)


def scale(x, y):
    return (x, 0.0, 0.0, y, 0.0, 0.0)


def determinant(m):
    return m[0] * m[3] - m[1] * m[2]


def is_identity(m):
    return all(abs(v - w) < 1e-9 for v, w in zip(m, IDENTITY))


def matrix_scales(m):
    """the lengths a unit along x and along y become"""
    return math.hypot(m[0], m[1]), math.hypot(m[2], m[3])


def parse_transform(text):
    m = IDENTITY
    if not text:
        return m
    for name, arguments in re.findall(r"([a-zA-Z]+)\s*\(([^)]*)\)", text):
        values = [float(v) for v in NUMBER_RE.findall(arguments)]
        if any(not math.isfinite(v) or abs(v) > FLOAT32_MAX for v in values):
            raise SvgError(f"transform {name}({arguments}) cannot be read")
        if name == "matrix" and len(values) == 6:
            n = tuple(values)
        elif name == "translate" and values:
            n = translate(values[0], values[1] if len(values) > 1 else 0.0)
        elif name == "scale" and values:
            n = scale(values[0], values[1] if len(values) > 1 else values[0])
        elif name == "rotate" and values:
            angle = math.radians(values[0])
            cos, sin = math.cos(angle), math.sin(angle)
            n = (cos, sin, -sin, cos, 0.0, 0.0)
            if len(values) == 3:
                n = mul(translate(values[1], values[2]), mul(n, translate(-values[1], -values[2])))
        elif name == "skewX" and values:
            n = (1.0, 0.0, math.tan(math.radians(values[0])), 1.0, 0.0, 0.0)
        elif name == "skewY" and values:
            n = (1.0, math.tan(math.radians(values[0])), 0.0, 1.0, 0.0, 0.0)
        else:
            raise SvgError(f"transform {name}({arguments}) cannot be read")
        m = mul(m, n)
    return m


# ---------- paths: [(command, (coordinates...)), ...]

def arc_to_cubics(x0, y0, rx, ry, angle, large, sweep, x, y):
    """an elliptical arc (SVG's endpoint form) as cubic Béziers"""
    if (x0, y0) == (x, y):
        return []
    rx, ry = abs(rx), abs(ry)
    if rx == 0 or ry == 0:
        return [(CMD_LINE, (x, y))]
    phi = math.radians(angle % 360)
    cos, sin = math.cos(phi), math.sin(phi)
    dx, dy = (x0 - x) / 2, (y0 - y) / 2
    x1p, y1p = cos * dx + sin * dy, -sin * dx + cos * dy
    lam = (x1p * x1p) / (rx * rx) + (y1p * y1p) / (ry * ry)
    if lam > 1:
        rx, ry = rx * math.sqrt(lam), ry * math.sqrt(lam)
    numerator = rx * rx * ry * ry - rx * rx * y1p * y1p - ry * ry * x1p * x1p
    denominator = rx * rx * y1p * y1p + ry * ry * x1p * x1p
    factor = math.sqrt(max(0.0, numerator / denominator)) if denominator else 0.0
    if large == sweep:
        factor = -factor
    cxp, cyp = factor * rx * y1p / ry, -factor * ry * x1p / rx
    cx, cy = cos * cxp - sin * cyp + (x0 + x) / 2, sin * cxp + cos * cyp + (y0 + y) / 2

    def angle_of(ux, uy, vx, vy):
        a = math.atan2(ux * vy - uy * vx, ux * vx + uy * vy)
        return a

    theta = angle_of(1, 0, (x1p - cxp) / rx, (y1p - cyp) / ry)
    delta = angle_of((x1p - cxp) / rx, (y1p - cyp) / ry, (-x1p - cxp) / rx, (-y1p - cyp) / ry)
    if not sweep and delta > 0:
        delta -= 2 * math.pi
    elif sweep and delta < 0:
        delta += 2 * math.pi
    segments = max(1, int(math.ceil(abs(delta) / (math.pi / 2) - 1e-9)))
    step = delta / segments
    k = 4.0 / 3.0 * math.tan(step / 4)
    out = []
    for i in range(segments):
        t1, t2 = theta + i * step, theta + (i + 1) * step
        c1, s1, c2, s2 = math.cos(t1), math.sin(t1), math.cos(t2), math.sin(t2)
        points = [(c1 - k * s1, s1 + k * c1), (c2 + k * s2, s2 - k * c2), (c2, s2)]
        mapped = []
        for px, py in points:
            px, py = px * rx, py * ry
            mapped += [cos * px - sin * py + cx, sin * px + cos * py + cy]
        if i == segments - 1:
            mapped[4], mapped[5] = x, y
        out.append((CMD_CUBIC, tuple(mapped)))
    return out


PATH_TOKEN = re.compile(r"([MmLlHhVvCcSsQqTtAaZz])|(" + NUMBER + r")")
PATH_ARITY = {"M": 2, "L": 2, "H": 1, "V": 1, "C": 6, "S": 4, "Q": 4, "T": 2, "A": 7, "Z": 0}


def parse_path(d):
    """SVG path data as absolute commands; an error stops at the last whole
    command, as SVG says"""
    tokens = []
    position = 0
    d = d or ""
    # (an arc's flags are one digit each and may run together: "a1 1 0 015 5")
    arc = argument = 0
    while position < len(d):
        if d[position] in " \t\r\n,":
            position += 1
            continue
        if arc and argument % 7 in (3, 4):
            if d[position] not in "01":
                break
            tokens.append(float(d[position]))
            position += 1
            argument += 1
            continue
        match = PATH_TOKEN.match(d, position)
        if not match:
            break
        if match.group(1):
            tokens.append(match.group(1))
            arc, argument = match.group(1) in "Aa", 0
        else:
            value = float(match.group(2))
            # The display list stores f32 coordinates.  SVG permits numbers
            # outside that range, but treating an incomplete command as the
            # end of path data is safer than emitting an unreadable stream.
            if not math.isfinite(value) or abs(value) > FLOAT32_MAX:
                break
            tokens.append(value)
            argument += 1
        position = match.end()
    out = []
    x = y = start_x = start_y = 0.0
    last_control = None
    last_command = ""
    index = 0
    command = None
    while index < len(tokens):
        token = tokens[index]
        if isinstance(token, str):
            command = token
            index += 1
        elif command is None:
            break
        upper = command.upper()
        relative = command != upper
        arity = PATH_ARITY[upper]
        if arity == 0:
            out.append((CMD_CLOSE, ()))
            x, y = start_x, start_y
            last_control, last_command = None, "Z"
            if index < len(tokens) and not isinstance(tokens[index], str):
                break
            continue
        if index + arity > len(tokens) or any(isinstance(t, str) for t in tokens[index:index + arity]):
            break
        values = tokens[index:index + arity]
        index += arity
        base_x, base_y = (x, y) if relative else (0.0, 0.0)
        if upper == "M":
            x, y = values[0] + base_x, values[1] + base_y
            start_x, start_y = x, y
            out.append((CMD_MOVE, (x, y)))
            command = "l" if relative else "L"
            last_control = None
        elif upper == "L":
            x, y = values[0] + base_x, values[1] + base_y
            out.append((CMD_LINE, (x, y)))
            last_control = None
        elif upper == "H":
            x = values[0] + base_x
            out.append((CMD_LINE, (x, y)))
            last_control = None
        elif upper == "V":
            y = values[0] + base_y
            out.append((CMD_LINE, (x, y)))
            last_control = None
        elif upper == "C":
            c = [values[0] + base_x, values[1] + base_y, values[2] + base_x, values[3] + base_y,
                 values[4] + base_x, values[5] + base_y]
            out.append((CMD_CUBIC, tuple(c)))
            last_control = ("C", c[2], c[3])
            x, y = c[4], c[5]
        elif upper == "S":
            if last_control and last_control[0] == "C":
                rx1, ry1 = 2 * x - last_control[1], 2 * y - last_control[2]
            else:
                rx1, ry1 = x, y
            c = [rx1, ry1, values[0] + base_x, values[1] + base_y, values[2] + base_x, values[3] + base_y]
            out.append((CMD_CUBIC, tuple(c)))
            last_control = ("C", c[2], c[3])
            x, y = c[4], c[5]
        elif upper == "Q":
            c = [values[0] + base_x, values[1] + base_y, values[2] + base_x, values[3] + base_y]
            out.append((CMD_QUAD, tuple(c)))
            last_control = ("Q", c[0], c[1])
            x, y = c[2], c[3]
        elif upper == "T":
            if last_control and last_control[0] == "Q":
                qx, qy = 2 * x - last_control[1], 2 * y - last_control[2]
            else:
                qx, qy = x, y
            c = [qx, qy, values[0] + base_x, values[1] + base_y]
            out.append((CMD_QUAD, tuple(c)))
            last_control = ("Q", qx, qy)
            x, y = c[2], c[3]
        elif upper == "A":
            ex, ey = values[5] + base_x, values[6] + base_y
            try:
                out += arc_to_cubics(x, y, values[0], values[1], values[2], values[3] != 0, values[4] != 0, ex, ey)
            except (ArithmeticError, ValueError, OverflowError):
                out.append((CMD_LINE, (ex, ey)))
            x, y = ex, ey
            last_control = None
        # a subpath's drawing commands after a close start where it began
        if out and out[-1][0] != CMD_MOVE and last_command == "Z":
            out.insert(len(out) - 1, (CMD_MOVE, (start_x, start_y)))
        last_command = upper
    # (a lone move draws nothing)
    return out


def path_transform(path, m):
    out = []
    for command, coords in path:
        mapped = []
        for i in range(0, len(coords), 2):
            mapped += apply(m, coords[i], coords[i + 1])
        out.append((command, tuple(mapped)))
    return out


def _extrema(p0, p1, p2, p3):
    """the parameters in (0, 1) where a cubic's coordinate turns"""
    a = -p0 + 3 * p1 - 3 * p2 + p3
    b = 2 * (p0 - 2 * p1 + p2)
    c = p1 - p0
    roots = []
    if abs(a) < 1e-12:
        if abs(b) > 1e-12:
            roots.append(-c / b)
    else:
        disc = b * b - 4 * a * c
        if disc >= 0:
            sq = math.sqrt(disc)
            roots += [(-b + sq) / (2 * a), (-b - sq) / (2 * a)]
    return [t for t in roots if 0 < t < 1]


def path_bbox(path):
    """the exact bounding box (x0, y0, x1, y1), or None"""
    xs, ys = [], []
    x = y = 0.0
    for command, c in path:
        if command in (CMD_MOVE, CMD_LINE):
            x, y = c
            xs.append(x), ys.append(y)
        elif command == CMD_QUAD:
            # (as the cubic it is)
            c = (x + 2 / 3 * (c[0] - x), y + 2 / 3 * (c[1] - y), c[2] + 2 / 3 * (c[0] - c[2]),
                 c[3] + 2 / 3 * (c[1] - c[3]), c[2], c[3])
            command = CMD_CUBIC
        if command == CMD_CUBIC:
            for axis, values, start in ((0, xs, x), (1, ys, y)):
                p = (start, c[axis], c[axis + 2], c[axis + 4])
                values.append(p[3])
                for t in _extrema(*p):
                    u = 1 - t
                    values.append(u * u * u * p[0] + 3 * u * u * t * p[1] + 3 * u * t * t * p[2] + t * t * t * p[3])
            x, y = c[4], c[5]
    if not xs:
        return None
    return (min(xs), min(ys), max(xs), max(ys))


def subpath_areas(path):
    """each subpath's signed area (curves sampled)"""
    areas = []
    points = []
    x = y = 0.0

    def finish():
        if len(points) > 2:
            areas.append(sum(points[i][0] * points[i - 1][1] - points[i - 1][0] * points[i][1]
                             for i in range(len(points))) / 2)

    for command, c in path:
        if command == CMD_MOVE:
            finish()
            points = [c]
            x, y = c
        elif command == CMD_LINE:
            points.append(c)
            x, y = c
        elif command in (CMD_QUAD, CMD_CUBIC):
            if command == CMD_QUAD:
                c = (x + 2 / 3 * (c[0] - x), y + 2 / 3 * (c[1] - y), c[2] + 2 / 3 * (c[0] - c[2]),
                     c[3] + 2 / 3 * (c[1] - c[3]), c[2], c[3])
            for i in range(1, 9):
                t = i / 8
                u = 1 - t
                points.append((u ** 3 * x + 3 * u * u * t * c[0] + 3 * u * t * t * c[2] + t ** 3 * c[4],
                               u ** 3 * y + 3 * u * u * t * c[1] + 3 * u * t * t * c[3] + t ** 3 * c[5]))
            x, y = c[4], c[5]
    finish()
    return areas


def bbox_union(a, b):
    if a is None:
        return b
    if b is None:
        return a
    return (min(a[0], b[0]), min(a[1], b[1]), max(a[2], b[2]), max(a[3], b[3]))


def bbox_transform(box, m):
    if box is None:
        return None
    corners = [apply(m, x, y) for x in (box[0], box[2]) for y in (box[1], box[3])]
    return (min(p[0] for p in corners), min(p[1] for p in corners), max(p[0] for p in corners),
            max(p[1] for p in corners))


# ---------- the drawing, as the converter keeps it until it is written

class Paint:
    """a fill's or a stroke's paint: kind, spread, geometry (x1 y1 x2 y2, or
    cx cy r fx fy fr), the matrix to the path's space, and the stops
    ((offset, r, g, b, a) straight sRGB)"""

    def __init__(self, kind, stops, geometry=(), matrix=IDENTITY, spread=0):
        self.kind, self.stops, self.geometry, self.matrix, self.spread = kind, stops, geometry, matrix, spread

    def opaque(self):
        return all(stop[4] >= 1.0 for stop in self.stops)

    def times(self, opacity):
        if opacity >= 1.0:
            return self
        return Paint(self.kind, [(s[0], s[1], s[2], s[3], s[4] * opacity) for s in self.stops], self.geometry,
                     self.matrix, self.spread)

    def after(self, m):
        """the same paint in the space m maps from"""
        if self.kind == PAINT_SOLID:
            return self
        return Paint(self.kind, self.stops, self.geometry, mul(m, self.matrix), self.spread)

    def encode(self):
        if self.kind == PAINT_SOLID:
            return struct.pack("<BBHffff", PAINT_SOLID, 0, 0, *self.stops[0][1:])
        head = struct.pack("<BBH", self.kind, self.spread, len(self.stops))
        body = struct.pack("<%df" % (len(self.geometry) + 6), *self.geometry, *self.matrix)
        stops = b"".join(struct.pack("<5f", *stop) for stop in self.stops)
        return head + body + stops


class Shape:
    """a path in the space its matrix maps to the document's, its fill
    (paint, rule) and its stroke (paint, width, join, cap, miter limit,
    dashes, dash offset)"""

    def __init__(self, path, matrix, fill, rule, stroke):
        self.path, self.matrix, self.fill, self.rule, self.stroke = path, matrix, fill, rule, stroke
        self.boxes = []


class Layer:
    """drawn apart and then composited: opacity, clip lists (each a list of
    nodes whose coverage multiplies), mask (type, region, nodes), blur
    (x, y), region (x0, y0, x1, y1, document units) and its nodes"""

    def __init__(self, opacity=1.0):
        self.opacity = opacity
        self.clips = []
        self.mask = None
        self.blur = None
        self.region = None
        self.nodes = []


class Converter:
    def __init__(self, data):
        try:
            self.root = ElementTree.fromstring(data)
        except ElementTree.ParseError as error:
            raise SvgError(f"not XML: {error}") from None
        if self.local(self.root) != "svg":
            raise SvgError("the root is not <svg>")
        self.ids = {}
        self.parents = {}
        for element in self.root.iter():
            for child in element:
                self.parents[child] = element
            if element.get("id"):
                self.ids.setdefault(element.get("id"), element)
        self.unsupported = []
        self.stats = {"paths": 0, "strokes": 0, "layers": 0, "merged": 0}
        self.width = self.height = 0.0
        self.active = set()

    # ----- reading

    @staticmethod
    def local(element):
        tag = element.tag
        if not isinstance(tag, str):
            return ""
        return tag.split("}", 1)[1] if tag.startswith("{") else tag

    def note(self, what):
        if what not in self.unsupported:
            self.unsupported.append(what)

    def attributes(self, element):
        """its presentation attributes, its style attribute's over them"""
        values = {}
        for key, value in element.attrib.items():
            name = key.split("}", 1)[1] if key.startswith("{") else key
            values[name] = value.strip()
        style = values.pop("style", "")
        for declaration in style.split(";"):
            if ":" in declaration:
                name, value = declaration.split(":", 1)
                value = value.replace("!important", "").strip()
                values[name.strip()] = value
        return values

    def length(self, text, reference=None, default=0.0):
        """a length in user units (% of reference)"""
        if text is None or text == "":
            return default
        match = LENGTH_RE.match(text)
        if not match:
            if text in ("auto", "inherit", "initial"):
                return default
            raise SvgError(f"length {text!r} cannot be read")
        value, unit = float(match.group(1)), match.group(2) or ""
        if not math.isfinite(value) or abs(value) > FLOAT32_MAX:
            raise SvgError(f"length {text!r} cannot be read")
        if unit == "%":
            return value / 100.0 * (reference if reference is not None else 0.0)
        return value * UNITS[unit]

    def fraction(self, text, default):
        """a gradient's or region's number, where % is of 1"""
        if text is None or text == "":
            return default
        match = LENGTH_RE.match(text)
        if not match:
            raise SvgError(f"number {text!r} cannot be read")
        value = float(match.group(1))
        if not math.isfinite(value) or abs(value) > FLOAT32_MAX:
            raise SvgError(f"number {text!r} cannot be read")
        return value / 100.0 if match.group(2) == "%" else value * UNITS[match.group(2) or ""]

    def number(self, text, default):
        try:
            value = float(text) if text not in (None, "") else default
        except ValueError:
            match = NUMBER_RE.match(text.strip())
            value = float(match.group(0)) if match else default
        return value if math.isfinite(value) and abs(value) <= FLOAT32_MAX else default

    def color(self, text, current):
        """(r, g, b, a) in 0..1, or None for none"""
        text = text.strip()
        lowered = text.lower()
        if lowered in ("none", "transparent"):
            return None if lowered == "none" else (0.0, 0.0, 0.0, 0.0)
        if lowered == "currentcolor":
            return self.color(current, "black")
        if lowered in COLORS:
            text, lowered = "#" + COLORS[lowered], "#" + COLORS[lowered]
        if lowered.startswith("#"):
            digits = lowered[1:]
            if len(digits) in (3, 4):
                digits = "".join(c * 2 for c in digits)
            if len(digits) in (6, 8) and all(c in "0123456789abcdef" for c in digits):
                values = [int(digits[i:i + 2], 16) / 255.0 for i in range(0, len(digits), 2)]
                return tuple(values) if len(values) == 4 else (*values, 1.0)
        match = re.match(r"rgba?\(([^)]*)\)$", lowered)
        if match:
            parts = [p for p in re.split(r"[\s,/]+", match.group(1).strip()) if p]
            if len(parts) in (3, 4):
                try:
                    channels = [float(p[:-1]) / 100.0 if p.endswith("%") else float(p) / 255.0 for p in parts[:3]]
                except ValueError:
                    raise SvgError(f"colour {text!r} cannot be read") from None
                alpha = 1.0
                if len(parts) == 4:
                    try:
                        alpha = float(parts[3][:-1]) / 100.0 if parts[3].endswith("%") else float(parts[3])
                    except ValueError:
                        raise SvgError(f"colour {text!r} cannot be read") from None
                if not all(math.isfinite(v) for v in (*channels, alpha)):
                    raise SvgError(f"colour {text!r} cannot be read")
                return tuple(min(max(v, 0.0), 1.0) for v in (*channels, alpha))
        raise SvgError(f"colour {text!r} cannot be read")

    def reference(self, text):
        """the element url(#id) or #id names, or None"""
        if not text:
            return None
        match = re.match(r"\s*url\(\s*['\"]?#([^)'\"]+)['\"]?\s*\)", text) or re.match(r"\s*#(\S+)", text)
        return self.ids.get(match.group(1)) if match else None

    def href(self, element):
        text = element.get("href") or element.get(XLINK_HREF)
        return self.ids.get(text[1:]) if text and text.startswith("#") else None

    # ----- the document

    def viewbox_matrix(self, viewbox, width, height, aspect):
        """the matrix mapping a viewBox (x, y, w, h) into width by height"""
        vx, vy, vw, vh = viewbox
        if vw <= 0 or vh <= 0:
            return None
        sx, sy = width / vw, height / vh
        parts = (aspect or "xMidYMid meet").split()
        if parts and parts[0] == "defer":
            parts = parts[1:]
        align = parts[0] if parts else "xMidYMid"
        if align == "none":
            return mul(scale(sx, sy), translate(-vx, -vy))
        slice_ = len(parts) > 1 and parts[1] == "slice"
        s = max(sx, sy) if slice_ else min(sx, sy)
        tx, ty = -vx * s, -vy * s
        free_x, free_y = width - vw * s, height - vh * s
        if "xMid" in align:
            tx += free_x / 2
        elif "xMax" in align:
            tx += free_x
        if "YMid" in align:
            ty += free_y / 2
        elif "YMax" in align:
            ty += free_y
        return (s, 0.0, 0.0, s, tx, ty)

    def viewbox(self, element):
        text = element.get("viewBox")
        if not text:
            return None
        values = [float(v) for v in NUMBER_RE.findall(text)]
        return tuple(values) if len(values) == 4 else None

    def convert(self):
        attributes = self.attributes(self.root)
        box = self.viewbox(self.root)
        width_text, height_text = attributes.get("width"), attributes.get("height")
        if width_text and width_text.endswith("%"):
            width_text = None
        if height_text and height_text.endswith("%"):
            height_text = None
        self.width = self.length(width_text, default=box[2] if box else 100.0)
        self.height = self.length(height_text, default=box[3] if box else 100.0)
        if width_text is None and height_text is not None and box and box[3]:
            self.width = self.height * box[2] / box[3]
        if height_text is None and width_text is not None and box and box[2]:
            self.height = self.width * box[3] / box[2]
        if not (self.width > 0 and self.height > 0):
            raise SvgError("the document has no size")
        matrix = IDENTITY
        if box:
            matrix = self.viewbox_matrix(box, self.width, self.height, attributes.get("preserveAspectRatio"))
            if matrix is None:
                return []
        self.viewport = (box[2], box[3]) if box else (self.width, self.height)
        # (the root's own presentation attributes are inherited like any group's,
        # and its opacity, clip, mask or filter wrap the whole picture)
        style, _ = self.style_of(self.root, DEFAULTS)
        if style.get("display") == "none":
            return []
        nodes = []
        for child in self.root:
            nodes += self.element(child, matrix, style, mode="paint")
        return self.wrap(self.root, "svg", matrix, style, attributes, nodes, "paint")

    def style_of(self, element, inherited):
        attributes = self.attributes(element)
        style = {key: value for key, value in inherited.items() if key in INHERITED}
        for key, value in attributes.items():
            if key in PROPERTIES and value != "inherit":
                style[key] = value
        for key in ("opacity", "clip-path", "mask", "filter", "display"):
            style.setdefault(key, attributes.get(key, ""))
        return style, attributes

    # ----- elements

    def element(self, element, ctm, inherited, mode):
        """the nodes an element draws in ctm's space; mode "paint", or
        "clip" (inside a clip path: shapes' geometry, by clip-rule)"""
        name = self.local(element)
        if not name or name in IGNORED:
            return []
        if name in UNSUPPORTED:
            self.note(f"<{name}>")
            return []
        if name not in SHAPES and name not in CONTAINERS and name != "use":
            self.note(f"<{name}>")
            return []
        if name == "switch":
            self.note("<switch> (its first child drawn)")
        style, attributes = self.style_of(element, inherited)
        if style.get("display") == "none":
            return []
        if element in self.active:
            raise SvgError(f"<{name} id={element.get('id')!r}> refers to itself")
        self.active.add(element)
        try:
            return self._element(element, name, ctm, style, attributes, mode)
        finally:
            self.active.discard(element)

    def local_matrix(self, element, name, attributes):
        """the matrix of the element's own transform (and a use's x and y, a
        nested svg's viewport)"""
        m = parse_transform(attributes.get("transform"))
        if name == "use":
            m = mul(m, translate(self.length(attributes.get("x"), self.viewport[0]),
                                 self.length(attributes.get("y"), self.viewport[1])))
        return m

    def _element(self, element, name, ctm, style, attributes, mode):
        m = mul(ctm, self.local_matrix(element, name, attributes))
        if determinant(m) == 0:
            return []
        if name == "use":
            target = self.href(element)
            if target is None:
                return []
            target_name = self.local(target)
            inner = m
            if target_name in ("symbol", "svg"):
                inner = self.viewport_matrix(target, m, attributes)
                if inner is None:
                    return []
                children = list(target)
                content = []
                target_style, _ = self.style_of(target, style)
                if target_style.get("display") == "none":
                    return []
                for child in children:
                    content += self.element(child, inner, target_style, mode)
            else:
                content = self.element(target, inner, style, mode)
        elif name in CONTAINERS:
            if name == "svg":
                m = self.viewport_matrix(element, m, attributes)
                if m is None:
                    return []
            children = list(element)
            if name == "switch":
                children = children[:1]
            content = []
            for child in children:
                content += self.element(child, m, style, mode)
        else:
            content = self.shape(element, name, m, style, attributes, mode)
        return self.wrap(element, name, m, style, attributes, content, mode)

    def viewport_matrix(self, target, m, attributes):
        """inside a symbol or nested svg used at m (a use's width and height over the target's)"""
        target_attributes = self.attributes(target)
        width = self.length(attributes.get("width") or target_attributes.get("width"), self.viewport[0], None)
        height = self.length(attributes.get("height") or target_attributes.get("height"), self.viewport[1], None)
        x = y = 0.0
        if self.local(target) == "svg" and target is not self.root:
            x = self.length(target_attributes.get("x"), self.viewport[0])
            y = self.length(target_attributes.get("y"), self.viewport[1])
        box = self.viewbox(target)
        if box:
            width = box[2] if width is None else width
            height = box[3] if height is None else height
            if width <= 0 or height <= 0:
                return None
            v = self.viewbox_matrix(box, width, height, target_attributes.get("preserveAspectRatio"))
            if v is None:
                return None
            if target_attributes.get("overflow", "hidden") not in ("visible", "auto") and \
                    not self.inside(target, box):
                self.note("a symbol's or inner svg's viewport clip (not applied)")
            return mul(m, mul(translate(x, y), v))
        return mul(m, translate(x, y))

    # ----- shapes

    def geometry(self, element, name, attributes):
        """the shape's path in its own user space"""
        vw, vh = self.viewport
        diagonal = math.sqrt((vw * vw + vh * vh) / 2)
        if name == "path":
            return parse_path(attributes.get("d", ""))
        if name == "rect":
            x, y = self.length(attributes.get("x"), vw), self.length(attributes.get("y"), vh)
            w, h = self.length(attributes.get("width"), vw), self.length(attributes.get("height"), vh)
            if w <= 0 or h <= 0:
                return []
            rx_text, ry_text = attributes.get("rx"), attributes.get("ry")
            rx = self.length(rx_text, vw) if rx_text not in (None, "", "auto") else None
            ry = self.length(ry_text, vh) if ry_text not in (None, "", "auto") else None
            if rx is None and ry is None:
                rx = ry = 0.0
            elif rx is None:
                rx = ry
            elif ry is None:
                ry = rx
            rx, ry = min(max(rx, 0.0), w / 2), min(max(ry, 0.0), h / 2)
            if rx <= 0 or ry <= 0:
                return [(CMD_MOVE, (x, y)), (CMD_LINE, (x + w, y)), (CMD_LINE, (x + w, y + h)),
                        (CMD_LINE, (x, y + h)), (CMD_CLOSE, ())]
            k = 0.5522847498307936
            kx, ky = rx * k, ry * k
            return [(CMD_MOVE, (x + rx, y)), (CMD_LINE, (x + w - rx, y)),
                    (CMD_CUBIC, (x + w - rx + kx, y, x + w, y + ry - ky, x + w, y + ry)),
                    (CMD_LINE, (x + w, y + h - ry)),
                    (CMD_CUBIC, (x + w, y + h - ry + ky, x + w - rx + kx, y + h, x + w - rx, y + h)),
                    (CMD_LINE, (x + rx, y + h)),
                    (CMD_CUBIC, (x + rx - kx, y + h, x, y + h - ry + ky, x, y + h - ry)),
                    (CMD_LINE, (x, y + ry)),
                    (CMD_CUBIC, (x, y + ry - ky, x + rx - kx, y, x + rx, y)), (CMD_CLOSE, ())]
        if name in ("circle", "ellipse"):
            cx, cy = self.length(attributes.get("cx"), vw), self.length(attributes.get("cy"), vh)
            if name == "circle":
                rx = ry = self.length(attributes.get("r"), diagonal)
            else:
                rx_text, ry_text = attributes.get("rx"), attributes.get("ry")
                rx = self.length(rx_text, vw) if rx_text not in (None, "", "auto") else None
                ry = self.length(ry_text, vh) if ry_text not in (None, "", "auto") else None
                rx = ry if rx is None else rx
                ry = rx if ry is None else ry
                if rx is None:
                    return []
            if rx <= 0 or ry <= 0:
                return []
            k = 0.5522847498307936
            kx, ky = rx * k, ry * k
            return [(CMD_MOVE, (cx + rx, cy)),
                    (CMD_CUBIC, (cx + rx, cy + ky, cx + kx, cy + ry, cx, cy + ry)),
                    (CMD_CUBIC, (cx - kx, cy + ry, cx - rx, cy + ky, cx - rx, cy)),
                    (CMD_CUBIC, (cx - rx, cy - ky, cx - kx, cy - ry, cx, cy - ry)),
                    (CMD_CUBIC, (cx + kx, cy - ry, cx + rx, cy - ky, cx + rx, cy)), (CMD_CLOSE, ())]
        if name == "line":
            return [(CMD_MOVE, (self.length(attributes.get("x1"), vw), self.length(attributes.get("y1"), vh))),
                    (CMD_LINE, (self.length(attributes.get("x2"), vw), self.length(attributes.get("y2"), vh)))]
        if name in ("polyline", "polygon"):
            values = [float(v) for v in NUMBER_RE.findall(attributes.get("points", ""))]
            points = [(values[i], values[i + 1]) for i in range(0, len(values) - 1, 2)]
            if len(points) < 2:
                return []
            path = [(CMD_MOVE, points[0])] + [(CMD_LINE, p) for p in points[1:]]
            if name == "polygon":
                path.append((CMD_CLOSE, ()))
            return path
        return []

    def paint(self, text, opacity, style, box, user, ctm):
        """a fill or stroke paint (in the shape's user space), or None"""
        if not text:
            return None
        text = text.strip()
        if text.startswith("url("):
            target = self.reference(text)
            fallback = text[text.index(")") + 1:].strip()
            if target is None or self.local(target) not in ("linearGradient", "radialGradient"):
                if target is not None:
                    self.note(f"<{self.local(target)}> as a paint")
                if fallback:
                    return self.paint(fallback, opacity, style, box, user, ctm)
                return None
            return self.gradient(target, opacity, box, ctm)
        rgba = self.color(text, style.get("color", "black"))
        if rgba is None:
            return None
        alpha = rgba[3] * opacity
        return Paint(PAINT_SOLID, [(0.0, rgba[0], rgba[1], rgba[2], alpha)])

    def gradient_chain(self, element):
        chain = []
        seen = set()
        while element is not None and element not in seen and self.local(element) in ("linearGradient",
                                                                                       "radialGradient"):
            seen.add(element)
            chain.append(element)
            element = self.href(element)
        return chain

    def gradient(self, element, opacity, box, ctm):
        chain = self.gradient_chain(element)

        def attribute(name, default=None):
            for link in chain:
                value = self.attributes(link).get(name)
                if value not in (None, ""):
                    return value
            return default

        stops = []
        for link in chain:
            found = [child for child in link if self.local(child) == "stop"]
            if found:
                last = 0.0
                for stop in found:
                    style, attributes = self.style_of(stop, DEFAULTS)
                    offset = min(max(self.fraction(attributes.get("offset"), 0.0), 0.0), 1.0)
                    offset = max(offset, last)
                    last = offset
                    rgba = self.color(attributes.get("stop-color", style.get("stop-color", "black")) or "black",
                                      style.get("color", "black")) or (0.0, 0.0, 0.0, 0.0)
                    alpha = rgba[3] * min(max(self.number(attributes.get("stop-opacity",
                                                                         style.get("stop-opacity")), 1.0), 0.0), 1.0)
                    stops.append((offset, rgba[0], rgba[1], rgba[2], alpha * opacity))
                break
        if not stops:
            return None
        if len(stops) > MAX_STOPS:
            self.note(f"a gradient of {len(stops)} stops (the first {MAX_STOPS} kept)")
            stops = stops[:MAX_STOPS]
        if len(stops) == 1:
            return Paint(PAINT_SOLID, [stops[0]])
        units = attribute("gradientUnits", "objectBoundingBox")
        matrix = parse_transform(attribute("gradientTransform"))
        spread = SPREADS.get(attribute("spreadMethod", "pad"), 0)
        kind = self.local(chain[0])
        if units == "objectBoundingBox":
            if box is None or box[2] - box[0] <= 0 or box[3] - box[1] <= 0:
                return None
            matrix = mul((box[2] - box[0], 0.0, 0.0, box[3] - box[1], box[0], box[1]), matrix)

            def read(name, default, reference):
                return self.fraction(attribute(name), default)
        else:
            def read(name, default, reference):
                value = attribute(name)
                if value is None:
                    return default * reference
                return self.length(value, reference)
        vw, vh = self.viewport
        diagonal = math.sqrt((vw * vw + vh * vh) / 2)
        if kind == "linearGradient":
            geometry = (read("x1", 0.0, vw), read("y1", 0.0, vh), read("x2", 1.0, vw), read("y2", 0.0, vh))
            return Paint(PAINT_LINEAR, stops, geometry, matrix, spread)
        cx, cy, r = read("cx", 0.5, vw), read("cy", 0.5, vh), read("r", 0.5, diagonal)
        fx = read("fx", 0.5, vw) if attribute("fx") is not None else cx
        fy = read("fy", 0.5, vh) if attribute("fy") is not None else cy
        fr = read("fr", 0.0, diagonal)
        if r <= 0:
            return Paint(PAINT_SOLID, [stops[-1]])
        return Paint(PAINT_RADIAL, stops, (cx, cy, r, fx, fy, fr), matrix, spread)

    def shape(self, element, name, m, style, attributes, mode):
        path = self.geometry(element, name, attributes)
        if not any(command != CMD_MOVE for command, _ in path):
            return []
        if style.get("visibility") in ("hidden", "collapse"):
            return []
        box = path_bbox(path)
        if mode == "clip":
            rule = 1 if style.get("clip-rule") == "evenodd" else 0
            white = Paint(PAINT_SOLID, [(0.0, 1.0, 1.0, 1.0, 1.0)])
            shape = Shape(path_transform(path, m), IDENTITY, white, rule, None)
            return [shape]
        fill_opacity = min(max(self.number(style.get("fill-opacity"), 1.0), 0.0), 1.0)
        stroke_opacity = min(max(self.number(style.get("stroke-opacity"), 1.0), 0.0), 1.0)
        fill = None
        if name not in ("line", "polyline") or True:
            fill = self.paint(style.get("fill"), fill_opacity, style, box, None, m)
        if name == "line":
            fill = None
        stroke = None
        stroke_paint = self.paint(style.get("stroke"), stroke_opacity, style, box, None, m)
        if stroke_paint is not None:
            width = self.length(style.get("stroke-width"), math.sqrt((self.viewport[0] ** 2 +
                                                                      self.viewport[1] ** 2) / 2), 1.0)
            if width > 0:
                dashes = []
                dash_text = style.get("stroke-dasharray", "none")
                if dash_text and dash_text != "none":
                    dashes = [self.length(v, self.viewport[0]) for v in re.split(r"[\s,]+", dash_text.strip()) if v]
                    if any(d < 0 for d in dashes) or sum(dashes) <= 0:
                        dashes = []
                    elif len(dashes) % 2:
                        dashes = dashes * 2
                    if len(dashes) > MAX_DASHES:
                        self.note(f"a stroke of {len(dashes)} dashes (the first {MAX_DASHES} kept)")
                        dashes = dashes[:MAX_DASHES]
                stroke = (stroke_paint, width, JOINS.get(style.get("stroke-linejoin"), 0),
                          CAPS.get(style.get("stroke-linecap"), 0),
                          max(1.0, self.number(style.get("stroke-miterlimit"), 4.0)), dashes,
                          self.length(style.get("stroke-dashoffset"), self.viewport[0]))
        if style.get("paint-order", "normal") not in ("normal", "fill", "fill stroke", "fill stroke markers",
                                                       "fill markers stroke", "markers", "markers fill"):
            self.note(f"paint-order {style.get('paint-order')}")
        if fill is None and stroke is None:
            return []
        if attributes.get("marker-start") or attributes.get("marker-mid") or attributes.get("marker-end") \
                or style.get("marker"):
            self.note("markers")
        rule = 1 if style.get("fill-rule") == "evenodd" else 0
        if stroke is None:
            # (fills alone: the path in the document's space, the paint mapped)
            return [Shape(path_transform(path, m), IDENTITY, fill.after(m), rule, None)]
        return [Shape(path, m, fill, rule, stroke)]

    # ----- groups, clips, masks, filters

    def element_bbox(self, element, inherited, depth=0):
        """the element's box in its own user space (after its transform)"""
        name = self.local(element)
        if depth > 64 or name in IGNORED or name in UNSUPPORTED or not name:
            return None
        style, attributes = self.style_of(element, inherited)
        if style.get("display") == "none":
            return None
        if name in SHAPES:
            return path_bbox(self.geometry(element, name, attributes))
        box = None
        if name == "use":
            target = self.href(element)
            if target is None:
                return None
            offset = translate(self.length(attributes.get("x"), self.viewport[0]),
                               self.length(attributes.get("y"), self.viewport[1]))
            if self.local(target) in ("symbol", "svg"):
                inner = self.viewport_matrix(target, IDENTITY, attributes) or IDENTITY
                for child in target:
                    child_box = self.element_bbox(child, style, depth + 1)
                    child_m = parse_transform(self.attributes(child).get("transform")) \
                        if self.local(child) != "use" else parse_transform(self.attributes(child).get("transform"))
                    box = bbox_union(box, bbox_transform(child_box, mul(offset, mul(inner, child_m))))
                return box
            target_box = self.element_bbox(target, style, depth + 1)
            return bbox_transform(target_box, mul(offset, parse_transform(self.attributes(target).get("transform"))))
        for child in element:
            child_box = self.element_bbox(child, style, depth + 1)
            box = bbox_union(box, bbox_transform(child_box, parse_transform(self.attributes(child).get("transform"))))
        return box

    def inside(self, target, viewbox):
        """whether a symbol's or inner svg's content lies within its viewBox
        (x, y, width, height), so that its viewport's clip cuts nothing;
        strokes, which its box leaves out, count as reaching outside"""
        for element in target.iter():
            if self.local(element) in UNSUPPORTED or "stroke" in self.attributes(element) or \
                    "stroke:" in self.attributes(element).get("style", "").replace(" ", ""):
                return False
        box = None
        for child in target:
            box = bbox_union(box, bbox_transform(self.element_bbox(child, {}),
                                                 parse_transform(self.attributes(child).get("transform"))))
        x, y, w, h = viewbox
        return box is None or (box[0] >= x - TOUCH and box[1] >= y - TOUCH and box[2] <= x + w + TOUCH and
                               box[3] <= y + h + TOUCH)

    def region(self, element, units_name, default_units, box, m, defaults=(-0.1, -0.1, 1.2, 1.2)):
        """a clip, mask or filter region in the document's space (x0, y0, x1, y1), or None (unbounded)"""
        attributes = self.attributes(element)
        units = attributes.get(units_name, default_units)
        if units == "objectBoundingBox":
            if box is None:
                return None
            bw, bh = box[2] - box[0], box[3] - box[1]
            x = box[0] + self.fraction(attributes.get("x"), defaults[0]) * bw
            y = box[1] + self.fraction(attributes.get("y"), defaults[1]) * bh
            w = self.fraction(attributes.get("width"), defaults[2]) * bw
            h = self.fraction(attributes.get("height"), defaults[3]) * bh
        else:
            vw, vh = self.viewport
            x = self.length(attributes.get("x"), vw, defaults[0] * vw)
            y = self.length(attributes.get("y"), vh, defaults[1] * vh)
            w = self.length(attributes.get("width"), vw, defaults[2] * vw)
            h = self.length(attributes.get("height"), vh, defaults[3] * vh)
        if w <= 0 or h <= 0:
            return (0.0, 0.0, 0.0, 0.0)
        return bbox_transform((x, y, x + w, y + h), m)

    def wrap(self, element, name, m, style, attributes, content, mode):
        """the element's content, on a layer if it has a clip path, a mask, a
        filter or (a group) an opacity"""
        opacity = min(max(self.number(style.get("opacity"), 1.0), 0.0), 1.0)
        clipper = self.reference(style.get("clip-path"))
        masker = self.reference(style.get("mask")) if mode == "paint" else None
        filter_ = self.reference(style.get("filter")) if mode == "paint" else None
        if style.get("clip-path") and style.get("clip-path") != "none" and clipper is None:
            self.note(f"clip-path {style.get('clip-path')} (no such clipPath)")
        if clipper is not None and self.local(clipper) != "clipPath":
            clipper = None
        if masker is not None and self.local(masker) != "mask":
            masker = None
        if filter_ is not None and self.local(filter_) != "filter":
            filter_ = None
        if style.get("mask") not in (None, "", "none") and masker is None and mode == "paint":
            return []
        if style.get("filter") not in (None, "", "none") and filter_ is None and mode == "paint":
            return []
        if mode == "clip":
            opacity = 1.0
        if opacity <= 0.0 and mode == "paint":
            return []
        shape_opacity = name in SHAPES and opacity < 1.0
        if shape_opacity and len(content) == 1 and content[0].stroke is None and \
                clipper is None and masker is None and filter_ is None:
            # (a shape of one paint: the opacity folded into it)
            content[0].fill = content[0].fill.times(opacity)
            return content
        if shape_opacity and len(content) == 1 and content[0].fill is None and \
                clipper is None and masker is None and filter_ is None:
            stroke = content[0].stroke
            content[0].stroke = (stroke[0].times(opacity),) + stroke[1:]
            return content
        if clipper is None and masker is None and filter_ is None and opacity >= 1.0:
            return content
        if not content:
            return []
        layer = Layer(opacity)
        layer.nodes = content
        box = None
        if (clipper is not None or masker is not None or filter_ is not None):
            box = self.element_bbox_in(element, name, attributes, style)
        if filter_ is not None:
            blur = self.filter_blur(filter_)
            if blur is None:
                # (a filter only the bake draws)
                return content
            region = self.region(filter_, "filterUnits", "objectBoundingBox", box, m)
            sx, sy = matrix_scales(m)
            layer.blur = (blur[0] * sx, blur[1] * sy)
            layer.region = region
        if clipper is not None:
            clip_nodes = self.clip_nodes(clipper, m, box)
            if clip_nodes is None:
                return []
            layer.clips += clip_nodes
        if masker is not None:
            mask = self.mask_nodes(masker, m, box, style)
            if mask is None:
                return []
            layer.mask = mask
        self.stats["layers"] += 1
        return [layer]

    def element_bbox_in(self, element, name, attributes, style):
        """the element's box in its user space (the space its transform maps to)"""
        if name == "use":
            # (x and y are part of the use's user space here)
            target = self.href(element)
            if target is None:
                return None
            inner = translate(self.length(attributes.get("x"), self.viewport[0]),
                              self.length(attributes.get("y"), self.viewport[1]))
            if self.local(target) in ("symbol", "svg"):
                inner = self.viewport_matrix(target, inner, attributes) or inner
                box = None
                for child in target:
                    box = bbox_union(box, bbox_transform(self.element_bbox(child, style),
                                                         parse_transform(self.attributes(child).get("transform"))))
                box = bbox_transform(box, inner)
                return bbox_transform(box, IDENTITY) if box else None
            target_box = self.element_bbox(target, style)
            box = bbox_transform(target_box, mul(inner, parse_transform(self.attributes(target).get("transform"))))
            # (the use's own x, y were folded into m by local_matrix, so take them back out)
            return bbox_transform(box, translate(-inner[4], -inner[5]))
        return self.element_bbox(element, style)

    def filter_blur(self, element):
        """(std x, std y) of a filter that is one Gaussian blur of the
        source graphic, else None (needs_bake)"""
        primitives = [child for child in element if self.local(child) not in ("", "title", "desc")]
        if len(primitives) == 1 and self.local(primitives[0]) == "feGaussianBlur":
            primitive = self.attributes(primitives[0])
            if primitive.get("in", "SourceGraphic") in ("SourceGraphic", "") and \
                    primitive.get("edgeMode", "none") == "none" and \
                    self.attributes(element).get("primitiveUnits", "userSpaceOnUse") == "userSpaceOnUse":
                values = [float(v) for v in NUMBER_RE.findall(primitive.get("stdDeviation", "0"))]
                if not values or any(v < 0 for v in values):
                    return (0.0, 0.0)
                return (values[0], values[1] if len(values) > 1 else values[0])
        kinds = " ".join(self.local(p) for p in primitives) or "an empty filter"
        self.note(f"filter ({kinds})")
        return None

    def clip_nodes(self, clipper, m, box):
        """the clip lists of a clip path applied in m's space: [nodes, ...]"""
        attributes = self.attributes(clipper)
        inner = mul(m, parse_transform(attributes.get("transform")))
        if attributes.get("clipPathUnits") == "objectBoundingBox":
            if box is None or box[2] <= box[0] or box[3] <= box[1]:
                return None
            inner = mul(inner, (box[2] - box[0], 0.0, 0.0, box[3] - box[1], box[0], box[1]))
        if clipper in self.active:
            raise SvgError("a clip path refers to itself")
        self.active.add(clipper)
        try:
            style = dict(DEFAULTS)
            nodes = []
            for child in clipper:
                child_name = self.local(child)
                if child_name not in SHAPES and child_name != "use":
                    if child_name and child_name not in IGNORED:
                        self.note(f"<{child_name}> in a clip path")
                    continue
                nodes += self.element(child, inner, style, mode="clip")
            lists = [nodes]
            # (a clip path's own clip path: its coverage multiplies too)
            outer = self.reference(attributes.get("clip-path"))
            if outer is not None and self.local(outer) == "clipPath":
                more = self.clip_nodes(outer, m, box)
                if more is None:
                    return None
                lists += more
            return lists
        finally:
            self.active.discard(clipper)

    def mask_nodes(self, masker, m, box, style):
        """(type, region, nodes) of a mask applied in m's space"""
        attributes = self.attributes(masker)
        region = self.region(masker, "maskUnits", "objectBoundingBox", box, m)
        inner = m
        if attributes.get("maskContentUnits") == "objectBoundingBox":
            if box is None or box[2] <= box[0] or box[3] <= box[1]:
                return None
            inner = mul(m, (box[2] - box[0], 0.0, 0.0, box[3] - box[1], box[0], box[1]))
        if attributes.get("mask"):
            self.note("a mask's own mask")
        if masker in self.active:
            raise SvgError("a mask refers to itself")
        self.active.add(masker)
        try:
            nodes = []
            mask_style = dict(DEFAULTS)
            mask_style.update({k: v for k, v in self.attributes(masker).items() if k in INHERITED})
            for child in masker:
                nodes += self.element(child, inner, mask_style, mode="paint")
        finally:
            self.active.discard(masker)
        kind = 1 if attributes.get("mask-type", style.get("mask-type", "luminance")) == "alpha" else 0
        return (kind, region, nodes)


# ---------- merging abutting fills of one paint

def _touching(a, b):
    return a[0] <= b[2] + TOUCH and b[0] <= a[2] + TOUCH and a[1] <= b[3] + TOUCH and b[1] <= a[3] + TOUCH


def _overlapping(a, b):
    return min(a[2], b[2]) - max(a[0], b[0]) > TOUCH and min(a[3], b[3]) - max(a[1], b[1]) > TOUCH


def merge(nodes, stats):
    """consecutive fills of one paint that touch become one compound path:
    shapes that only abut always (their areas are apart, so drawing them as
    one changes nothing but the seam between them); shapes whose boxes
    overlap only when the paint is opaque, the rule non-zero and every
    subpath turns the same way (then the compound path covers exactly
    their union)"""
    out = []
    for node in nodes:
        if isinstance(node, Layer):
            node.nodes = merge(node.nodes, stats)
            node.clips = [merge(clip, stats) for clip in node.clips]
            if node.mask:
                node.mask = (node.mask[0], node.mask[1], merge(node.mask[2], stats))
            out.append(node)
            continue
        box = path_bbox(node.path)
        node.boxes = [box] if box else []
        previous = out[-1] if out else None
        if (previous is not None and isinstance(previous, Shape) and previous.stroke is None and node.stroke is None
                and is_identity(previous.matrix) and is_identity(node.matrix) and previous.rule == node.rule
                and box is not None and previous.boxes and previous.fill.encode() == node.fill.encode()
                and any(_touching(box, other) for other in previous.boxes)):
            overlaps = any(_overlapping(box, other) for other in previous.boxes)
            safe = not overlaps
            if overlaps and node.rule == 0 and node.fill.opaque():
                areas = [a for a in subpath_areas(previous.path) + subpath_areas(node.path) if abs(a) > 1e-9]
                safe = bool(areas) and (all(a > 0 for a in areas) or all(a < 0 for a in areas))
            if safe:
                previous.path = previous.path + node.path
                previous.boxes.append(box)
                stats["merged"] += 1
                continue
        out.append(node)
    return out


# ---------- writing

def encode_path(path, matrix):
    commands = bytes(command for command, _ in path)
    coords = [v for _, c in path for v in c]
    padded = commands + b"\0" * (-len(commands) % 4)
    return struct.pack("<II6f", len(commands), len(coords), *matrix) + padded + struct.pack("<%df" % len(coords),
                                                                                            *coords)


class Writer:
    def __init__(self):
        self.out = bytearray()
        self.count = 0

    def record(self, op, a=0, b=0, payload=b""):
        if len(payload) % 4:
            payload += b"\0" * (-len(payload) % 4)
        self.out += RECORD.pack(op, a, b, len(payload)) + payload
        self.count += 1

    def nodes(self, nodes, depth, stats):
        for node in nodes:
            if isinstance(node, Layer):
                if depth >= MAX_DEPTH:
                    raise SvgError(f"layers nest deeper than {MAX_DEPTH}")
                flags = (LAYER_CLIP if node.clips else 0) | (LAYER_MASK if node.mask else 0) | \
                    (LAYER_BLUR if node.blur else 0) | (LAYER_REGION if node.region else 0)
                blur = node.blur or (0.0, 0.0)
                region = node.region or (0.0, 0.0, 0.0, 0.0)
                self.record(OP_LAYER, 0, 0, struct.pack("<fI2f4f", node.opacity, flags, *blur, *region))
                for clip in node.clips:
                    self.record(OP_CLIP)
                    self.nodes(clip, depth + 1, stats)
                    self.record(OP_END)
                if node.mask:
                    kind, mask_region, mask_nodes = node.mask
                    bounded = mask_region is not None
                    self.record(OP_MASK, kind, 1 if bounded else 0,
                                struct.pack("<4f", *(mask_region or (0.0, 0.0, 0.0, 0.0))))
                    self.nodes(mask_nodes, depth + 1, stats)
                    self.record(OP_END)
                self.nodes(node.nodes, depth + 1, stats)
                self.record(OP_END)
                continue
            self.record(OP_PATH, 0, 0, encode_path(node.path, node.matrix))
            stats["paths"] += 1
            if node.fill is not None:
                self.record(OP_FILL, node.rule, 0, node.fill.encode())
            if node.stroke is not None:
                paint, width, join, cap, miter, dashes, offset = node.stroke
                payload = struct.pack("<ffIf", width, miter, len(dashes), offset) + \
                    struct.pack("<%df" % len(dashes), *dashes) + paint.encode()
                self.record(OP_STROKE, join, cap, payload)
                stats["strokes"] += 1


def convert(data):
    """(gvp bytes, report): the report's needs_bake, unsupported (features
    only the bake draws) and counts"""
    converter = Converter(data)
    nodes = converter.convert()
    stats = converter.stats
    nodes = merge(nodes, stats)
    report = {"needs_bake": bool(converter.unsupported), "unsupported": list(converter.unsupported),
              "width": converter.width, "height": converter.height}
    writer = Writer()
    if not report["needs_bake"]:
        writer.nodes(nodes, 0, stats)
    report.update(stats)
    report["records"] = writer.count
    header = HEADER.pack(MAGIC, VERSION, HEADER.size, converter.width, converter.height, writer.count,
                         FLAG_NEEDS_BAKE if report["needs_bake"] else 0, len(writer.out), 0)
    return header + bytes(writer.out), report


def main(argv):
    if len(argv) == 4 and argv[1] == "--tree":
        source, target = Path(argv[2]), Path(argv[3])
        total_in = total_out = baked = 0
        for svg in sorted(source.rglob("*.svg")):
            data = svg.read_bytes()
            try:
                gvp, report = convert(data)
            except SvgError as error:
                print(f"{svg}: {error}", file=sys.stderr)
                return 1
            out = target / svg.relative_to(source).with_suffix(".gvp")
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_bytes(gvp)
            total_in += len(data)
            total_out += len(gvp)
            if report["needs_bake"]:
                baked += 1
                print(f"{svg.relative_to(source)}: needs_bake: {'; '.join(report['unsupported'])}")
        print(f"svg {total_in} bytes, gvp {total_out} bytes, needs_bake {baked}")
        return 0
    if len(argv) != 3:
        print(__doc__.strip().split("\n\n")[-2], file=sys.stderr)
        return 2
    try:
        gvp, report = convert(Path(argv[1]).read_bytes())
    except SvgError as error:
        print(f"{argv[1]}: {error}", file=sys.stderr)
        return 1
    Path(argv[2]).write_bytes(gvp)
    print(" ".join(f"{key}={value}" for key, value in report.items()))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
