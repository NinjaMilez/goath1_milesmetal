/*
MENU_VECTOR.H

The menus' vector art (port/assets/menus/vector): a frame's pictures drawn
into texels on plutovg's canvas (port/third_party/plutovg). The game draws
GVP, a display list (gvp.h) tools/svg2gvp.py makes from each SVG when the
game is built, so that no SVG parser runs in the game. The light pictures
(panels, button frames, focus outlines: a few shapes) are drawn at the size
they are shown, as a screen opens or the display's size changes, on the
menus' art threads (menu_files.c). The heavy ones (filters other than one
Gaussian blur, or hundreds of paths) are drawn from their SVG by this same
file when the game is built, with plutosvg's drawing plugged in
(menu_vector_svg; tools/menu_vector_bake.c, tools/embed_assets.py), at the
size 4K's display shows them, and shipped as a PNG beside the game.
*/

#ifndef __HALO_LINUX_MENU_VECTOR_H
#define __HALO_LINUX_MENU_VECTOR_H

/* the largest a picture is drawn, across or down */
#define MENU_VECTOR_LARGEST 4096
/* the most pictures a frame layers, each drawn over the one before */
#define MENU_VECTOR_LAYERS 2

/* a frame's texels (8-bit RGBA, not premultiplied, rows from the top, each
transparent texel given its nearest covered texel's colour; malloc's, the
caller's to free) drawn from its layers' GVP pictures, each stretched to the
frame, of width by height of the menus' units at scale pixels each, and
their size; NULL if one could not be drawn (or is not GVP, but for
menu_vector_svg's). With slices (four for each layer: its left, top, right
and bottom, in the picture's own units), a layer's edges that far in keep
their size and its middle stretches (the element library's nine-slice
sizing) */
unsigned char *menu_vector_pixels(int layers, const void *const *pictures, const unsigned long *sizes, long width,
	long height, float scale, const float *slices, unsigned long *pixel_width, unsigned long *pixel_height);

/* whether a GVP picture drawn at scale (unsliced) covers the pixel at x, y:
by its fills (of the picture and of its layers), never a stroke's outline,
for hit areas that follow a shape rather than its layout box */
int menu_vector_contains(const void *picture, unsigned long size, float scale, float x, float y);

/* an SVG drawn over a plutovg surface (plutovg_surface_t) of width by height
at scale (and slice, as menu_vector_pixels's), for a layer that is not GVP;
nonzero if it was drawn. NULL in the game; set by the build's bake tool
(tools/menu_vector_svg.c) */
extern int (*menu_vector_svg)(void *surface, const void *svg, unsigned long size, int width, int height, float scale,
	const float *slice);

#endif
