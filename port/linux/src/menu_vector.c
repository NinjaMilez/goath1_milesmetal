/*
MENU_VECTOR.C

The menus' vector art drawn into texels (menu_vector.h): each layer's GVP
picture (gvp.h; tools/svg2gvp.py makes it from the SVG when the game is
built) drawn on plutovg's canvas (port/third_party/plutovg) at the size the
frame is shown, over the layer before, then made straight RGBA as the
menus' PNGs are, its transparent texels given their nearest covered texel's
colour (as tools/hud_assets.py's bleed does the PNGs'), so that filtering
and the mip levels blend no black in at its edges.

A picture's layers (group opacity, clip paths, masks, Gaussian blur) are
drawn as plutosvg drew them (port/third_party/plutosvg: the same blend,
blur and coverage), so that the art the converter turned into GVP looks as
it did. The heavy art (filters other than one blur, hundreds of paths) is
drawn when the game is built instead (tools/menu_vector_bake.c), by this
file with plutosvg's SVG drawing plugged in (menu_vector_svg).
*/

/* (the library linked in, not a DLL's) */
#ifndef PLUTOVG_BUILD_STATIC
#define PLUTOVG_BUILD_STATIC
#endif
#include "plutovg.h"

#include "gvp.h"
#include "menu_vector.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int (*menu_vector_svg)(void *surface, const void *svg, unsigned long size, int width, int height, float scale,
	const float *slice);

/* ---------- layers: plutosvg's compositing (plutosvg.c's render_layered) */

/* source over destination, the source scaled by opacity (0 to 256) */
static void blend_over(uint32_t *destination, const uint32_t *source, size_t count, uint32_t opacity)
{
	size_t index;

	for (index = 0; index < count; index++)
	{
		uint32_t s = source[index], inverse, d, a, r, g, b;

		if (!s)
			continue;
		if (opacity != 256)
			s = ((((s >> 8) & 0x00FF00FF) * opacity) & 0xFF00FF00) | ((((s & 0x00FF00FF) * opacity) >> 8) & 0x00FF00FF);
		inverse = 255 - (s >> 24);
		d = destination[index];
		a = (s >> 24) + ((d >> 24) * inverse + 127) / 255;
		r = ((s >> 16) & 0xFF) + (((d >> 16) & 0xFF) * inverse + 127) / 255;
		g = ((s >> 8) & 0xFF) + (((d >> 8) & 0xFF) * inverse + 127) / 255;
		b = (s & 0xFF) + ((d & 0xFF) * inverse + 127) / 255;
		destination[index] = (a > 255 ? 255 : a) << 24 | (r > 255 ? 255 : r) << 16 | (g > 255 ? 255 : g) << 8 |
			(b > 255 ? 255 : b);
	}
}

/* a pixel scaled by a coverage of 0 to 255 */
static uint32_t pixel_scale(uint32_t pixel, uint32_t coverage)
{
	if (coverage == 255)
		return pixel;
	return ((pixel >> 24) * coverage / 255) << 24 | (((pixel >> 16) & 0xFF) * coverage / 255) << 16 |
		(((pixel >> 8) & 0xFF) * coverage / 255) << 8 | ((pixel & 0xFF) * coverage / 255);
}

/* one box blur of radius r along rows (step 1) or columns (step width), from
source into destination, transparent beyond the edges */
static void box_blur(const uint32_t *source, uint32_t *destination, int count, int lines, int step, int line_step,
	int radius)
{
	uint32_t reciprocal = (1u << 24) / (uint32_t)(radius * 2 + 1);
	int line, index;

	for (line = 0; line < lines; line++)
	{
		const uint32_t *in = source + (size_t)line * line_step;
		uint32_t *out = destination + (size_t)line * line_step;
		uint32_t sa = 0, sr = 0, sg = 0, sb = 0;

		for (index = 0; index < radius && index < count; index++)
		{
			uint32_t p = in[(size_t)index * step];

			sa += p >> 24, sr += (p >> 16) & 0xFF, sg += (p >> 8) & 0xFF, sb += p & 0xFF;
		}
		for (index = 0; index < count; index++)
		{
			int entering = index + radius, leaving = index - radius;

			if (entering < count)
			{
				uint32_t p = in[(size_t)entering * step];

				sa += p >> 24, sr += (p >> 16) & 0xFF, sg += (p >> 8) & 0xFF, sb += p & 0xFF;
			}
			out[(size_t)index * step] = (uint32_t)(((uint64_t)sa * reciprocal) >> 24) << 24 |
				(uint32_t)(((uint64_t)sr * reciprocal) >> 24) << 16 | (uint32_t)(((uint64_t)sg * reciprocal) >> 24) << 8 |
				(uint32_t)(((uint64_t)sb * reciprocal) >> 24);
			if (leaving >= 0)
			{
				uint32_t p = in[(size_t)leaving * step];

				sa -= p >> 24, sr -= (p >> 16) & 0xFF, sg -= (p >> 8) & 0xFF, sb -= p & 0xFF;
			}
		}
	}
}

