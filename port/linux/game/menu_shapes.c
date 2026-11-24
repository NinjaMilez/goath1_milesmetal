/*
MENU_SHAPES.C

Shapes the port draws at the display's resolution rather than from a
picture: a box with rounded corners, filled and edged (the prompts' key
caps, port/linux/game/hud_key_prompts.c; the name keyboard's panels and
keys, source/interface/virtual_keyboard.c; the keyboard's panels shaded
from one colour at the top to another at the bottom), a picture with its corners cut
round (a menu bitmap's radius: the campaign's mission pictures,
source/interface/ui_widget.c), a text field's caret (a bar about the
capitals, source/interface/ui_widget.c), a triangle (a spinner's arrows,
GOAT H1's Settings' plates: port/linux/game/menu_screen_tall.inc), and a band shaded from one colour
at its top to another at its bottom (the name keyboard's backdrop, as the
menus' bitmaps\gradient has it). Each is drawn as quadrilaterals of the
maps' white texture (the game globals' default textures), or of the
picture's, their corners in the display's pixels, so that it is as sharp
at any resolution as the high-res text drawn with it.

Only what this machine draws: nothing is sent.
*/

#include "cseries.h"
#include "cseries/cseries_windows.h"
#include "bitmaps/bitmaps.h"
#include "bitmaps/bitmap_group.h"
#include "game/game_globals.h"
#include "interface/interface.h"
#include "rasterizer/rasterizer.h"
#include "scenario/scenario.h"
#include "tag_files/tag_groups.h"

#include <math.h>

/* port/linux/src/d3d8_device.c: the display's pixels for each of the 480
lines */
float halo_screen_pixel_scale(void);

/* ---------- prototypes */

void menu_shape_open_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color,
	unsigned short round, unsigned short sides);
struct bitmap_data *menu_shape_bitmap(char const *name, short frame);
void menu_shape_glow(real x0, real y0, real x1, real y1, pixel32 color, real const *outset, real const *alpha,
	short count);
void menu_shape_plasma_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color,
	unsigned short round, unsigned short sides);
void menu_shape_open_picture(struct bitmap_data *bitmap, real x0, real y0, real x1, real y1, real u0, real v0,
	real u1, real v1, real radius, pixel32 color, unsigned short round);
void menu_shape_rounded_box_pixels(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill,
	pixel32 color);
void menu_shape_rounded_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill,
	pixel32 color);
void menu_shape_shaded_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 top, pixel32 bottom,
	pixel32 color);
void menu_shape_rounded_picture(struct bitmap_data *bitmap, real x0, real y0, real x1, real y1, real u0, real v0,
	real u1, real v1, real radius, pixel32 color);
void menu_shape_band(real x0, real y0, real x1, real y1, pixel32 top, pixel32 bottom);
void menu_shape_caret(real x, real y0, real y1, real width, pixel32 color);
void menu_shape_triangle(real x0, real y0, real x1, real y1, real x2, real y2, pixel32 color);
real menu_shape_pixels(void);
void menu_shape_cut_set(real const *cut);
boolean menu_shape_cut_get(real *cut);

static real menu_shape_pixel_edge(real units, real pixels);

/* ---------- constants */

/* (where the screen's unit 0 falls, in its units: the Xbox's pixels'
centres, rasterizer_xbox_dynavobgeom.c) */
#define MENU_SHAPE_PIXEL_ORIGIN 0.5f

/* ---------- private code */

/* the maps' white texture, NULL where the map has none */
static struct bitmap_data *menu_shape_white(void)
{
	struct game_globals *game_globals = scenario_get_game_globals();
	struct game_globals_rasterizer_data *rasterizer_data;

	if (!game_globals || !game_globals->rasterizer_data.count)
		return NULL;
	rasterizer_data = TAG_BLOCK_GET_ELEMENT(&game_globals->rasterizer_data, 0, struct game_globals_rasterizer_data);
	return TAG_BLOCK_GET_ELEMENT(&bitmap_group_get(rasterizer_data->default_textures[0].index)->bitmaps, 1,
		struct bitmap_data);
}

/* a picture's texture laid over a shape: the texture's coordinates (u0, v0)
at the display's pixel x0, y0 and (u1, v1) at x1, y1, each corner's between
them where it falls (bitmap NULL, or the whole NULL: the maps' white
texture, its coordinates 0); and a shade over it, top at y0 to bottom at
y1, which each corner's colour is multiplied by (white for none) */
struct menu_shape_texture
{
	struct bitmap_data *bitmap;
	real x0, y0, x1, y1;
	real u0, v0, u1, v1;
	pixel32 top, bottom;
	/* port: the menus' plasma over it (menu_shape_plasma) */
	boolean plasma;
};

/* port: a draw's parameters given the menus' plasma, as the engine's
draw_bitmap_columns_in_rect gives a focused list item's
(source/interface/ui_widget.c: the interface's third map twice, wrapped and
anchored to the screen, drifting, blended by their least; the fill's
picture, or white, under it; a lift of 0.05 at most), so that a shape's fill
has the Xbox's plasma (GOAT H1's Settings' focused plate and its panel:
port/linux/game/menu_screen_tall.inc). The map is the player's own: nothing
is drawn from a picture of it */
static void menu_shape_plasma(struct rasterizer_dynamic_screen_geometry_parameters *parameters,
	struct bitmap_data *under)
{
	static real_rgb_color const tint = { 0.9f, 0.9f, 0.9f };
	static real const fade = 0.9f;
	static real_point2d offsets[2];
	long index = interface_get_tag_index(_interface_bitmap_iface_map3);
	struct bitmap_group *group = index == NONE ? NULL : bitmap_group_get(index);
	unsigned long fixed_time;
	long time;

