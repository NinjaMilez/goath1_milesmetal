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

/* ---------- definitions */

/* port: an arc of a path (menu_shape_plasma_path) */
struct menu_shape_arc
{
	real x, y, radius, from, to;
};

/* ---------- prototypes */

void menu_shape_open_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color,
	unsigned short round);
struct bitmap_data *menu_shape_bitmap(char const *name, short frame);
void menu_shape_glow(real x0, real y0, real x1, real y1, pixel32 color, real const *outset, real const *alpha,
	short count);
void menu_shape_plasma_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color,
	unsigned short round);
void menu_shape_plasma_path(struct menu_shape_arc const *arcs, short count, real edge, pixel32 fill, pixel32 color);
real menu_shape_pixel_at(real units);
real menu_shape_pixel_length(real units);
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
void menu_shape_revert(real cx, real cy, real radius, real line, pixel32 color);
void menu_shape_pin(real cx, real cy, real radius, real line, pixel32 fill, pixel32 color);
real menu_shape_pixels(void);
void menu_shape_cut_set(real const *cut);
boolean menu_shape_cut_get(real *cut);
void menu_shape_cut_across_set(real const *cut);
void menu_shape_cut_fade_set(real const *fade);
void menu_shape_cut_across_fade_set(real const *fade);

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
/* port: (the band across it is cut to too, left and right in its units, a
strip of tabs' between the keys that step them: user 2026-11-24 item 8, the
current tab's folder cut there, not narrowed; not cut while none) */
static boolean menu_shape_cut_across_known = FALSE;
static real menu_shape_cut_across[2];
/* port: (how far in from the band's top and bottom, in its units, the shapes
fade in from nothing there: a row scrolled part past the rows window's
edge, user 2026-11-24 item 13; 0: no fade at that end) */
static real menu_shape_cut_fade[2];
/* port: (the same across, in from the band across's left and right: a tab
gliding part past the keys that step them, user 2026-11-24) */
static real menu_shape_cut_across_fade[2];

void menu_shape_cut_set(real const *cut)
{
	menu_shape_cut_known = cut != NULL;
	if (cut)
	{
		menu_shape_cut[0] = cut[0];
		menu_shape_cut[1] = cut[1];
	}
}

void menu_shape_cut_across_set(real const *cut)
{
	menu_shape_cut_across_known = cut != NULL;
	if (cut)
	{
		menu_shape_cut_across[0] = cut[0];
		menu_shape_cut_across[1] = cut[1];
	}
}

void menu_shape_cut_fade_set(real const *fade)
{
	menu_shape_cut_fade[0] = fade ? fade[0] : 0.0f;
	menu_shape_cut_fade[1] = fade ? fade[1] : 0.0f;
}