/* the Gaussian blur as SVG approximates it: three box blurs each way, of
d = floor(s * 3 * sqrt(2 * pi) / 4 + 0.5) */
static void gaussian_blur(uint32_t *pixels, uint32_t *scratch, int width, int height, float deviation_x,
	float deviation_y)
{
	int dx = (int)floorf(deviation_x * 1.8799712f + 0.5f), dy = (int)floorf(deviation_y * 1.8799712f + 0.5f);
	int pass;

	if (dx > 1)
	{
		for (pass = 0; pass < 3; pass++)
		{
			box_blur(pixels, scratch, width, height, 1, width,
				(pass == 2 && dx % 2 == 0) ? dx / 2 : (dx - 1) / 2 + (dx % 2 == 0 && pass == 1));
			memcpy(pixels, scratch, (size_t)width * height * 4);
		}
	}
	if (dy > 1)
	{
		for (pass = 0; pass < 3; pass++)
		{
			box_blur(pixels, scratch, height, width, width, 1,
				(pass == 2 && dy % 2 == 0) ? dy / 2 : (dy - 1) / 2 + (dy % 2 == 0 && pass == 1));
			memcpy(pixels, scratch, (size_t)width * height * 4);
		}
	}
}

/* everything outside a region (x0, y0, x1, y1, in the picture's units)
cleared */
static void cut_outside(uint32_t *pixels, int width, int height, const plutovg_matrix_t *matrix, const float *region)
{
	plutovg_rect_t rect = { region[0], region[1], region[2] - region[0], region[3] - region[1] }, mapped;
	int x0, y0, x1, y1, x, y;

	plutovg_matrix_map_rect(matrix, &rect, &mapped);
	x0 = (int)floorf(mapped.x), y0 = (int)floorf(mapped.y);
	x1 = (int)ceilf(mapped.x + mapped.w), y1 = (int)ceilf(mapped.y + mapped.h);
	for (y = 0; y < height; y++)
	{
		uint32_t *row = pixels + (size_t)y * width;

		if (y < y0 || y >= y1)
		{
			memset(row, 0, (size_t)width * 4);
			continue;
		}
		for (x = 0; x < width && x < x0; x++)
			row[x] = 0;
		for (x = x1 < 0 ? 0 : x1; x < width; x++)
			row[x] = 0;
	}
}

static uint32_t *surface_pixels(plutovg_surface_t *surface)
{
	/* (plutovg's surfaces: rows of 4-byte premultiplied ARGB words, with no padding) */
	return (uint32_t *)plutovg_surface_get_data(surface);
}

/* ---------- drawing */

