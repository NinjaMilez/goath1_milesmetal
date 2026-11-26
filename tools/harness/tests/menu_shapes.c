/*
MENU_SHAPES.C (test)

The shapes the menus draw at the display's resolution (port/linux/game/
menu_shapes.c): a rounded box (the key caps, issue 596) and a picture with
its corners cut round (the campaign's mission pictures, issue 687), as the
quadrilaterals they are drawn as: each shape one path, its fill, edge and
blended rim strips along it. Nothing of a box shows past its sides: its rim
blends over the pixel about its outline, from nothing half a pixel out, so
that a corner meets its straight sides, not a pixel past them; a picture's
texture is laid over the whole of it, its corners' quadrilaterals too, each
point the texture's where it is; a triangle (a spinner's arrow) turns its
quadrilaterals as the rectangles turn, given its corners either way round,
solid inside its sides, blended to nothing just past them. The quadrilaterals are noted, not drawn. test_menu_shapes.py
takes the code.
*/

#include "harness.h"

#include <math.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MENU_SHAPE_PIXEL_ORIGIN 0.5f
#define PAST(x, y, x0, y0, x1, y1) ((x) < (x0) - 0.001f || (x) > (x1) + 0.001f || (y) < (y0) - 0.001f || \
	(y) > (y1) + 0.001f)

typedef unsigned long pixel32;
struct bitmap_data { int unused; };

static real pixels_per_unit = 2.25f;
static real menu_shape_pixels(void) { return pixels_per_unit; }

/* what was drawn: each quadrilateral's corners, their texture's
coordinates (white's: 0), their colours' alpha */
#define MAXIMUM_QUADS 16384
static struct
{
	real x[4], y[4], u[4], v[4];
	unsigned alpha[4];
	int textured;
} quads[MAXIMUM_QUADS];
static int quad_count;

struct menu_shape_texture;
static void menu_shape_quad(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const x[4], real const y[4], pixel32 const color[4]);

#include "under_test.inc"

static void menu_shape_quad(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const x[4], real const y[4], pixel32 const color[4])
{
	int index;

	(void)white;
	(void)pixels;
	CHECK(quad_count < MAXIMUM_QUADS, "too many quadrilaterals");
	for (index = 0; index < 4; index++)
	{
		quads[quad_count].x[index] = x[index];
		quads[quad_count].y[index] = y[index];
		quads[quad_count].u[index] = !texture ? 0.0f :
			texture->u0 + (x[index] - texture->x0) * (texture->u1 - texture->u0) / (texture->x1 - texture->x0);
		quads[quad_count].v[index] = !texture ? 0.0f :
			texture->v0 + (y[index] - texture->y0) * (texture->v1 - texture->v0) / (texture->y1 - texture->y0);
		quads[quad_count].alpha[index] = (unsigned)(color[index] >> 24);
	}
	quads[quad_count].textured = texture != NULL;
	quad_count++;
}

