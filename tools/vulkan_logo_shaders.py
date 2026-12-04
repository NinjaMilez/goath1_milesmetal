#!/usr/bin/env python3
"""Build the SPIR-V embedded by Vulkan's live main-menu logo (xgpu_vulkan_logo.c).

Run with glslangValidator on PATH, or use the clone's checked compiler:
    python tools/vulkan_logo_shaders.py --compiler ../bin/glslang.exe

--check compares generated output without writing it.
"""

from __future__ import annotations

import argparse
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent.parent
OUTPUT_C = ROOT / "port/linux/vulkan/xgpu_vulkan_logo_shaders.c"
OUTPUT_H = ROOT / "port/linux/vulkan/xgpu_vulkan_logo_shaders.h"

VERTEX = r'''#version 450
// one triangle over the whole output image
void main() {
    vec2 p = vec2(float((gl_VertexIndex & 1) << 2) - 1.0,
                  float((gl_VertexIndex & 2) << 1) - 1.0);
    gl_Position = vec4(p, 0.0, 1.0);
}
'''

FRAGMENT = r'''#version 450
// The live main-menu logo (phase B, game form of logo_live.frag; same maths).
// Renders the whole 3840x1536 logo canvas into the output image (any size):
// uv is the output pixel's centre over the canvas, row 0 at the top.
// Maps (file logo_live.bin, LOGO-LIVE-FORMAT):
//   0 lettersMap  RGBA8 UNORM: premultiplied rgb P0, a = letters' alpha aT;
//                 covers only pc.rect (canvas uv), zero outside
//   1 coeffs      RGBA8 array, layers A1..AN then B1..BN, rgb used: the
//                 file's signed bytes plus 128 (the host flips their top bit),
//                 each layer times its scale (pc.scaleA / pc.scaleB); same rect
//   2 shadowMap   a byte, read as alpha (the core's COVERAGE format), whole
//                 canvas (1/8 res), zero outside
//   3 tubeMap     RGBA8 UNORM, whole canvas: straight line colour, line alpha
//   4 aoMap       a byte, read as alpha, whole canvas: contact darkening
//                 (LGLV 1), or the grain weight per pixel (LGLV 2: p2.z = 1;
//                 the under-stack's darkening is then baked in tubeMap)
//   5 glowMap     RGBA8 UNORM, whole canvas: straight glow colour, base opacity
//                 (LGLV 1); LGLV 2: the letters' edge map over the letters
//                 rect, r = how much the letters' Multiply layers darken what
//                 is under them (out += r * (underP - underA)), g = the
//                 letters' own shape, which hides their drop shadow
// Output: straight (not premultiplied) RGBA, the way the menu PNGs are drawn.
layout(location=0) out vec4 outColor;
layout(set=0,binding=0) uniform sampler2D lettersMap;
layout(set=0,binding=1) uniform sampler2DArray coeffs;
layout(set=0,binding=2) uniform sampler2D shadowMap;
layout(set=0,binding=3) uniform sampler2D tubeMap;
layout(set=0,binding=4) uniform sampler2D aoMap;
layout(set=0,binding=5) uniform sampler2D glowMap;
layout(push_constant) uniform Params {
    vec4 p0;     // d (rad, counter-clockwise on screen), sd, op, shadow length (canvas px)
    vec4 p1;     // gain rgb, phi0 (rad, atan2(dy, dx) of the OG offset, y down)
    vec4 rect;   // letters maps' extent in canvas uv: u0, v0, u1, v1
    vec4 scaleA; // A1..A4 scales
    vec4 scaleB; // B1..B4 scales
    vec4 size;   // output width, height, canvas width, unused
    uvec4 p2;    // frame, N (<= 4), grain-weight mode (LGLV 2), unused
} pc;

uvec3 pcg3d(uvec3 v) {
    v = v * 1664525u + 1013904223u;
    v.x += v.y*v.z; v.y += v.z*v.x; v.z += v.x*v.y;
    v ^= v >> 16u;
    v.x += v.y*v.z; v.y += v.z*v.x; v.z += v.x*v.y;
    return v;
}
float gaussian(ivec2 pixel, uint frame) {
    uvec3 h = pcg3d(uvec3(pixel, frame));
    float u1 = max(float(h.x) * (1.0 / 4294967296.0), 1.0 / 4294967296.0);
    float u2 = float(h.y) * (1.0 / 4294967296.0);
    return sqrt(-2.0 * log(u1)) * cos(6.283185307179586 * u2);
}
float shadowTexel(ivec2 p, ivec2 size) {
    if (any(lessThan(p, ivec2(0))) || any(greaterThanEqual(p, size))) return 0.0;
    return texelFetch(shadowMap, p, 0).a;
}
float sampleShadow(vec2 p) {
    ivec2 size = textureSize(shadowMap, 0);
    vec2 q = p - vec2(0.5);
    ivec2 i = ivec2(floor(q)); vec2 f = fract(q);
    float a = mix(shadowTexel(i, size), shadowTexel(i+ivec2(1,0), size), f.x);
    float b = mix(shadowTexel(i+ivec2(0,1), size), shadowTexel(i+ivec2(1,1), size), f.x);
    return mix(a, b, f.y);
}
void main() {
    float d = pc.p0.x, sd = pc.p0.y, op = pc.p0.z, lengthPx = pc.p0.w;
    vec3 gain = pc.p1.xyz; float phi0 = pc.p1.w;
    ivec2 px = ivec2(gl_FragCoord.xy);
    vec2 uv = gl_FragCoord.xy / pc.size.xy;
    float r = sd * gaussian(px, pc.p2.x);
    // lines (noise only)
    vec4 tube = texture(tubeMap, uv);
    float la = tube.a;
    float aoW = texture(aoMap, uv).a;
    bool weighted = pc.p2.z != 0u;
    vec3 lineStraight = min(min(tube.rgb * (1.0 + r * (weighted ? aoW : 1.0)), vec3(1.0)) * gain, vec3(1.0));
    vec3 lineP = lineStraight * la * (weighted ? 1.0 : 1.0-aoW);
    vec2 luv = (uv - pc.rect.xy) / (pc.rect.zw - pc.rect.xy);
    bool inRect = all(greaterThanEqual(luv, vec2(0.0))) && all(lessThanEqual(luv, vec2(1.0)));
    vec4 glow = weighted ? vec4(0.0) : texture(glowMap, uv);
    vec4 edge = (weighted && inRect) ? texture(glowMap, luv) : vec4(0.0);
    float ga = clamp(glow.a * (1.0+r), 0.0, 1.0);
    vec3 glowP = glow.rgb * ga;
    vec3 linesP = lineP + glowP * (1.0-la);
    float linesA = la + ga * (1.0-la);
    // cast shadow, offset turned by d
    ivec2 sz = textureSize(shadowMap, 0);
    vec2 p = uv * vec2(sz);
    vec2 off = lengthPx * (float(sz.x) / pc.size.z) * vec2(cos(phi0-d), sin(phi0-d));
    float S = op * sampleShadow(p-off) * (1.0 - edge.g);
    vec3 underP = linesP * (1.0-S);
    float underA = linesA + S * (1.0-linesA);
    // letters (bevels lit from d)
    vec3 P = vec3(0.0); float aT = 0.0;
    if (inRect) {
        vec4 L = texture(lettersMap, luv);
        P = L.rgb; aT = L.a;
        uint N = min(pc.p2.y, 4u);
        for (uint k=1u; k<=N; ++k) {
            vec3 a = (texture(coeffs, vec3(luv, float(k-1u))).rgb * 255.0 - 128.0) / 127.0;
            vec3 b = (texture(coeffs, vec3(luv, float(N+k-1u))).rgb * 255.0 - 128.0) / 127.0;
            P += a * (pc.scaleA[k-1u] * (cos(float(k)*d)-1.0)) + b * (pc.scaleB[k-1u] * sin(float(k)*d));
        }
    }
    float oa = clamp(aT + underA*(1.0-aT), 0.0, 1.0);
    vec3 outP = clamp(P + underP*(1.0-aT) + edge.r*(underP - vec3(underA)), vec3(0.0), vec3(oa));
    outColor = vec4(oa > 0.0 ? outP / oa : vec3(0.0), oa);
}
'''