static void paint_set(plutovg_canvas_t *canvas, const gvp_paint *paint)
{
	plutovg_gradient_stop_t stops[GVP_STOPS];
	plutovg_matrix_t matrix;
	int index;

	if (paint->type == GVP_SOLID)
	{
		plutovg_canvas_set_rgba(canvas, paint->color[0], paint->color[1], paint->color[2], paint->color[3]);
		return;
	}
	for (index = 0; index < paint->stops; index++)
	{
		const unsigned char *stop = paint->stop + index * 20;

		stops[index].offset = gvp_float(stop);
		stops[index].color.r = gvp_float(stop + 4);
		stops[index].color.g = gvp_float(stop + 8);
		stops[index].color.b = gvp_float(stop + 12);
		stops[index].color.a = gvp_float(stop + 16);
	}
	plutovg_matrix_init(&matrix, paint->matrix[0], paint->matrix[1], paint->matrix[2], paint->matrix[3],
		paint->matrix[4], paint->matrix[5]);
	if (paint->type == GVP_LINEAR)
		plutovg_canvas_set_linear_gradient(canvas, paint->geometry[0], paint->geometry[1], paint->geometry[2],
			paint->geometry[3], (plutovg_spread_method_t)paint->spread, stops, paint->stops, &matrix);
	else
		plutovg_canvas_set_radial_gradient(canvas, paint->geometry[0], paint->geometry[1], paint->geometry[2],
			paint->geometry[3], paint->geometry[4], paint->geometry[5], (plutovg_spread_method_t)paint->spread, stops,
			paint->stops, &matrix);
}

/* a PATH record's path, and its matrix after base */
static void path_build(const gvp_record *record, const plutovg_matrix_t *base, plutovg_path_t *path,
	plutovg_matrix_t *matrix)
{
	gvp_path shape;
	plutovg_matrix_t local;
	const unsigned char *at;
	unsigned long index;

	gvp_read_path(record, &shape);
	plutovg_matrix_init(&local, shape.matrix[0], shape.matrix[1], shape.matrix[2], shape.matrix[3], shape.matrix[4],
		shape.matrix[5]);
	plutovg_matrix_multiply(matrix, &local, base);
	plutovg_path_reset(path);
	plutovg_path_reserve(path, (int)shape.commands + 1);
	at = shape.coordinate;
	for (index = 0; index < shape.commands; index++)
	{
		float c[6];
		int k, count = shape.command[index] == GVP_CUBIC ? 6 : shape.command[index] == GVP_QUAD ? 4 :
			shape.command[index] == GVP_CLOSE ? 0 : 2;

		for (k = 0; k < count; k++)
			c[k] = gvp_float(at + k * 4);
		at += count * 4;
		switch (shape.command[index])
		{
		case GVP_MOVE:
			plutovg_path_move_to(path, c[0], c[1]);
			break;
		case GVP_LINE:
			plutovg_path_line_to(path, c[0], c[1]);
			break;
		case GVP_QUAD:
			plutovg_path_quad_to(path, c[0], c[1], c[2], c[3]);
			break;
		case GVP_CUBIC:
			plutovg_path_cubic_to(path, c[0], c[1], c[2], c[3], c[4], c[5]);
			break;
		default:
			plutovg_path_close(path);
			break;
		}
	}
}

static int play(plutovg_surface_t *surface, gvp_reader *reader, const plutovg_matrix_t *base);