	if (!group || !group->bitmaps.count)
		return;
	time = frames_clock(&fixed_time) ? (long)fixed_time : (long)system_milliseconds();
	offsets[0].x = (real)fmod(0.03215434f * 0.001f * time, 1.0) * 311.0f;
	offsets[0].y = (real)fmod(0.026795285f * 0.001f * time, 1.0) * 311.0f;
	offsets[1].x = -(real)fmod(0.035536603f * 0.001f * time, 1.0) * 201.0f;
	offsets[1].y = -(real)fmod(0.031094525f * 0.001f * time, 1.0) * 201.0f;
	for (index = 0; index < 2; index++)
	{
		parameters->map[index] = TAG_BLOCK_GET_ELEMENT(&group->bitmaps, 0, struct bitmap_data);
		parameters->map_scale[index].i = parameters->map_scale[index].j = 1.0f;
		parameters->map_wrapped[index] = TRUE;
		parameters->map_anchor_screen[index] = TRUE;
		parameters->map_texture_scale[index].i = parameters->map_texture_scale[index].j =
			1.0f / (index ? 201.0f : 311.0f);
		parameters->map_tint[index] = &tint;
		parameters->map_fade[index] = &fade;
		parameters->map_offset[index] = &offsets[index];
	}
	parameters->map0_to_1_blend_function = 5;
	parameters->map1_to_2_blend_function = 0;
	parameters->plasma_fade.alpha = 0.0f;
	parameters->plasma_fade.red = parameters->plasma_fade.green = parameters->plasma_fade.blue = 0.05f;
	parameters->map[2] = under;
	parameters->map_fade[2] = NULL;
	parameters->map_texture_scale[2].i = parameters->map_texture_scale[2].j = 1.0f;
	parameters->map_scale[2].i = parameters->map_scale[2].j = 1.0f;
	parameters->doing_plasma_effect = TRUE;
}

/* a colour times the texture's shade where y falls between its top and
bottom (each channel of the one by the other's, out of 255) */
static pixel32 menu_shape_shaded(struct menu_shape_texture const *texture, real y, pixel32 color)
{
	real along = (y - texture->y0) / (texture->y1 - texture->y0);
	pixel32 result = 0;
	short shift;

	along = along < 0.0f ? 0.0f : along > 1.0f ? 1.0f : along;
	for (shift = 0; shift < 32; shift += 8)
	{
		real top = (real)((texture->top >> shift) & 0xFF);
		real shade = top + ((real)((texture->bottom >> shift) & 0xFF) - top) * along;
		unsigned long channel = (unsigned long)(shade * (real)((color >> shift) & 0xFF) / 255.0f + 0.5f);

		result |= (pixel32)(MIN(channel, 0xFFUL) << shift);
	}
	return result;
}

/* a quadrilateral, its corners in the display's pixels and their colours,
the colours blended between them, of the white texture or a picture's */
/* port: the band of the screen (top and bottom, in its units) the shapes
are cut to, a scrolled table's rows window (GOAT H1's Settings:
port/linux/game/menu_screen_tall.inc); not cut while none */
static boolean menu_shape_cut_known = FALSE;
static real menu_shape_cut[2];

void menu_shape_cut_set(real const *cut)
{
	menu_shape_cut_known = cut != NULL;
	if (cut)
	{
		menu_shape_cut[0] = cut[0];
		menu_shape_cut[1] = cut[1];
	}
}

/* the band the shapes are cut to now, if any (for a caller that cuts
within it and puts it back) */
boolean menu_shape_cut_get(real *cut)
{
	if (menu_shape_cut_known)
	{
		cut[0] = menu_shape_cut[0];
		cut[1] = menu_shape_cut[1];
	}
	return menu_shape_cut_known;
}

static void menu_shape_quad_drawn(struct bitmap_data *white, struct menu_shape_texture const *texture,
	real pixels, real const x[4], real const y[4], pixel32 const color[4])
{
	struct rasterizer_dynamic_screen_geometry_parameters parameters;
	struct dynamic_screen_vertex vertices[4];
	short index;

	for (index = 0; index < 4; index++)
	{
		vertices[index].position.x = x[index] / pixels + MENU_SHAPE_PIXEL_ORIGIN;
		vertices[index].position.y = y[index] / pixels + MENU_SHAPE_PIXEL_ORIGIN;
		vertices[index].texture_coordinates.x = !texture || !texture->bitmap ? 0.0f :
			texture->u0 + (x[index] - texture->x0) * (texture->u1 - texture->u0) / (texture->x1 - texture->x0);
		vertices[index].texture_coordinates.y = !texture || !texture->bitmap ? 0.0f :
			texture->v0 + (y[index] - texture->y0) * (texture->v1 - texture->v0) / (texture->y1 - texture->y0);
		vertices[index].color = texture ? menu_shape_shaded(texture, y[index], color[index]) : color[index];
	}
	csmemset(&parameters, 0, sizeof(parameters));
	parameters.map[0] = texture && texture->bitmap ? texture->bitmap : white;
	parameters.map_texture_scale[0].i = parameters.map_texture_scale[0].j = 1.0f;
	parameters.map_scale[0].i = parameters.map_scale[0].j = 1.0f;
	if (texture && texture->plasma)
		menu_shape_plasma(&parameters, texture->bitmap ? texture->bitmap : white);
	rasterizer_globals.current_lock_operation = _rasterizer_lock_cinematics;
	rasterizer_psuedo_dynamic_screen_quad_draw(&parameters, vertices);
	rasterizer_globals.current_lock_operation = _rasterizer_lock_none;
}