void menu_shape_cut_across_fade_set(real const *fade)
{
	menu_shape_cut_across_fade[0] = fade ? fade[0] : 0.0f;
	menu_shape_cut_across_fade[1] = fade ? fade[1] : 0.0f;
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

/* port: a convex polygon (count corners) drawn as quadrilaterals, from its
first corner */
static void menu_shape_polygon_drawn(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const *bx, real const *by, pixel32 const *bcolor, short count)
{
	short index;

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

/* port: a colour's alpha by along (0 to 1) */
static pixel32 menu_shape_faded(pixel32 color, real along)
{
	unsigned long alpha = (unsigned long)((real)(color >> 24) * along + 0.5f);

	return (pixel32)((color & 0x00FFFFFFUL) | MIN(alpha, 0xFFUL) << 24);
}

/* port: menu_shape_cut_side down (across FALSE) or across (TRUE: the
axes swapped, keep_below keeping the right) */
static short menu_shape_cut_axis(boolean across, real const *x, real const *y, pixel32 const *color, short count,
	real edge, boolean keep_below, real *out_x, real *out_y, pixel32 *out_color)
{
	return across ? menu_shape_cut_side(y, x, color, count, edge, keep_below, out_y, out_x, out_color) :
		menu_shape_cut_side(x, y, color, count, edge, keep_below, out_x, out_y, out_color);
}

/* port: a convex polygon within a band from low to high, down or across,
split where it fades in from the band's ends (fade_low and fade_high long,
0 for none: item 13, a row scrolled part past its window's edge, and a tab
gliding part past the keys): up to three pieces, the low end's fade, the
middle and the high end's, each one's corners' alpha by how far in they are;
how many pieces there are (a piece of no corners left out) */
static short menu_shape_fade_split(boolean across, real const *x, real const *y, pixel32 const *color, short count,
	real low, real high, real fade_low, real fade_high, real px[3][12], real py[3][12], pixel32 pc[3][12],
	short made[3])
{
	short piece, index, pieces = 0;

	if (fade_low + fade_high > high - low && fade_low + fade_high > 0.0f)
	{
		real part = (high - low) / (fade_low + fade_high);

		fade_low *= part;
		fade_high *= part;
	}
	for (piece = 0; piece < 3; piece++)
	{
		real cx[12], cy[12], dx[12], dy[12];
		pixel32 ccolor[12], dcolor[12];
		short n = count;

		if ((piece == 0 && fade_low <= 0.0f) || (piece == 2 && fade_high <= 0.0f))
			continue;
		for (index = 0; index < count; index++)
		{
			cx[index] = x[index];
			cy[index] = y[index];
			ccolor[index] = color[index];
		}
		/* (past the low end's fade, for the middle and the high end's) */
		if (piece > 0 && fade_low > 0.0f)
		{
			n = menu_shape_cut_axis(across, cx, cy, ccolor, n, low + fade_low, TRUE, dx, dy, dcolor);
			for (index = 0; index < n; index++)
			{
				cx[index] = dx[index];
				cy[index] = dy[index];
				ccolor[index] = dcolor[index];
			}
		}
		/* (short of the high end's fade, for the low end's and the middle) */
		if (piece < 2 && fade_high > 0.0f)
		{
			n = menu_shape_cut_axis(across, cx, cy, ccolor, n, high - fade_high, FALSE, dx, dy, dcolor);
			for (index = 0; index < n; index++)
			{
				cx[index] = dx[index];
				cy[index] = dy[index];
				ccolor[index] = dcolor[index];
			}
		}
		if (piece == 0)
		{
			n = menu_shape_cut_axis(across, cx, cy, ccolor, n, low + fade_low, FALSE, dx, dy, dcolor);
			for (index = 0; index < n; index++)
				dcolor[index] = menu_shape_faded(dcolor[index], ((across ? dx[index] : dy[index]) - low) / fade_low);
		}
		else if (piece == 2)
		{
			n = menu_shape_cut_axis(across, cx, cy, ccolor, n, high - fade_high, TRUE, dx, dy, dcolor);
			for (index = 0; index < n; index++)
				dcolor[index] = menu_shape_faded(dcolor[index], (high - (across ? dx[index] : dy[index])) / fade_high);
		}
		else
		{
			for (index = 0; index < n; index++)
			{
				dx[index] = cx[index];
				dy[index] = cy[index];
				dcolor[index] = ccolor[index];
			}
		}
		if (n < 3)
			continue;
		for (index = 0; index < n; index++)
		{
			px[pieces][index] = dx[index];
			py[pieces][index] = dy[index];
			pc[pieces][index] = dcolor[index];
		}
		made[pieces++] = n;
	}
	return pieces;
}

/* port: a convex polygon cut to the shapes' band down while there is one,
faded in from its ends where they fade, and drawn */
static void menu_shape_polygon_down(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const *x, real const *y, pixel32 const *color, short count)
{
	real ax[12], ay[12], bx[12], by[12], px[3][12], py[3][12];
	pixel32 acolor[12], bcolor[12], pc[3][12];
	real top, bottom;
	short made[3], pieces, piece;

	if (!menu_shape_cut_known)
	{
		menu_shape_polygon_drawn(white, texture, pixels, x, y, color, count);
		return;
	}
	/* (the band's edges on the pixel edges a box's own sides at them take,
	menu_shape_pixel_edge: M7 item 8, a folder's sides cut at the line under
	the tabs stood half a unit past its foot) */
	top = menu_shape_pixel_edge(menu_shape_cut[0], pixels);
	bottom = menu_shape_pixel_edge(menu_shape_cut[1], pixels);
	count = menu_shape_cut_side(x, y, color, count, top, TRUE, ax, ay, acolor);
	count = menu_shape_cut_side(ax, ay, acolor, count, bottom, FALSE, bx, by, bcolor);
	if (menu_shape_cut_fade[0] <= 0.0f && menu_shape_cut_fade[1] <= 0.0f)
	{
		menu_shape_polygon_drawn(white, texture, pixels, bx, by, bcolor, count);
		return;
	}
	pieces = menu_shape_fade_split(FALSE, bx, by, bcolor, count, top, bottom, menu_shape_cut_fade[0] * pixels,
		menu_shape_cut_fade[1] * pixels, px, py, pc, made);
	for (piece = 0; piece < pieces; piece++)
		menu_shape_polygon_drawn(white, texture, pixels, px[piece], py[piece], pc[piece], made[piece]);
}

/* a quadrilateral, cut to the shapes' band while there is one, and across
it while there is that (what is left of it drawn as quadrilaterals, from its
first corner); faded in from either band's ends where they fade (the part
within a fade split off, its corners' alpha by how far in they are:
menu_shape_fade_split) */
static void menu_shape_quad(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const x[4], real const y[4], pixel32 const color[4])
{
	real ax[12], ay[12], bx[12], by[12], px[3][12], py[3][12];
	pixel32 acolor[12], bcolor[12], pc[3][12];
	real left, right;
	short count, index, made[3], pieces, piece;

	if (!menu_shape_cut_known && !menu_shape_cut_across_known)
	{
		menu_shape_quad_drawn(white, texture, pixels, x, y, color);
		return;
	}
	count = 4;
	for (index = 0; index < 4; index++)
	{
		bx[index] = x[index];
		by[index] = y[index];
		bcolor[index] = color[index];
	}
	/* (across: as down, the axes swapped) */
	if (!menu_shape_cut_across_known)
	{
		menu_shape_polygon_down(white, texture, pixels, bx, by, bcolor, count);
		return;
	}
	left = menu_shape_pixel_edge(menu_shape_cut_across[0], pixels);
	right = menu_shape_pixel_edge(menu_shape_cut_across[1], pixels);
	count = menu_shape_cut_axis(TRUE, bx, by, bcolor, count, left, TRUE, ax, ay, acolor);
	count = menu_shape_cut_axis(TRUE, ax, ay, acolor, count, right, FALSE, bx, by, bcolor);
	if (menu_shape_cut_across_fade[0] <= 0.0f && menu_shape_cut_across_fade[1] <= 0.0f)
	{
		menu_shape_polygon_down(white, texture, pixels, bx, by, bcolor, count);
		return;
	}
	pieces = menu_shape_fade_split(TRUE, bx, by, bcolor, count, left, right, menu_shape_cut_across_fade[0] * pixels,
		menu_shape_cut_across_fade[1] * pixels, px, py, pc, made);
	for (piece = 0; piece < pieces; piece++)
		menu_shape_polygon_down(white, texture, pixels, px[piece], py[piece], pc[piece], made[piece]);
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

/* port: a shape's outline, one closed path in the display's pixels, from
which its fill, its edge and its blended rim are all drawn: every strip
along it shares its corners with the next, and the fill the strips' inner
side, so nothing is pieced and nothing meets at a seam (GOAT H1's rule:
one continuous path for each shape, no nine-slice; a box's corners, sides
and middle drawn apart left steps and dark pixels where they met). Its
corners turn as the rectangles' do (menu_shape_outline_close turns it) */
#define MENU_SHAPE_OUTLINE_MAXIMUM 384
/* (how far a corner's offset may reach, times the distance: its mitre) */
#define MENU_SHAPE_MITRE 4.0f
/* (a glow's corners, each a quarter round in this many steps) */
#define MENU_SHAPE_GLOW_STEPS 12
#define MENU_SHAPE_QUARTER_TURN 1.57079633f

struct menu_shape_outline
{
	short count;
	real x[MENU_SHAPE_OUTLINE_MAXIMUM], y[MENU_SHAPE_OUTLINE_MAXIMUM];
};

static void menu_shape_outline_point(struct menu_shape_outline *outline, real x, real y)
{
	short last = (short)(outline->count - 1);

	if (outline->count && fabsf(x - outline->x[last]) < 0.001f && fabsf(y - outline->y[last]) < 0.001f)
		return;
	if (outline->count >= MENU_SHAPE_OUTLINE_MAXIMUM)
		return;
	outline->x[outline->count] = x;
	outline->y[outline->count++] = y;
}

/* an arc about a centre (radius 0: the centre alone) from angle a0 to a1
(radians, the y axis down: 0 to the right, a quarter turn down), in steps
whose chords keep within a tenth of a pixel of the curve */
static void menu_shape_outline_arc(struct menu_shape_outline *outline, real cx, real cy, real radius, real a0,
	real a1)
{
	real sweep = fabsf(a1 - a0);
	short steps, step;

	if (radius <= 0.0f || sweep <= 0.0f)
	{
		menu_shape_outline_point(outline, cx + radius * cosf(a0), cy + radius * sinf(a0));
		return;
	}
	steps = (short)MAX(MIN((long)ceilf(sweep / (2.0f * acosf(MAX(1.0f - 0.1f / radius, 0.0f)))), 32), 1);
	for (step = 0; step <= steps; step++)
	{
		real angle = a0 + (a1 - a0) * (real)step / (real)steps;

		menu_shape_outline_point(outline, cx + radius * cosf(angle), cy + radius * sinf(angle));
	}
}

/* the outline closed (its last corner not its first again) and turned as
the rectangles' corners are (a positive area, the y axis down); FALSE if
it encloses nothing */
static boolean menu_shape_outline_close(struct menu_shape_outline *outline)
{
	real area = 0.0f;
	short index;

	while (outline->count > 1 && fabsf(outline->x[outline->count - 1] - outline->x[0]) < 0.001f &&
		fabsf(outline->y[outline->count - 1] - outline->y[0]) < 0.001f)
	{
		outline->count--;
	}
	if (outline->count < 3)
		return FALSE;
	for (index = 0; index < outline->count; index++)
	{
		short next = (short)((index + 1) % outline->count);

		area += outline->x[index] * outline->y[next] - outline->x[next] * outline->y[index];
	}
	if (fabsf(area) < 0.001f)
		return FALSE;
	if (area < 0.0f)
	{
		for (index = 0; index < outline->count / 2; index++)
		{
			short other = (short)(outline->count - 1 - index);
			real x = outline->x[index], y = outline->y[index];

			outline->x[index] = outline->x[other];
			outline->y[index] = outline->y[other];
			outline->x[other] = x;
			outline->y[other] = y;
		}
	}
	return TRUE;
}

/* the outline's corners moved distance in (less than 0: out), each along
its two sides' inward normals, mitred (MENU_SHAPE_MITRE at most) */
static void menu_shape_outline_offset(struct menu_shape_outline const *outline, real distance, real *x, real *y)
{
	short count = outline->count, index;

	for (index = 0; index < count; index++)
	{
		short previous = (short)((index + count - 1) % count), next = (short)((index + 1) % count);
		real ax = outline->x[index] - outline->x[previous], ay = outline->y[index] - outline->y[previous];
		real bx = outline->x[next] - outline->x[index], by = outline->y[next] - outline->y[index];
		real la = sqrtf(ax * ax + ay * ay), lb = sqrtf(bx * bx + by * by);
		real nx0, ny0, nx1, ny1, along;

		if (la <= 0.0f && lb <= 0.0f)
		{
			x[index] = outline->x[index];
			y[index] = outline->y[index];
			continue;
		}
		/* (inward: right of the way round, the y axis down) */
		nx0 = la > 0.0f ? -ay / la : -by / lb;
		ny0 = la > 0.0f ? ax / la : bx / lb;
		nx1 = lb > 0.0f ? -by / lb : nx0;
		ny1 = lb > 0.0f ? bx / lb : ny0;
		along = MAX(1.0f + nx0 * nx1 + ny0 * ny1, 2.0f / (MENU_SHAPE_MITRE * MENU_SHAPE_MITRE));
		x[index] = outline->x[index] + (nx0 + nx1) * distance / along;
		y[index] = outline->y[index] + (ny0 + ny1) * distance / along;
	}
}

/* a quadrilateral whichever way its corners turn, drawn as the rectangles'
turn (which the renderer may cull otherwise); nothing for none */
static void menu_shape_quad_turned(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const x[4], real const y[4], pixel32 const color[4])
{
	real area = 0.0f;
	short index;

	for (index = 0; index < 4; index++)
		area += x[index] * y[(index + 1) % 4] - x[(index + 1) % 4] * y[index];
	if (area > 0.0f)
		menu_shape_quad(white, texture, pixels, x, y, color);
	else if (area < 0.0f)
	{
		real rx[4], ry[4];
		pixel32 rcolor[4];

		for (index = 0; index < 4; index++)
		{
			rx[index] = x[(4 - index) % 4];
			ry[index] = y[(4 - index) % 4];
			rcolor[index] = color[(4 - index) % 4];
		}
		menu_shape_quad(white, texture, pixels, rx, ry, rcolor);
	}
}

static void menu_shape_fill_triangle(struct bitmap_data *white, struct menu_shape_texture const *texture,
	real pixels, real const *x, real const *y, short a, short b, short c, pixel32 color)
{
	real qx[4], qy[4];
	pixel32 colors[4];

	qx[0] = x[a]; qy[0] = y[a];
	qx[1] = x[b]; qy[1] = y[b];
	qx[2] = x[c]; qy[2] = y[c];
	qx[3] = x[c]; qy[3] = y[c];
	colors[0] = colors[1] = colors[2] = colors[3] = color;
	menu_shape_quad_turned(white, texture, pixels, qx, qy, colors);
}

/* whether a point is in a triangle (on its sides counting) */
static boolean menu_shape_inside(real px, real py, real ax, real ay, real bx, real by, real cx, real cy)
{
	real d0 = (bx - ax) * (py - ay) - (by - ay) * (px - ax);
	real d1 = (cx - bx) * (py - by) - (cy - by) * (px - bx);
	real d2 = (ax - cx) * (py - cy) - (ay - cy) * (px - cx);

	return d0 >= -0.0001f && d1 >= -0.0001f && d2 >= -0.0001f;
}

/* the inside of a closed path (count corners turning as the rectangles'),
in color (and the texture's): a fan where it is convex, else its ears cut
off one by one; every triangle sharing its sides with the next */
static void menu_shape_fill(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const *x, real const *y, short count, pixel32 color)
{
	static short ring[MENU_SHAPE_OUTLINE_MAXIMUM];
	boolean convex = TRUE;
	short left = count, index, guard = 0;

	if (count < 3 || !(color >> 24))
		return;
	for (index = 0; index < count && convex; index++)
	{
		short previous = (short)((index + count - 1) % count), next = (short)((index + 1) % count);

		convex = (x[index] - x[previous]) * (y[next] - y[index]) - (y[index] - y[previous]) * (x[next] - x[index]) >=
			-0.001f;
	}
	if (convex)
	{
		for (index = 1; index + 1 < count; index++)
			menu_shape_fill_triangle(white, texture, pixels, x, y, 0, index, (short)(index + 1), color);
		return;
	}
	for (index = 0; index < count; index++)
		ring[index] = index;
	while (left > 3 && guard++ < count * 2)
	{
		boolean cut = FALSE;
		short at;

		for (at = 0; at < left && !cut; at++)
		{
			short p = ring[(at + left - 1) % left], c = ring[at], n = ring[(at + 1) % left], other;
			real turn = (x[c] - x[p]) * (y[n] - y[c]) - (y[c] - y[p]) * (x[n] - x[c]);
			boolean ear = turn > 0.0f;

			if (fabsf(turn) <= 0.0001f)
				ear = TRUE;
			for (other = 0; ear && turn > 0.0001f && other < left; other++)
			{
				short o = ring[other];

				if (o == p || o == c || o == n || (x[o] == x[p] && y[o] == y[p]) || (x[o] == x[n] && y[o] == y[n]) ||
					(x[o] == x[c] && y[o] == y[c]))
				{
					continue;
				}
				ear = !menu_shape_inside(x[o], y[o], x[p], y[p], x[c], y[c], x[n], y[n]);
			}
			if (!ear)
				continue;
			/* (a corner on the line between its neighbours goes without a
			triangle) */
			if (turn > 0.0001f)
				menu_shape_fill_triangle(white, texture, pixels, x, y, p, c, n, color);
			for (other = at; other + 1 < left; other++)
				ring[other] = ring[other + 1];
			left--;
			cut = TRUE;
		}
		if (!cut)
			break;
	}
	for (index = 1; index + 1 < left; index++)
		menu_shape_fill_triangle(white, texture, pixels, x, y, ring[0], ring[index], ring[index + 1], color);
}

/* a strip between two of a path's offsets (as many corners each), from
a_color along the one to b_color along the other: each quadrilateral
sharing its sides with the next, none overlapping, no gap */
static void menu_shape_strip(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real const *ax, real const *ay, real const *bx, real const *by, short count, pixel32 a_color, pixel32 b_color)
{
	short index;

	if (!(a_color >> 24) && !(b_color >> 24))
		return;
	for (index = 0; index < count; index++)
	{
		short next = (short)((index + 1) % count);
		real x[4], y[4];
		pixel32 colors[4];

		x[0] = ax[index]; y[0] = ay[index];
		x[1] = ax[next]; y[1] = ay[next];
		x[2] = bx[next]; y[2] = by[next];
		x[3] = bx[index]; y[3] = by[index];
		colors[0] = colors[1] = a_color;
		colors[2] = colors[3] = b_color;
		menu_shape_quad_turned(white, texture, pixels, x, y, colors);
	}
}

/* a shape's outline drawn: filled with fill (and the texture's picture,
plasma or shade), edged edge pixels wide in color (none for 0, or a colour
of no alpha), its rim blended over the pixel about the outline (a side on
a pixel's edge sharp, a curve or a slope smooth; nothing past it), and the
edge's inner side blended into the fill as well */
static void menu_shape_outline_draw(struct bitmap_data *white, struct menu_shape_texture const *texture,
	real pixels, struct menu_shape_outline *outline, real edge, pixel32 fill, pixel32 color)
{
	static real ax[MENU_SHAPE_OUTLINE_MAXIMUM], ay[MENU_SHAPE_OUTLINE_MAXIMUM];
	static real bx[MENU_SHAPE_OUTLINE_MAXIMUM], by[MENU_SHAPE_OUTLINE_MAXIMUM];
	boolean edged = edge > 0.0f && (color >> 24) != 0;
	pixel32 rim = edged ? color : fill;
	short count;

	if (!menu_shape_outline_close(outline))
		return;
	count = outline->count;
	/* (the fill, to the edge's inner rim, or to the outline's) */
	menu_shape_outline_offset(outline, edged ? edge - 0.5f : 0.5f, ax, ay);
	menu_shape_fill(white, texture, pixels, ax, ay, count, fill);
	/* (the rim: from nothing half a pixel out to the edge's colour, or the
	fill's, half a pixel in) */
	menu_shape_outline_offset(outline, -0.5f, ax, ay);
	menu_shape_outline_offset(outline, 0.5f, bx, by);
	menu_shape_strip(white, edged ? NULL : texture, pixels, ax, ay, bx, by, count, rim & 0x00FFFFFFUL, rim);
	if (!edged)
		return;
	if (edge > 1.0f)
	{
		menu_shape_outline_offset(outline, edge - 0.5f, ax, ay);
		menu_shape_strip(white, NULL, pixels, bx, by, ax, ay, count, color, color);
	}
	else
	{
		short index;

		for (index = 0; index < count; index++)
		{
			ax[index] = bx[index];
			ay[index] = by[index];
		}
	}
	menu_shape_outline_offset(outline, edge + 0.5f, bx, by);
	menu_shape_strip(white, NULL, pixels, ax, ay, bx, by, count, color, color & 0x00FFFFFFUL);
}

/* a box's outline in the display's pixels: the corners in round (1 its
top left, 2 top right, 4 bottom right, 8 bottom left) rounded by radius,
the others square */
static void menu_shape_box_outline(struct menu_shape_outline *outline, real x0, real y0, real x1, real y1,
	real radius, unsigned short round)
{
	real quarter = MENU_SHAPE_QUARTER_TURN;
	real r0 = (round & 1) ? radius : 0.0f, r1 = (round & 2) ? radius : 0.0f;
	real r2 = (round & 4) ? radius : 0.0f, r3 = (round & 8) ? radius : 0.0f;

	outline->count = 0;
	menu_shape_outline_arc(outline, x0 + r0, y0 + r0, r0, 2.0f * quarter, 3.0f * quarter);
	menu_shape_outline_arc(outline, x1 - r1, y0 + r1, r1, 3.0f * quarter, 4.0f * quarter);
	menu_shape_outline_arc(outline, x1 - r2, y1 - r2, r2, 0.0f, quarter);
	menu_shape_outline_arc(outline, x0 + r3, y1 - r3, r3, quarter, 2.0f * quarter);
}

/* a box in the display's pixels (its sides on their edges, its corners'
radius whole pixels), only the corners in round rounded (1 its top left, 2
top right, 4 bottom right, 8 bottom left; 15 all), filled with fill (of a
picture's texture, or white) and edged edge pixels wide in color (none for
0): one path (menu_shape_outline_draw), everything inside the box */
static void menu_shape_open(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color, unsigned short round)
{
	static struct menu_shape_outline outline;
	boolean edged = edge > 0.0f && (color >> 24) != 0;
	real half = floorf(MIN(x1 - x0, y1 - y0) / 2.0f);

	if (x1 <= x0 || y1 <= y0)
		return;
	radius = MAX(MIN(radius, half), 0.0f);
	edge = edged ? MIN(edge, MAX(half - 1.0f, 1.0f)) : 0.0f;
	if (edged && round)
		radius = MIN(MAX(radius, edge + 1.0f), half);
	menu_shape_box_outline(&outline, x0, y0, x1, y1, radius, round);
	menu_shape_outline_draw(white, texture, pixels, &outline, edge, fill, color);
}

/* a box as menu_shape_open draws it, its corners all rounded */
static void menu_shape_rounded(struct bitmap_data *white, struct menu_shape_texture const *texture, real pixels,
	real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color)
{
	menu_shape_open(white, texture, pixels, x0, y0, x1, y1, radius, edge, fill, color, 15);
}

/* a triangle in the display's pixels, filled, its sides blended over the
pixel about them: one path (menu_shape_outline_draw) */
static void menu_shape_triangle_pixels(struct bitmap_data *white, real pixels, real const x[3], real const y[3],
	pixel32 color)
{
	static struct menu_shape_outline outline;
	short index;

	outline.count = 0;
	for (index = 0; index < 3; index++)
		menu_shape_outline_point(&outline, x[index], y[index]);
	menu_shape_outline_draw(white, NULL, pixels, &outline, 0.0f, color, 0);
}

/* port: a glow's path at a distance from a box's sides (more than 0: out,
round about its corners; less: in, mitred), the same corners at every
distance (4 * (MENU_SHAPE_GLOW_STEPS + 1)), so that the bands between them
share them */
static short menu_shape_glow_path(real left, real top, real right, real bottom, real distance, real *x, real *y)
{
	static real const corners[4][2] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
	real quarter = MENU_SHAPE_QUARTER_TURN;
	short corner, step, count = 0;

	for (corner = 0; corner < 4; corner++)
	{
		real cx = corners[corner][0] < 0.0f ? left : right, cy = corners[corner][1] < 0.0f ? top : bottom;
		real start = (real)((corner + 2) % 4) * quarter;

		for (step = 0; step <= MENU_SHAPE_GLOW_STEPS; step++)
		{
			real angle = start + quarter * (real)step / (real)MENU_SHAPE_GLOW_STEPS;

			x[count] = distance >= 0.0f ? cx + distance * cosf(angle) : cx + distance * corners[corner][0];
			y[count++] = distance >= 0.0f ? cy + distance * sinf(angle) : cy + distance * corners[corner][1];
		}
	}
	return count;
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

/* port: the revert arrow (user 2026-11-24 items 1, 2): an open ring about
cx, cy (the screen's units) line wide on radius, from its top round to the
right, under and up to its left, its head at the top pointing left (an
anticlockwise arrow); one closed path (outer arc, inner arc back, the head),
drawn as every shape is (menu_shape_outline_draw), its rim blended */
void menu_shape_revert(
	real cx,
	real cy,
	real radius,
	real line,
	pixel32 color)
{
	static struct menu_shape_outline outline;
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();
	real quarter = MENU_SHAPE_QUARTER_TURN;
	real x = (cx - MENU_SHAPE_PIXEL_ORIGIN) * pixels, y = (cy - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	real r = radius * pixels, w = line * pixels, wing = 1.4f * w;
	real outer = r + 0.5f * w, inner = r - 0.5f * w;

	if (!white || !(color >> 24) || inner <= 0.0f)
		return;
	outline.count = 0;
	/* (the top, -a quarter turn, round by the right and under to the left) */
	menu_shape_outline_arc(&outline, x, y, outer, -quarter, 2.0f * quarter);
	menu_shape_outline_arc(&outline, x, y, inner, 2.0f * quarter, -quarter);
	/* (the head: its inner wing, its point to the left, its outer wing) */
	menu_shape_outline_point(&outline, x, y - (r - wing));
	menu_shape_outline_point(&outline, x - 1.5f * wing, y - r);
	menu_shape_outline_point(&outline, x, y - (r + wing));
	menu_shape_outline_draw(white, NULL, pixels, &outline, 0.0f, color, 0);
}

/* port: a pin mark (GOAT H1's Settings' pins, user 2026-11-24 item 17): a
map pin, one path, its round head about cx and cy, radius units, its point
twice as far below; filled with fill, edged line units wide in color (none
for 0, or a colour of no alpha): filled pinned, edged alone not */
void menu_shape_pin(
	real cx,
	real cy,
	real radius,
	real line,
	pixel32 fill,
	pixel32 color)
{
	static struct menu_shape_outline outline;
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();
	real quarter = MENU_SHAPE_QUARTER_TURN;
	real x = (cx - MENU_SHAPE_PIXEL_ORIGIN) * pixels, y = (cy - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	real r = radius * pixels;
	/* (the point's lines tangent to the head: a sixth of a turn either side
	of straight down, as the point is twice the radius from its middle) */
	real side = 2.0f * quarter / 3.0f;

	if (!white || r <= 0.0f || (!(fill >> 24) && (!(color >> 24) || line <= 0.0f)))
		return;
	outline.count = 0;
	/* (from the head's lower left, round by the top to its lower right, then
	the point) */
	menu_shape_outline_arc(&outline, x, y, r, quarter + side, 5.0f * quarter - side);
	menu_shape_outline_point(&outline, x, y + 2.0f * r);
	menu_shape_outline_draw(white, NULL, pixels, &outline, line > 0.0f ? MAX(floorf(line * pixels + 0.5f), 1.0f) : 0.0f,
		fill, color);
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
only the corners in round rounded (menu_shape_open) */
void menu_shape_open_box(
	real x0,
	real y0,
	real x1,
	real y1,
	real radius,
	real edge,
	pixel32 fill,
	pixel32 color,
	unsigned short round)
{
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();

	if (!white)
		return;
	menu_shape_open(white, NULL, pixels, menu_shape_pixel_edge(x0, pixels), menu_shape_pixel_edge(y0, pixels),
		menu_shape_pixel_edge(x1, pixels), menu_shape_pixel_edge(y1, pixels), floorf(radius * pixels + 0.5f),
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f, fill, color, round);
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
		floorf(radius * pixels + 0.5f), 0.0f, color, 0, round);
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
	unsigned short round)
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
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f, fill, color, round);
}

/* port: a position in the screen's units as the display's pixel edge
nearest it, and a length as whole pixels (for a path's arcs:
menu_shape_plasma_path) */
real menu_shape_pixel_at(real units)
{
	return menu_shape_pixel_edge(units, menu_shape_pixels());
}

real menu_shape_pixel_length(real units)
{
	return floorf(units * menu_shape_pixels() + 0.5f);
}

/* port: a shape drawn as one path (GOAT H1's Settings' focused plate and
the panel it runs into, one outline: port/linux/game/menu_screen_tall.inc):
count arcs in turn, each about its centre by its radius (the display's
pixels; 0 for a corner) from angle from to to (radians, the y axis down),
the path straight between one's end and the next's start; filled with the
menus' plasma over fill and edged edge units wide in color, as
menu_shape_plasma_box draws a box */
void menu_shape_plasma_path(
	struct menu_shape_arc const *arcs,
	short count,
	real edge,
	pixel32 fill,
	pixel32 color)
{
	static struct menu_shape_outline outline;
	struct bitmap_data *white = menu_shape_white();
	struct menu_shape_texture plasma;
	real pixels = menu_shape_pixels();
	short index;

	if (!white || count < 1)
		return;
	outline.count = 0;
	for (index = 0; index < count; index++)
	{
		menu_shape_outline_arc(&outline, arcs[index].x, arcs[index].y, arcs[index].radius, arcs[index].from,
			arcs[index].to);
	}
	if (outline.count < 3)
		return;
	csmemset(&plasma, 0, sizeof(plasma));
	plasma.x0 = plasma.x1 = outline.x[0];
	plasma.y0 = plasma.y1 = outline.y[0];
	for (index = 1; index < outline.count; index++)
	{
		plasma.x0 = MIN(plasma.x0, outline.x[index]);
		plasma.x1 = MAX(plasma.x1, outline.x[index]);
		plasma.y0 = MIN(plasma.y0, outline.y[index]);
		plasma.y1 = MAX(plasma.y1, outline.y[index]);
	}
	plasma.top = plasma.bottom = 0xFFFFFFFFUL;
	plasma.plasma = TRUE;
	if (plasma.x1 <= plasma.x0 || plasma.y1 <= plasma.y0)
		return;
	menu_shape_outline_draw(white, &plasma, pixels, &outline,
		edge > 0.0f ? MAX(floorf(edge * pixels + 0.5f), 1.0f) : 0.0f, fill, color);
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
	static real ax[4 * (MENU_SHAPE_GLOW_STEPS + 1)], ay[4 * (MENU_SHAPE_GLOW_STEPS + 1)];
	static real bx[4 * (MENU_SHAPE_GLOW_STEPS + 1)], by[4 * (MENU_SHAPE_GLOW_STEPS + 1)];
	struct bitmap_data *white = menu_shape_white();
	real pixels = menu_shape_pixels();
	real left = (x0 - MENU_SHAPE_PIXEL_ORIGIN) * pixels, top = (y0 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	real right = (x1 - MENU_SHAPE_PIXEL_ORIGIN) * pixels, bottom = (y1 - MENU_SHAPE_PIXEL_ORIGIN) * pixels;
	real half = 0.5f * MIN(right - left, bottom - top);
	short index, points;

	if (!white || count < 2 || half <= 0.0f)
		return;
	/* (one path at each distance, the same corners at all of them: the core
	filled inside the first, each band a strip between two) */
	for (index = 0; index + 1 < count; index++)
	{
		real d0 = MAX(outset[index] * pixels, -half), d1 = MAX(outset[index + 1] * pixels, -half);
		pixel32 c0 = (color & 0xFFFFFFUL) | ((pixel32)(alpha[index] * 255.0f + 0.5f) << 24);
		pixel32 c1 = (color & 0xFFFFFFUL) | ((pixel32)(alpha[index + 1] * 255.0f + 0.5f) << 24);

		points = menu_shape_glow_path(left, top, right, bottom, d0, ax, ay);
		if (index == 0 && d0 > -half)
			menu_shape_fill(white, NULL, pixels, ax, ay, points, c0);
		if (d1 <= d0)
			continue;
		menu_shape_glow_path(left, top, right, bottom, d1, bx, by);
		menu_shape_strip(white, NULL, pixels, bx, by, ax, ay, points, c1, c0);
	}
}