/* a LAYER's sections and content, from reader (after the LAYER record),
drawn over surface */
static int layer_play(plutovg_surface_t *surface, gvp_reader *reader, const plutovg_matrix_t *base,
	const gvp_record *record)
{
	int width = plutovg_surface_get_width(surface), height = plutovg_surface_get_height(surface), ok;
	size_t count = (size_t)width * height, index;
	plutovg_surface_t *layer, *cover = NULL;
	gvp_reader sections = *reader, peek;
	gvp_record section;
	gvp_layer header;
	uint32_t *pixels;

	gvp_read_layer(record, &header);
	/* (past the clips and the mask, to the content) */
	for (;;)
	{
		peek = *reader;
		if (!gvp_next(&peek, &section) || (section.op != GVP_CLIP && section.op != GVP_MASK))
			break;
		*reader = peek;
		gvp_skip(reader);
	}
	layer = plutovg_surface_create(width, height);
	if (!layer)
		return 0;
	ok = play(layer, reader, base);
	pixels = surface_pixels(layer);
	if (ok && (header.flags & GVP_LAYER_BLUR))
	{
		uint32_t *scratch = malloc(count * 4);

		if (scratch)
		{
			gaussian_blur(pixels, scratch, width, height, header.blur[0] * hypotf(base->a, base->b),
				header.blur[1] * hypotf(base->c, base->d));
			free(scratch);
		}
		else
			ok = 0;
		if (header.flags & GVP_LAYER_REGION)
			cut_outside(pixels, width, height, base, header.region);
	}
	/* (the clips' coverages, then the mask's) */
	while (ok && gvp_next(&sections, &section) && (section.op == GVP_CLIP || section.op == GVP_MASK))
	{
		float region[4];
		uint32_t *coverage;

		cover = plutovg_surface_create(width, height);
		if (!cover)
		{
			ok = 0;
			break;
		}
		ok = play(cover, &sections, base);
		coverage = surface_pixels(cover);
		if (section.op == GVP_CLIP)
		{
			for (index = 0; index < count; index++)
				pixels[index] = pixel_scale(pixels[index], coverage[index] >> 24);
		}
		else
		{
			int alpha = section.a == 1;

			if (gvp_read_mask(&section, region))
				cut_outside(coverage, width, height, base, region);
			for (index = 0; index < count; index++)
			{
				uint32_t m = coverage[index];
				/* (luminance times alpha, from the premultiplied colour) */
				uint32_t amount = alpha ? m >> 24 : (54 * ((m >> 16) & 0xFF) + 183 * ((m >> 8) & 0xFF) + 19 * (m & 0xFF)) >> 8;

				pixels[index] = pixel_scale(pixels[index], amount > 255 ? 255 : amount);
			}
		}
		plutovg_surface_destroy(cover);
		cover = NULL;
	}
	if (ok)
		blend_over(surface_pixels(surface), pixels, count, (uint32_t)(header.opacity * 256.0f + 0.5f));
	plutovg_surface_destroy(layer);
	return ok;
}

/* records from reader drawn over surface, to their END or the reader's end */
static int play(plutovg_surface_t *surface, gvp_reader *reader, const plutovg_matrix_t *base)
{
	plutovg_canvas_t *canvas = plutovg_canvas_create(surface);
	plutovg_path_t *path = plutovg_path_create();
	plutovg_matrix_t matrix;
	gvp_record record;
	int ok = canvas && path;

	while (ok && gvp_next(reader, &record) && record.op != GVP_END)
	{
		gvp_stroke stroke;
		gvp_paint paint;
		int rule;

		switch (record.op)
		{
		case GVP_PATH:
			path_build(&record, base, path, &matrix);
			break;
		case GVP_FILL:
			gvp_read_fill(&record, &rule, &paint);
			plutovg_canvas_set_matrix(canvas, &matrix);
			paint_set(canvas, &paint);
			plutovg_canvas_set_fill_rule(canvas, rule ? PLUTOVG_FILL_RULE_EVEN_ODD : PLUTOVG_FILL_RULE_NON_ZERO);
			plutovg_canvas_fill_path(canvas, path);
			break;
		case GVP_STROKE:
			gvp_read_stroke(&record, &stroke);
			plutovg_canvas_set_matrix(canvas, &matrix);
			paint_set(canvas, &stroke.paint);
			plutovg_canvas_set_line_width(canvas, stroke.width);
			plutovg_canvas_set_line_join(canvas, (plutovg_line_join_t)stroke.join);
			plutovg_canvas_set_line_cap(canvas, (plutovg_line_cap_t)stroke.cap);
			plutovg_canvas_set_miter_limit(canvas, stroke.miter);
			plutovg_canvas_set_dash(canvas, stroke.dash_offset, stroke.dash, stroke.dashes);
			plutovg_canvas_stroke_path(canvas, path);
			break;
		case GVP_LAYER:
			ok = layer_play(surface, reader, base, &record);
			break;
		}
	}
	if (path)
		plutovg_path_destroy(path);
	if (canvas)
		plutovg_canvas_destroy(canvas);
	return ok;
}