/* a colour along from one to another (0 to 1) */
static pixel32 menu_shape_color_along(pixel32 from, pixel32 to, real along)
{
	pixel32 result = 0;
	short shift;

	for (shift = 0; shift < 32; shift += 8)
	{
		real a = (real)((from >> shift) & 0xFF), b = (real)((to >> shift) & 0xFF);

		result |= (pixel32)((unsigned long)(a + (b - a) * along + 0.5f) << shift);
	}
	return result;
}

/* a convex polygon's corners (count) kept on one side of the line y = edge
(below it for keep_below, else above), the corners where its sides cross
the line added, their colours between; how many there are now */
static short menu_shape_cut_side(real const *x, real const *y, pixel32 const *color, short count, real edge,
	boolean keep_below, real *out_x, real *out_y, pixel32 *out_color)
{
	short index, made = 0;

	for (index = 0; index < count; index++)
	{
		short next = (short)((index + 1) % count);
		boolean in = keep_below ? y[index] >= edge : y[index] <= edge;
		boolean next_in = keep_below ? y[next] >= edge : y[next] <= edge;

		if (in)
		{
			out_x[made] = x[index];
			out_y[made] = y[index];
			out_color[made++] = color[index];
		}
		if (in != next_in)
		{
			real along = (edge - y[index]) / (y[next] - y[index]);

			out_x[made] = x[index] + (x[next] - x[index]) * along;
			out_y[made] = edge;
			out_color[made++] = menu_shape_color_along(color[index], color[next], along);
		}
	}
	return made;
}

/* a quadrilateral, cut to the shapes' band while there is one (what is
left of it drawn as quadrilaterals, from its first corner) */
static void menu_shape_quad(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const x[4], real const y[4], pixel32 const color[4])
{
	real ax[8], ay[8], bx[8], by[8];
	pixel32 acolor[8], bcolor[8];
	short count, index;

	if (!menu_shape_cut_known)
	{
		menu_shape_quad_drawn(white, texture, pixels, x, y, color);
		return;
	}
	/* (the band's edges on the pixel edges a box's own sides at them take,
	menu_shape_pixel_edge: M7 item 8, a folder's sides cut at the line under
	the tabs stood half a unit past its foot) */
	count = menu_shape_cut_side(x, y, color, 4, menu_shape_pixel_edge(menu_shape_cut[0], pixels), TRUE, ax, ay, acolor);
	count = menu_shape_cut_side(ax, ay, acolor, count, menu_shape_pixel_edge(menu_shape_cut[1], pixels), FALSE, bx, by,
		bcolor);
	for (index = 1; index + 1 < count; index += 2)
	{
		short last = (short)MIN(index + 2, count - 1);
		real qx[4], qy[4];
		pixel32 qcolor[4];

		qx[0] = bx[0]; qy[0] = by[0]; qcolor[0] = bcolor[0];
		qx[1] = bx[index]; qy[1] = by[index]; qcolor[1] = bcolor[index];
		qx[2] = bx[index + 1]; qy[2] = by[index + 1]; qcolor[2] = bcolor[index + 1];
		qx[3] = bx[last]; qy[3] = by[last]; qcolor[3] = bcolor[last];
		menu_shape_quad_drawn(white, texture, pixels, qx, qy, qcolor);
	}
}

static void menu_shape_rectangle(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real x0, real y0, real x1, real y1, pixel32 top, pixel32 bottom)
{
	real x[4], y[4];
	pixel32 colors[4];

	if (x1 <= x0 || y1 <= y0)
		return;
	x[0] = x0; y[0] = y0;
	x[1] = x1; y[1] = y0;
	x[2] = x1; y[2] = y1;
	x[3] = x0; y[3] = y1;
	colors[0] = colors[1] = top;
	colors[2] = colors[3] = bottom;
	menu_shape_quad(white, texture, pixels, x, y, colors);
}

/* a corner's band between two radii about its centre (from the centre for
inner 0), towards side_x and side_y, its colour at each radius */
static void menu_shape_corner(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real center_x, real center_y, real side_x, real side_y, real inner, real outer, pixel32 inner_color,
	pixel32 outer_color, short segments)
{
	/* (each quadrilateral's corners turning the same way as the
	rectangles', which the renderer may cull otherwise) */
	short turn = side_x * side_y < 0.0f ? 1 : 0;
	short segment;

	if (outer <= inner)
		return;
	for (segment = 0; segment < segments; segment++)
	{
		real angle0 = (real)(segment + turn) * (0.5f * (real)M_PI) / segments;
		real angle1 = (real)(segment + 1 - turn) * (0.5f * (real)M_PI) / segments;
		real x[4], y[4];
		pixel32 colors[4];

		x[0] = center_x + side_x * outer * cosf(angle0);
		y[0] = center_y + side_y * outer * sinf(angle0);
		x[1] = center_x + side_x * outer * cosf(angle1);
		y[1] = center_y + side_y * outer * sinf(angle1);
		x[2] = center_x + side_x * inner * cosf(angle1);
		y[2] = center_y + side_y * inner * sinf(angle1);
		x[3] = center_x + side_x * inner * cosf(angle0);
		y[3] = center_y + side_y * inner * sinf(angle0);
		colors[0] = colors[1] = outer_color;
		colors[2] = colors[3] = inner_color;
		menu_shape_quad(white, texture, pixels, x, y, colors);
	}
}

