# svg2gvp: design

The game draws its menu vector art from GVP, a display list made when the game is built. It does not
parse SVG at runtime.

- **Build time:** `tools/svg2gvp.py` (Python standard library only) reads each menu SVG. It resolves
  `use`/`symbol`, style inheritance, units, transforms, arcs and objectBoundingBox units. `tools/embed_assets.py`
  embeds the result under the SVG's name.
- **Runtime:** `port/linux/src/gvp.c` checks the whole stream before drawing. `menu_vector.c` plays it on the
  vendored plutovg. plutosvg is no longer compiled into any game binary. It stays vendored because the build-time
  bake tool (`tools/menu_vector_bake.c`, `tools/menu_vector_svg.c`) still uses it.

## Choices

- **Curves are kept.** Paths hold moves, lines, quadratics and cubics. Arcs become cubics. Nothing is flattened,
  so the art stays sharp at 2160p and higher.
- **Strokes stay strokes.** A stroke record holds the width, join, cap, miter limit and dashes, and plutovg's
  stroker draws it at the target scale. Strokes are never turned into outlines at build time.
- **No seams.** Same-paint fills that touch or overlap become one compound path. Overlaps are merged only when the
  paint is opaque, both fills use the non-zero rule and both turn the same way. Otherwise the two edges'
  anti-aliasing adds up into a visible hairline.
- **Layers only where SVG needs them.** Group opacity, clip paths, masks and Gaussian blur become a LAYER record.
  The layer semantics are ported from plutosvg: filter, then clip, then mask, then opacity. A shape's own opacity
  with a single paint is folded into that paint.
- **Anything else is baked, never dropped.** Other filters, text, images, patterns, markers, and a symbol's
  viewport clip that would cut something set `needs_bake`. `embed_assets.py` then uses the existing CRC-keyed bake.
  The title logo stays baked.
- **Robust framing.** Record lengths are 32-bit (the prototype's 16-bit lengths overflowed). The reader checks
  every size, float, colour, stop order, command and nesting level, up to a depth of 16, before drawing.
- **Hit testing uses fills only.** `menu_vector_contains` uses plutovg's fill test. Layout boxes stay the main
  source; strokes never count.
- **Guest-safe C.** The runtime code uses no TLS, stdatomic or setjmp.

## Checks

`tools/test_svg2gvp.py` covers:

- converter units;
- a C probe of the reader and player (no seam, strokes, layers, hit tests, damaged streams refused);
- a comparison of every converted menu SVG against resvg (`$RESVG`) on premultiplied pixels, with a report of the
  worst files (`--reference REPORT.md`).