/* the picture drawn over the surface's rectangle at x, y, w by h pixels, the
picture's rectangle sx, sy, sw by sh units drawn there */
static int slice_draw(const gvp_document *document, plutovg_surface_t *surface, int x, int y, int w, int h, float sx,
	float sy, float sw, float sh)
{
	plutovg_surface_t *cell;
	plutovg_matrix_t base;
	gvp_reader reader = document->body;
	int ok;

	if (w <= 0 || h <= 0 || sw <= 0.0f || sh <= 0.0f)
		return 1;
	cell = plutovg_surface_create(w, h);
	if (!cell)
		return 0;
	plutovg_matrix_init_scale(&base, (float)w / sw, (float)h / sh);
	plutovg_matrix_translate(&base, -sx, -sy);
	ok = play(cell, &reader, &base);
	if (ok)
	{
		int row, stride = plutovg_surface_get_width(surface);

		/* (premultiplied, over what the layers before drew) */
		for (row = 0; row < h; row++)
			blend_over(surface_pixels(surface) + (size_t)(y + row) * stride + x, surface_pixels(cell) + (size_t)row * w,
				(size_t)w, 256);
	}
	plutovg_surface_destroy(cell);
	return ok;
}

/* one layer's picture drawn over the surface, w by h pixels at scale */
static int layer_draw(plutovg_surface_t *surface, const void *data, unsigned long size, int w, int h, float scale,
	const float *slice)
{
	gvp_document document;
	int ok = 1;

	if (!gvp_is(data, size))
		return menu_vector_svg && data && size ? menu_vector_svg(surface, data, size, w, h, scale, slice) : 0;
	if (!gvp_open(data, size, &document) || (document.flags & GVP_NEEDS_BAKE))
		return 0;
	if (!slice)
	{
		ok = slice_draw(&document, surface, 0, 0, w, h, 0.0f, 0.0f, document.width, document.height);
	}
	else
	{
		/* (the caps: in the picture's units, at most all of it; in pixels,
		at the frame's scale, made smaller together if they would overlap) */
		float left = fminf(fmaxf(slice[0], 0.0f), document.width), top = fminf(fmaxf(slice[1], 0.0f), document.height);
		float right = fminf(fmaxf(slice[2], 0.0f), document.width - left);
		float bottom = fminf(fmaxf(slice[3], 0.0f), document.height - top);
		float across = (left + right) * scale > w ? w / ((left + right) * scale) : 1.0f;
		float down = (top + bottom) * scale > h ? h / ((top + bottom) * scale) : 1.0f;
		int x[4], y[4], column, row;
		float sx[4], sy[4];

		x[0] = 0, x[1] = (int)lroundf(left * scale * across), x[2] = w - (int)lroundf(right * scale * across), x[3] = w;
		y[0] = 0, y[1] = (int)lroundf(top * scale * down), y[2] = h - (int)lroundf(bottom * scale * down), y[3] = h;
		if (x[2] < x[1])
			x[2] = x[1];
		if (y[2] < y[1])
			y[2] = y[1];
		sx[0] = 0.0f, sx[1] = left, sx[2] = document.width - right, sx[3] = document.width;
		sy[0] = 0.0f, sy[1] = top, sy[2] = document.height - bottom, sy[3] = document.height;
		for (row = 0; row < 3 && ok; row++)
		{
			for (column = 0; column < 3 && ok; column++)
				ok = slice_draw(&document, surface, x[column], y[row], x[column + 1] - x[column], y[row + 1] - y[row],
					sx[column], sy[row], sx[column + 1] - sx[column], sy[row + 1] - sy[row]);
		}
	}
	return ok;
}

/* each transparent texel given the colour of its nearest covered texel (by
an 8-neighbour chamfer walk there and back): RGBA texels */
static void bleed(unsigned char *texels, int width, int height)
{
	uint32_t *distance = malloc((size_t)width * height * sizeof(*distance));
	int pass, x, y;

	if (!distance)
		return;
	for (y = 0; y < height * width; y++)
		distance[y] = texels[(size_t)y * 4 + 3] ? 0 : UINT32_MAX;
	for (pass = 0; pass < 2; pass++)
	{
		int step = pass ? -1 : 1;
		int y0 = pass ? height - 1 : 0, x0 = pass ? width - 1 : 0;

		for (y = y0; y >= 0 && y < height; y += step)
		{
			for (x = x0; x >= 0 && x < width; x += step)
			{
				/* (the neighbours walked already: behind on the row, and the row behind) */
				static const int dx[4] = { -1, -1, 0, 1 }, dy[4] = { 0, -1, -1, -1 }, cost[4] = { 2, 3, 2, 3 };
				size_t at = (size_t)y * width + x;
				int k;

				if (!distance[at])
					continue;
				for (k = 0; k < 4; k++)
				{
					int nx = x + dx[k] * step, ny = y + dy[k] * step;
					size_t from;

					if (nx < 0 || nx >= width || ny < 0 || ny >= height)
						continue;
					from = (size_t)ny * width + nx;
					if (distance[from] != UINT32_MAX && distance[from] + cost[k] < distance[at])
					{
						distance[at] = distance[from] + cost[k];
						memcpy(texels + at * 4, texels + from * 4, 3);
					}
				}
			}
		}
	}
	free(distance);
}