/* a rounded box in the display's pixels (its sides on their edges, its
corners' radius whole pixels), filled with fill (of a picture's texture,
or white), and edged edge pixels wide in color (none for 0). Everything is
inside the box: the curves' edges are blended over their last pixel, inside
the radius, so that a corner meets its straight sides with none of it past
them (issue 596: a cap's corners stood a pixel past its edges) */
static void menu_shape_rounded(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color)
{
	static real const sides[4][2] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
	boolean edged = edge > 0.0f && (color >> 24) != 0;
	pixel32 rim = edged ? color : fill;
	pixel32 clear = rim & 0x00FFFFFFUL;
	real solid;
	short segments, corner;

	radius = MIN(radius, floorf(MIN(x1 - x0, y1 - y0) / 2.0f));
	if (edged)
		radius = MAX(radius, edge + 1.0f);
	else
		edge = 0.0f;
	radius = MAX(radius, 0.0f);
	if (x1 - x0 < 2.0f * radius || y1 - y0 < 2.0f * radius || x1 <= x0 || y1 <= y0)
		return;
	/* (enough segments that a curve looks round at any size) */
	segments = (short)MAX(2, MIN(8, (long)(radius / 2.0f)));
	/* (the fill's corners solid out to the edge, or to the curve's last
	pixel) */
	solid = edged ? radius - edge : MAX(radius - 1.0f, 0.0f);

	/* the fill: the middle, above and below it, and the corners */
	menu_shape_rectangle(white, texture, pixels, x0, y0 + radius, x1, y1 - radius, fill, fill);
	menu_shape_rectangle(white, texture, pixels, x0 + radius, y0, x1 - radius, y0 + radius, fill, fill);
	menu_shape_rectangle(white, texture, pixels, x0 + radius, y1 - radius, x1 - radius, y1, fill, fill);
	/* the edge over it: the four sides, between the corners */
	if (edged)
	{
		menu_shape_rectangle(white, NULL, pixels, x0 + radius, y0, x1 - radius, y0 + edge, color, color);
		menu_shape_rectangle(white, NULL, pixels, x0 + radius, y1 - edge, x1 - radius, y1, color, color);
		menu_shape_rectangle(white, NULL, pixels, x0, y0 + radius, x0 + edge, y1 - radius, color, color);
		menu_shape_rectangle(white, NULL, pixels, x1 - edge, y0 + radius, x1, y1 - radius, color, color);
	}
	for (corner = 0; corner < 4 && radius > 0.0f; corner++)
	{
		real center_x = sides[corner][0] < 0.0f ? x0 + radius : x1 - radius;
		real center_y = sides[corner][1] < 0.0f ? y0 + radius : y1 - radius;

		menu_shape_corner(white, texture, pixels, center_x, center_y, sides[corner][0], sides[corner][1],
			0.0f, solid, fill, fill, segments);
		if (edged)
		{
			/* (the edge blended into the fill over a pixel, then solid to
			the curve's last pixel) */
			if (solid >= 1.0f)
			{
				menu_shape_corner(white, NULL, pixels, center_x, center_y, sides[corner][0], sides[corner][1],
					solid - 1.0f, solid, color & 0x00FFFFFFUL, color, segments);
			}
			menu_shape_corner(white, NULL, pixels, center_x, center_y, sides[corner][0], sides[corner][1],
				solid, radius - 1.0f, color, color, segments);
		}
		/* (the curve's last pixel blended to nothing, inside the radius) */
		menu_shape_corner(white, edged ? NULL : texture, pixels, center_x, center_y, sides[corner][0],
			sides[corner][1], radius - 1.0f, radius, rim, clear, segments);
	}
}