PROGRAMS = (("vertex", "vert", VERTEX), ("fragment", "frag", FRAGMENT))


def compile_program(compiler: str, name: str, stage: str, source: str) -> list[int]:
    # Keep the compiler's transient files under the checkout.  This also
    # works for Windows sandboxes whose user TEMP is deliberately unreadable.
    with tempfile.TemporaryDirectory(dir=ROOT / "tools") as directory:
        source_path = Path(directory) / f"{name}.{stage}"
        output_path = Path(directory) / f"{name}.spv"
        source_path.write_text(source, newline="\n")
        subprocess.run([compiler, "-V", "-S", stage, "-o", str(output_path), str(source_path)], check=True,
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        data = output_path.read_bytes()
    if len(data) % 4:
        raise ValueError(f"{name}: SPIR-V is not words")
    return list(struct.unpack("<%dI" % (len(data) // 4), data))


def render(words: dict[str, list[int]]) -> tuple[str, str]:
    header = '''/* Generated by tools/vulkan_logo_shaders.py; do not edit. */

#ifndef XGPU_VULKAN_LOGO_SHADERS_H
#define XGPU_VULKAN_LOGO_SHADERS_H

#include <stddef.h>
#include <stdint.h>

struct xgpu_vulkan_logo_module { const uint32_t *words; size_t count; };

extern const struct xgpu_vulkan_logo_module xgpu_vulkan_logo_vertex;
extern const struct xgpu_vulkan_logo_module xgpu_vulkan_logo_fragment;

#endif
'''
    lines = ['/* Generated by tools/vulkan_logo_shaders.py; do not edit. */', '', '#include "xgpu_vulkan_logo_shaders.h"', '']
    for name, values in words.items():
        lines.append(f"static const uint32_t {name}_words[] =")
        lines.append("{")
        for index in range(0, len(values), 8):
            lines.append("\t" + ", ".join(f"0x{word:08x}u" for word in values[index:index + 8]) + ",")
        lines.append("};")
        lines.append(f"const struct xgpu_vulkan_logo_module xgpu_vulkan_logo_{name} = {{ {name}_words, sizeof({name}_words) / sizeof({name}_words[0]) }};")
        lines.append("")
    return header, "\n".join(lines)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", default="glslangValidator")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    compiler = shutil.which(args.compiler) or args.compiler
    words = {name: compile_program(compiler, name, stage, source) for name, stage, source in PROGRAMS}
    header, source = render(words)
    if args.check:
        if not OUTPUT_H.is_file() or not OUTPUT_C.is_file() or OUTPUT_H.read_text() != header or OUTPUT_C.read_text() != source:
            raise SystemExit("xgpu logo shaders are stale; run tools/vulkan_logo_shaders.py")
    else:
        OUTPUT_H.write_text(header, newline="\n")
        OUTPUT_C.write_text(source, newline="\n")


if __name__ == "__main__":
    main()