int main(int argc, char **argv)
{
	char const *case_name = argc > 1 ? argv[1] : "";
	static struct bitmap_data white, picture;

	CASE("inside")
	{
		/* every point of a box, filled, edged or both, at any radius, inside
		its sides */
		static real const radii[] = { 0.0f, 2.0f, 3.0f, 5.0f, 8.0f, 16.0f };
		static real const edges[] = { 0.0f, 1.0f, 2.0f, 3.0f };
		unsigned long radius, edge;

		for (radius = 0; radius < sizeof(radii) / sizeof(radii[0]); radius++)
			for (edge = 0; edge < sizeof(edges) / sizeof(edges[0]); edge++)
			{
				int quad, corner;

				quad_count = 0;
				menu_shape_rounded(&white, NULL, 2.25f, 100.0f, 50.0f, 160.0f, 80.0f, radii[radius], edges[edge],
					0x4C2896FFUL, 0xFF2896FFUL);
				CHECK(quad_count > 0, "radius %g, edge %g: nothing drawn", radii[radius], edges[edge]);
				for (quad = 0; quad < quad_count; quad++)
					for (corner = 0; corner < 4; corner++)
					{
						real x = quads[quad].x[corner], y = quads[quad].y[corner];

						CHECK(!PAST(x, y, 99.45f, 49.45f, 160.55f, 80.55f), "radius %g, edge %g: a point at %g, %g, more "
							"than half a pixel past the box's sides", radii[radius], edges[edge], x, y);
						CHECK(!PAST(x, y, 100.0f, 50.0f, 160.0f, 80.0f) || quads[quad].alpha[corner] == 0,
							"radius %g, edge %g: a point at %g, %g, past the box's sides, not clear", radii[radius],
							edges[edge], x, y);
					}
			}
	}
	CASE("texture")
	{
		/* a picture's texture over the whole of it, its corners too: each
		point's coordinates where it is, from (u0, v0) at the top left to
		(u1, v1) at the bottom right */
		int quad, corner;
		real x0, y0, x1, y1;

		quad_count = 0;
		menu_shape_rounded_picture(&picture, 20.0f, 30.0f, 64.0f, 66.0f, 0.0f, 0.0f, 0.5f, 0.9f, 5.0f, 0xFFFFFFFFUL);
		x0 = menu_shape_pixel_edge(20.0f, pixels_per_unit);
		y0 = menu_shape_pixel_edge(30.0f, pixels_per_unit);
		x1 = menu_shape_pixel_edge(64.0f, pixels_per_unit);
		y1 = menu_shape_pixel_edge(66.0f, pixels_per_unit);
		CHECK(quad_count > 4, "the picture drawn as %d quadrilaterals: its corners not cut", quad_count);
		for (quad = 0; quad < quad_count; quad++)
		{
			CHECK(quads[quad].textured, "quadrilateral %d of the picture drawn white", quad);
			for (corner = 0; corner < 4; corner++)
			{
				real u = (quads[quad].x[corner] - x0) / (x1 - x0) * 0.5f;
				real v = (quads[quad].y[corner] - y0) / (y1 - y0) * 0.9f;

				CHECK(fabsf(quads[quad].u[corner] - u) < 0.0001f && fabsf(quads[quad].v[corner] - v) < 0.0001f,
					"a point at %g, %g textured from %g, %g, not %g, %g", quads[quad].x[corner],
					quads[quad].y[corner], quads[quad].u[corner], quads[quad].v[corner], u, v);
				CHECK(!PAST(quads[quad].x[corner], quads[quad].y[corner], x0 - 0.5f, y0 - 0.5f, x1 + 0.5f, y1 + 0.5f) &&
					(!PAST(quads[quad].x[corner], quads[quad].y[corner], x0, y0, x1, y1) ||
					quads[quad].alpha[corner] == 0), "a point at %g, %g past the picture", quads[quad].x[corner],
					quads[quad].y[corner]);
			}
		}
	}
	CASE("cut")
	{
		/* the picture's corners cut: none of it at its very corners, its
		curves' last pixel blended to nothing */
		int quad, corner, faded = 0;
		real x0, y0;

		quad_count = 0;
		menu_shape_rounded_picture(&picture, 20.0f, 30.0f, 64.0f, 66.0f, 0.0f, 0.0f, 0.5f, 0.9f, 5.0f, 0xFFFFFFFFUL);
		x0 = menu_shape_pixel_edge(20.0f, pixels_per_unit);
		y0 = menu_shape_pixel_edge(30.0f, pixels_per_unit);
		for (quad = 0; quad < quad_count; quad++)
			for (corner = 0; corner < 4; corner++)
			{
				CHECK(!(fabsf(quads[quad].x[corner] - x0) < 1.0f && fabsf(quads[quad].y[corner] - y0) < 1.0f &&
					quads[quad].alpha[corner]), "a point of the picture shown at its top left corner");
				faded += quads[quad].alpha[corner] == 0;
			}
		CHECK(faded > 0, "its curves' edges not blended");
	}
	CASE("triangle")
	{
		/* a triangle given either way round: every quadrilateral turning as
		the rectangles' do (a positive cross product, y down), the fill solid
		and inside its sides, each side blended to nothing just past it,
		nothing further out than a pixel */
		static real const xs[2][3] = { { 10.0f, 22.0f, 10.0f }, { 10.0f, 10.0f, 22.0f } };
		static real const ys[2][3] = { { 5.0f, 12.0f, 19.0f }, { 5.0f, 19.0f, 12.0f } };
		int way, quad, corner;

		for (way = 0; way < 2; way++)
		{
			int solid = 0, clear = 0;

			quad_count = 0;
			menu_shape_triangle_pixels(&white, 2.25f, xs[way], ys[way], 0xFF2895FFUL);
			CHECK(quad_count == 4, "way %d: %d quadrilaterals, not the fill and three sides", way, quad_count);
			for (quad = 0; quad < quad_count; quad++)
			{
				real cross = (quads[quad].x[1] - quads[quad].x[0]) * (quads[quad].y[2] - quads[quad].y[0]) -
					(quads[quad].y[1] - quads[quad].y[0]) * (quads[quad].x[2] - quads[quad].x[0]);

				CHECK(cross > 0.0f, "way %d: quadrilateral %d turns the other way (%g)", way, quad, cross);
				for (corner = 0; corner < 4; corner++)
				{
					CHECK(quads[quad].x[corner] >= 10.0f - 1.001f && quads[quad].x[corner] <= 22.0f + 1.001f &&
						quads[quad].y[corner] >= 5.0f - 1.001f && quads[quad].y[corner] <= 19.0f + 1.001f,
						"way %d: a point at %g, %g more than a pixel past the triangle", way, quads[quad].x[corner],
						quads[quad].y[corner]);
					if (quads[quad].alpha[corner] == 0xFF)
					{
						/* (inside all three sides, the triangle turned as its
						first way is) */
						real px = quads[quad].x[corner], py = quads[quad].y[corner];
						int side;

						for (side = 0; side < 3; side++)
						{
							real ax = xs[0][side], ay = ys[0][side], bx = xs[0][(side + 1) % 3], by = ys[0][(side + 1) % 3];

							CHECK((bx - ax) * (py - ay) - (by - ay) * (px - ax) >= -0.001f,
								"way %d: a solid point at %g, %g outside the triangle", way, px, py);
						}
					}
					solid += quads[quad].alpha[corner] == 0xFF;
					clear += quads[quad].alpha[corner] == 0;
				}
			}
			CHECK(solid == 4 + 3 * 2 && clear == 3 * 2, "way %d: %d solid and %d clear points", way, solid, clear);
		}
	}
	return 0;
}