/* port: a box as menu_shape_rounded draws it, but only the corners in
round rounded (1 its top left, 2 top right, 4 bottom right, 8 bottom left;
the others square) and only the sides in sides edged (1 its top, 2 right, 4
bottom, 8 left): a tab open at one end (GOAT H1's Settings' focused plate,
which runs into its panel: port/linux/game/menu_screen_tall.inc). A rounded
corner is edged round whole, its two sides edged */
static void menu_shape_open(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color, unsigned short round,
	unsigned short sides)
{
	static real const corners[4][2] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
	boolean edged = edge > 0.0f && (color >> 24) != 0 && sides != 0;
	pixel32 rim = edged ? color : fill;
	pixel32 clear = rim & 0x00FFFFFFUL;
	real solid;
	short segments, corner;

	radius = MIN(radius, floorf(MIN(x1 - x0, y1 - y0) / 2.0f));
	if (edged)
		radius = MAX(radius, edge + 1.0f);
	else
		edge = 0.0f;
	radius = MAX(radius, 0.0f);
	if (x1 - x0 < 2.0f * radius || y1 - y0 < 2.0f * radius || x1 <= x0 || y1 <= y0)
		return;
	segments = (short)MAX(2, MIN(8, (long)(radius / 2.0f)));
	solid = edged ? radius - edge : MAX(radius - 1.0f, 0.0f);

	menu_shape_rectangle(white, texture, pixels, x0, y0 + radius, x1, y1 - radius, fill, fill);
	menu_shape_rectangle(white, texture, pixels, x0 + radius, y0, x1 - radius, y0 + radius, fill, fill);
	menu_shape_rectangle(white, texture, pixels, x0 + radius, y1 - radius, x1 - radius, y1, fill, fill);
	if (edged)
	{
		if (sides & 1)
			menu_shape_rectangle(white, NULL, pixels, x0 + radius, y0, x1 - radius, y0 + edge, color, color);
		if (sides & 4)
			menu_shape_rectangle(white, NULL, pixels, x0 + radius, y1 - edge, x1 - radius, y1, color, color);
		if (sides & 8)
			menu_shape_rectangle(white, NULL, pixels, x0, y0 + radius, x0 + edge, y1 - radius, color, color);
		if (sides & 2)
			menu_shape_rectangle(white, NULL, pixels, x1 - edge, y0 + radius, x1, y1 - radius, color, color);
	}
	for (corner = 0; corner < 4 && radius > 0.0f; corner++)
	{
		real side_x = corners[corner][0], side_y = corners[corner][1];
		real center_x = side_x < 0.0f ? x0 + radius : x1 - radius;
		real center_y = side_y < 0.0f ? y0 + radius : y1 - radius;

		if (!(round & (1 << corner)))
		{
			/* (a square corner: its cell filled, edged along its sides that
			are, the across side's edge over the along side's) */
			real cell_x0 = side_x < 0.0f ? x0 : x1 - radius, cell_x1 = cell_x0 + radius;
			real cell_y0 = side_y < 0.0f ? y0 : y1 - radius, cell_y1 = cell_y0 + radius;
			boolean across = edged && (sides & (side_y < 0.0f ? 1 : 4)) != 0;
			boolean along = edged && (sides & (side_x < 0.0f ? 8 : 2)) != 0;
			real top = cell_y0 + (across && side_y < 0.0f ? edge : 0.0f);
			real bottom = cell_y1 - (across && side_y > 0.0f ? edge : 0.0f);

			menu_shape_rectangle(white, texture, pixels, cell_x0 + (along && side_x < 0.0f ? edge : 0.0f), top,
				cell_x1 - (along && side_x > 0.0f ? edge : 0.0f), bottom, fill, fill);
			if (across)
				menu_shape_rectangle(white, NULL, pixels, cell_x0, side_y < 0.0f ? cell_y0 : cell_y1 - edge, cell_x1,
					side_y < 0.0f ? cell_y0 + edge : cell_y1, color, color);
			if (along)
				menu_shape_rectangle(white, NULL, pixels, side_x < 0.0f ? cell_x0 : cell_x1 - edge, top,
					side_x < 0.0f ? cell_x0 + edge : cell_x1, bottom, color, color);
			continue;
		}
		menu_shape_corner(white, texture, pixels, center_x, center_y, side_x, side_y, 0.0f, solid, fill, fill,
			segments);
		if (edged)
		{
			if (solid >= 1.0f)
				menu_shape_corner(white, NULL, pixels, center_x, center_y, side_x, side_y, solid - 1.0f, solid,
					color & 0x00FFFFFFUL, color, segments);
			menu_shape_corner(white, NULL, pixels, center_x, center_y, side_x, side_y, solid, radius - 1.0f, color,
				color, segments);
		}
		menu_shape_corner(white, edged ? NULL : texture, pixels, center_x, center_y, side_x, side_y, radius - 1.0f,
			radius, rim, clear, segments);
	}
}

/* a triangle in the display's pixels, filled, its sides blended to nothing
over a pixel past them (as a glyph's edges are); each quadrilateral's
corners turning as the rectangles' do, which the renderer may cull
otherwise, whichever way its corners were given */
static void menu_shape_triangle_pixels(struct bitmap_data *white, real pixels, real const x[3], real const y[3],
	pixel32 color)
{
	real turn = (x[1] - x[0]) * (y[2] - y[0]) - (y[1] - y[0]) * (x[2] - x[0]);
	pixel32 clear = color & 0x00FFFFFFUL;
	short order[3], side;
	real qx[4], qy[4];
	pixel32 colors[4];

	if (turn == 0.0f)
		return;
	/* (its corners in the rectangles' turn: a positive cross product) */
	order[0] = 0;
	order[1] = (short)(turn > 0.0f ? 1 : 2);
	order[2] = (short)(turn > 0.0f ? 2 : 1);
	/* (the fill: a quadrilateral of its last corner twice) */
	qx[0] = x[order[0]]; qy[0] = y[order[0]];
	qx[1] = x[order[1]]; qy[1] = y[order[1]];
	qx[2] = x[order[2]]; qy[2] = y[order[2]];
	qx[3] = x[order[2]]; qy[3] = y[order[2]];
	colors[0] = colors[1] = colors[2] = colors[3] = color;
	menu_shape_quad(white, NULL, pixels, qx, qy, colors);
	/* (each side's pixel past it, from its colour to none) */
	for (side = 0; side < 3; side++)
	{
		short from = order[side], to = order[(side + 1) % 3];
		real dx = x[to] - x[from], dy = y[to] - y[from];
		real length = sqrtf(dx * dx + dy * dy);
		real out_x, out_y;

		if (length <= 0.0f)
			continue;
		/* (outward: left of the way round, the y axis down) */
		out_x = dy / length;
		out_y = -dx / length;
		qx[0] = x[from] + out_x; qy[0] = y[from] + out_y;
		qx[1] = x[to] + out_x; qy[1] = y[to] + out_y;
		qx[2] = x[to]; qy[2] = y[to];
		qx[3] = x[from]; qy[3] = y[from];
		colors[0] = colors[1] = clear;
		colors[2] = colors[3] = color;
		menu_shape_quad(white, NULL, pixels, qx, qy, colors);
	}
}