unsigned char *menu_vector_pixels(int layers, const void *const *pictures, const unsigned long *sizes, long width,
	long height, float scale, const float *slices, unsigned long *pixel_width, unsigned long *pixel_height)
{
	plutovg_surface_t *surface;
	unsigned char *texels;
	int w, h, layer, ok = 1;

	if (layers < 1 || layers > MENU_VECTOR_LAYERS || width <= 0 || height <= 0 || !(scale > 0.0f))
		return NULL;
	if (width * scale > MENU_VECTOR_LARGEST)
		scale = MENU_VECTOR_LARGEST / (float)width;
	if (height * scale > MENU_VECTOR_LARGEST)
		scale = MENU_VECTOR_LARGEST / (float)height;
	w = (int)ceilf(width * scale);
	h = (int)ceilf(height * scale);
	if (w < 1 || h < 1)
		return NULL;
	surface = plutovg_surface_create(w, h);
	if (!surface)
		return NULL;
	for (layer = 0; layer < layers && ok; layer++)
		ok = layer_draw(surface, pictures[layer], sizes[layer], w, h, scale, slices ? slices + layer * 4 : NULL);
	texels = ok ? malloc((size_t)w * h * 4) : NULL;
	if (texels)
	{
		plutovg_convert_argb_to_rgba(texels, plutovg_surface_get_data(surface), w, h, plutovg_surface_get_stride(surface));
		bleed(texels, w, h);
		*pixel_width = (unsigned long)w;
		*pixel_height = (unsigned long)h;
	}
	plutovg_surface_destroy(surface);
	return texels;
}

int menu_vector_contains(const void *picture, unsigned long size, float scale, float x, float y)
{
	plutovg_surface_t *surface;
	plutovg_canvas_t *canvas;
	plutovg_path_t *path;
	plutovg_matrix_t base, matrix;
	gvp_document document;
	gvp_reader reader;
	gvp_record record, shape;
	int found = 0, have = 0;

	if (!(scale > 0.0f) || !gvp_open(picture, size, &document) || (document.flags & GVP_NEEDS_BAKE))
		return 0;
	surface = plutovg_surface_create(1, 1);
	canvas = surface ? plutovg_canvas_create(surface) : NULL;
	path = plutovg_path_create();
	plutovg_matrix_init_scale(&base, scale, scale);
	reader = document.body;
	/* (the fills: of the picture, and of its layers' content; never a
	stroke's outline, nor the clips' and masks') */
	while (canvas && path && !found && gvp_next(&reader, &record))
	{
		if (record.op == GVP_CLIP || record.op == GVP_MASK)
		{
			gvp_skip(&reader);
		}
		else if (record.op == GVP_PATH)
		{
			shape = record;
			have = 1;
		}
		else if (record.op == GVP_FILL && have)
		{
			path_build(&shape, &base, path, &matrix);
			plutovg_canvas_set_matrix(canvas, &matrix);
			plutovg_canvas_set_fill_rule(canvas, record.a ? PLUTOVG_FILL_RULE_EVEN_ODD : PLUTOVG_FILL_RULE_NON_ZERO);
			plutovg_canvas_new_path(canvas);
			plutovg_canvas_add_path(canvas, path);
			found = plutovg_canvas_fill_contains(canvas, x, y);
		}
	}
	if (path)
		plutovg_path_destroy(path);
	if (canvas)
		plutovg_canvas_destroy(canvas);
	if (surface)
		plutovg_surface_destroy(surface);
	return found;
}