/* a position in the screen's units as the display's pixel edge nearest it */
static real menu_shape_pixel_edge(real units, real pixels)
{
	return floorf((units - MENU_SHAPE_PIXEL_ORIGIN) * pixels + 0.5f);
}

/* ---------- public code */

/* the display's pixels for each of the screen's units (1 at least) */
real menu_shape_pixels(void)
{
	real pixels = halo_screen_pixel_scale();

	return pixels > 0.0f ? pixels : 1.0f;
}

/* a box in the display's pixels (its sides on their edges), its corners
rounded by radius pixels: filled, edged edge pixels wide (none for 0, or
a colour of no alpha), the curves' edges blended over their last pixel
(menu_shape_rounded) */
void menu_shape_rounded_box_pixels(
	real x0,
	real y0,
	real x1,
	real y1,
	real radius,
	real edge,
	pixel32 fill,
	pixel32 color)
{
	struct bitmap_data *white = menu_shape_white();

	if (!white)
		return;
	menu_shape_rounded(white, NULL, menu_shape_pixels(), x0, y0, x1, y1, radius, edge, fill, color);
}

/* a box in the screen's units (x from the menus' 640's left, which a wide
screen reaches past), its corners rounded by radius units, edged edge
units wide: its sides on the display's pixels' edges, the edge as wide on
every side, both whole pixels */
void menu_shape_rounded_box(
	real x0,
	real y0,
	real x1,
	real y1,
	real radius,
	real edge,
	pixel32 fill,
	pixel32 color)
{
	real pixels = menu_shape_pixels();

	menu_shape_rounded_box_pixels(
		menu_shape_pixel_edge(x0, pixels),
		menu_shape_pixel_edge(y0, pixels),
		menu_shape_pixel_edge(x1, pixels),
		menu_shape_pixel_edge(y1, pixels),
		floorf(radius * pixels + 0.5f),
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f,
		fill,
		color);
}

/* a box in the screen's units, as menu_shape_rounded_box draws it, its fill
shaded from top at its top to bottom at its bottom */
void menu_shape_shaded_box(
	real x0,
	real y0,
	real x1,
	real y1,
	real radius,
	real edge,
	pixel32 top,
	pixel32 bottom,
	pixel32 color)
{
	struct bitmap_data *white = menu_shape_white();
	struct menu_shape_texture shade;
	real pixels = menu_shape_pixels();

	if (!white)
		return;
	csmemset(&shade, 0, sizeof(shade));
	shade.x0 = menu_shape_pixel_edge(x0, pixels);
	shade.y0 = menu_shape_pixel_edge(y0, pixels);
	shade.x1 = menu_shape_pixel_edge(x1, pixels);
	shade.y1 = menu_shape_pixel_edge(y1, pixels);
	shade.top = top;
	shade.bottom = bottom;
	if (shade.x1 <= shade.x0 || shade.y1 <= shade.y0)
		return;
	menu_shape_rounded(white, &shade, pixels, shade.x0, shade.y0, shade.x1, shade.y1, floorf(radius * pixels + 0.5f),
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f, 0xFFFFFFFFUL, color);
}

/* a picture (a frame's texture, from u0, v0 at its top left to u1, v1 at
its bottom right) drawn over a box in the screen's units, its corners cut
round by radius units, the curves' edges blended over their last pixel:
its own corners never show past them, and nothing is drawn over them (the
campaign's mission pictures, issue 687: a picture of what is around a
square one's corners drawn over them showed it through, and missed where
the picture moved). The color tints and fades it, as a widget's picture */
void menu_shape_rounded_picture(
	struct bitmap_data *bitmap,
	real x0,
	real y0,
	real x1,
	real y1,
	real u0,
	real v0,
	real u1,
	real v1,
	real radius,
	pixel32 color)
{
	struct menu_shape_texture texture;
	real pixels = menu_shape_pixels();

	if (!bitmap)
		return;
	texture.bitmap = bitmap;
	texture.x0 = menu_shape_pixel_edge(x0, pixels);
	texture.y0 = menu_shape_pixel_edge(y0, pixels);
	texture.x1 = menu_shape_pixel_edge(x1, pixels);
	texture.y1 = menu_shape_pixel_edge(y1, pixels);
	texture.u0 = u0;
	texture.v0 = v0;
	texture.u1 = u1;
	texture.v1 = v1;
	texture.top = texture.bottom = 0xFFFFFFFFUL;
	texture.plasma = FALSE;
	if (texture.x1 <= texture.x0 || texture.y1 <= texture.y0)
		return;
	menu_shape_rounded(NULL, &texture, pixels, texture.x0, texture.y0, texture.x1, texture.y1,
		floorf(radius * pixels + 0.5f), 0.0f, color, 0);
}

/* a band in the screen's units, its colour top at its top shading to
bottom at its bottom, its sides on the display's pixels' edges */
void menu_shape_band(
	real x0,
	real y0,
	real x1,
	real y1,
	pixel32 top,
	pixel32 bottom)
{
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();

	if (!white)
		return;
	menu_shape_rectangle(white, NULL, pixels, menu_shape_pixel_edge(x0, pixels), menu_shape_pixel_edge(y0, pixels),
		menu_shape_pixel_edge(x1, pixels), menu_shape_pixel_edge(y1, pixels), top, bottom);
}

/* a triangle in the screen's units (a spinner's arrow), its corners in the
display's pixels where they fall (not on their edges: a point's place is
its own), its sides blended over a pixel */
void menu_shape_triangle(
	real x0,
	real y0,
	real x1,
	real y1,
	real x2,
	real y2,
	pixel32 color)
{
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();
	real x[3], y[3];

	if (!white || !(color >> 24))
		return;
	x[0] = (x0 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	y[0] = (y0 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	x[1] = (x1 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	y[1] = (y1 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	x[2] = (x2 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	y[2] = (y2 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	menu_shape_triangle_pixels(white, pixels, x, y, color);
}

/* a text field's caret: a bar from x, width units wide (a pixel at least),
from y0 to y1, in the text's units (drawn as the text is, scaled by
rasterizer_text_set_scale about its origin), its sides on the display's
pixels' edges, over the text's drop shadow (a unit down and right, black) */
void menu_shape_caret(
	real x,
	real y0,
	real y1,
	real width,
	pixel32 color)
{
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();
	real scale, origin_x, origin_y, left, right, top, bottom, shadow;
	pixel32 dark = color & 0xFF000000UL;

	if (!white || y1 <= y0)
		return;
	rasterizer_text_get_scale(&scale, &origin_x, &origin_y);
	left = menu_shape_pixel_edge(origin_x + (x - origin_x) * scale, pixels);
	right = MAX(menu_shape_pixel_edge(origin_x + (x + width - origin_x) * scale, pixels), left + 1.0f);
	top = menu_shape_pixel_edge(origin_y + (y0 - origin_y) * scale, pixels);
	bottom = menu_shape_pixel_edge(origin_y + (y1 - origin_y) * scale, pixels);
	shadow = MAX(floorf(scale * pixels + 0.5f), 1.0f);
	menu_shape_rectangle(white, NULL, pixels, left + shadow, top + shadow, right + shadow, bottom + shadow, dark, dark);
	menu_shape_rectangle(white, NULL, pixels, left, top, right, bottom, color, color);
}

/* port: a box in the screen's units, as menu_shape_rounded_box places it,
only the corners in round rounded and the sides in sides edged
(menu_shape_open) */
void menu_shape_open_box(
	real x0,
	real y0,
	real x1,
	real y1,
	real radius,
	real edge,
	pixel32 fill,
	pixel32 color,
	unsigned short round,
	unsigned short sides)
{
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();

	if (!white)
		return;
	menu_shape_open(white, NULL, pixels, menu_shape_pixel_edge(x0, pixels), menu_shape_pixel_edge(y0, pixels),
		menu_shape_pixel_edge(x1, pixels), menu_shape_pixel_edge(y1, pixels), floorf(radius * pixels + 0.5f),
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f, fill, color, round, sides);
}

/* port: a picture as menu_shape_rounded_picture draws it, only the corners
in round cut round (menu_shape_open) */
void menu_shape_open_picture(
	struct bitmap_data *bitmap,
	real x0,
	real y0,
	real x1,
	real y1,
	real u0,
	real v0,
	real u1,
	real v1,
	real radius,
	pixel32 color,
	unsigned short round)
{
	struct menu_shape_texture texture;
	real pixels = menu_shape_pixels();

	if (!bitmap)
		return;
	texture.bitmap = bitmap;
	texture.x0 = menu_shape_pixel_edge(x0, pixels);
	texture.y0 = menu_shape_pixel_edge(y0, pixels);
	texture.x1 = menu_shape_pixel_edge(x1, pixels);
	texture.y1 = menu_shape_pixel_edge(y1, pixels);
	texture.u0 = u0;
	texture.v0 = v0;
	texture.u1 = u1;
	texture.v1 = v1;
	texture.top = texture.bottom = 0xFFFFFFFFUL;
	texture.plasma = FALSE;
	if (texture.x1 <= texture.x0 || texture.y1 <= texture.y0)
		return;
	menu_shape_open(NULL, &texture, pixels, texture.x0, texture.y0, texture.x1, texture.y1,
		floorf(radius * pixels + 0.5f), 0.0f, color, 0, round, 0);
}

/* port: a frame of a loaded bitmap tag of the name ('bitm'; a menu
<bitmap>'s, "pc\\" and its name: port/linux/game/menu_tags.c), to draw
with menu_shape_rounded_picture: NULL if it has none (a vector element's
frame is drawn sharp at its size, port/linux/src/menu_files.c) */
struct bitmap_data *menu_shape_bitmap(char const *name, short frame)
{
	long index = tag_loaded('bitm', name);
	struct bitmap_group *group;

	if (index == NONE)
		return NULL;
	group = bitmap_group_get(index);
	if (!group || frame < 0 || frame >= group->bitmaps.count)
		return NULL;
	return TAG_BLOCK_GET_ELEMENT(&group->bitmaps, frame, struct bitmap_data);
}

/* port: a box as menu_shape_open_box draws it, its fill with the menus'
plasma (menu_shape_plasma); its edge without */
void menu_shape_plasma_box(
	real x0,
	real y0,
	real x1,
	real y1,
	real radius,
	real edge,
	pixel32 fill,
	pixel32 color,
	unsigned short round,
	unsigned short sides)
{
	struct bitmap_data *white = menu_shape_white();
	struct menu_shape_texture plasma;
	real pixels = menu_shape_pixels();

	if (!white)
		return;
	csmemset(&plasma, 0, sizeof(plasma));
	plasma.x0 = menu_shape_pixel_edge(x0, pixels);
	plasma.y0 = menu_shape_pixel_edge(y0, pixels);
	plasma.x1 = menu_shape_pixel_edge(x1, pixels);
	plasma.y1 = menu_shape_pixel_edge(y1, pixels);
	plasma.top = plasma.bottom = 0xFFFFFFFFUL;
	plasma.plasma = TRUE;
	if (plasma.x1 <= plasma.x0 || plasma.y1 <= plasma.y0)
		return;
	menu_shape_open(white, &plasma, pixels, plasma.x0, plasma.y0, plasma.x1, plasma.y1, floorf(radius * pixels + 0.5f),
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f, fill, color, round, sides);
}

/* port: a soft glow about a box in the screen's units, color's red, green
and blue at each of count distances from the box's sides (outset, rising,
0 among them; less than 0: in from them, at most to the box's middle) at
that alpha, blended between them: rounded about the box's corners out past
it, a solid core inside the first (GOAT H1's title glow) */
void menu_shape_glow(
	real x0,
	real y0,
	real x1,
	real y1,
	pixel32 color,
	real const *outset,
	real const *alpha,
	short count)
{
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();
	real left = (x0 - MENU_SHAPE_PIXEL_ORIGIN) * pixels, top = (y0 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	real right = (x1 - MENU_SHAPE_PIXEL_ORIGIN) * pixels, bottom = (y1 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	real half = 0.5f * MIN(right - left, bottom - top);
	short index;

	if (!white || count < 2 || half <= 0.0f)
		return;
	for (index = 0; index + 1 < count; index++)
	{
		real d0 = MAX(outset[index] * pixels, -half), d1 = MAX(outset[index + 1] * pixels, -half);
		pixel32 c0 = (color & 0xFFFFFFUL) | ((pixel32)(alpha[index] * 255.0f + 0.5f) << 24);
		pixel32 c1 = (color & 0xFFFFFFUL) | ((pixel32)(alpha[index + 1] * 255.0f + 0.5f) << 24);
		real x[4], y[4];
		pixel32 colors[4];
		short segments = (short)MAX(6.0f, d1 / 2.0f);

		if (index == 0 && d0 > -half)
			menu_shape_rectangle(white, NULL, pixels, left - d0, top - d0, right + d0, bottom + d0, c0, c0);
		if (d1 <= d0)
			continue;
		if (d0 >= 0.0f)
		{
			menu_shape_rectangle(white, NULL, pixels, left, top - d1, right, top - d0, c1, c0);
			menu_shape_rectangle(white, NULL, pixels, left, bottom + d0, right, bottom + d1, c0, c1);
			x[0] = left - d1; x[1] = left - d0; x[2] = left - d0; x[3] = left - d1;
			y[0] = top; y[1] = top; y[2] = bottom; y[3] = bottom;
			colors[0] = c1; colors[1] = c0; colors[2] = c0; colors[3] = c1;
			menu_shape_quad(white, NULL, pixels, x, y, colors);
			x[0] = right + d0; x[1] = right + d1; x[2] = right + d1; x[3] = right + d0;
			colors[0] = c0; colors[1] = c1; colors[2] = c1; colors[3] = c0;
			menu_shape_quad(white, NULL, pixels, x, y, colors);
			menu_shape_corner(white, NULL, pixels, left, top, -1.0f, -1.0f, d0, d1, c0, c1, segments);
			menu_shape_corner(white, NULL, pixels, right, top, 1.0f, -1.0f, d0, d1, c0, c1, segments);
			menu_shape_corner(white, NULL, pixels, right, bottom, 1.0f, 1.0f, d0, d1, c0, c1, segments);
			menu_shape_corner(white, NULL, pixels, left, bottom, -1.0f, 1.0f, d0, d1, c0, c1, segments);
			continue;
		}
		/* (inside the box: its sides' bands mitred at its corners) */
		d1 = MIN(d1, 0.0f);
		x[0] = left - d1; y[0] = top - d1; x[1] = right + d1; y[1] = top - d1;
		x[2] = right + d0; y[2] = top - d0; x[3] = left - d0; y[3] = top - d0;
		colors[0] = colors[1] = c1; colors[2] = colors[3] = c0;
		menu_shape_quad(white, NULL, pixels, x, y, colors);
		x[0] = left - d0; y[0] = bottom + d0; x[1] = right + d0; y[1] = bottom + d0;
		x[2] = right + d1; y[2] = bottom + d1; x[3] = left - d1; y[3] = bottom + d1;
		colors[0] = colors[1] = c0; colors[2] = colors[3] = c1;
		menu_shape_quad(white, NULL, pixels, x, y, colors);
		x[0] = left - d1; y[0] = top - d1; x[1] = left - d0; y[1] = top - d0;
		x[2] = left - d0; y[2] = bottom + d0; x[3] = left - d1; y[3] = bottom + d1;
		colors[0] = c1; colors[1] = c0; colors[2] = c0; colors[3] = c1;
		menu_shape_quad(white, NULL, pixels, x, y, colors);
		x[0] = right + d0; y[0] = top - d0; x[1] = right + d1; y[1] = top - d1;
		x[2] = right + d1; y[2] = bottom + d1; x[3] = right + d0; y[3] = bottom + d0;
		colors[0] = c0; colors[1] = c1; colors[2] = c1; colors[3] = c0;
		menu_shape_quad(white, NULL, pixels, x, y, colors);
	}
}
