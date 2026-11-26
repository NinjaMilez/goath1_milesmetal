/*
GVP.H

GVP: the menus' vector art as a display list (tools/svg2gvp.py makes it from
SVG when the game is built; menu_vector.c draws it on plutovg's canvas), so
that no SVG parser runs in the game. Little-endian throughout; every record
4-byte aligned.

    header (32 bytes): "GVP2", u16 version 2, u16 header size 32, f32 width,
        f32 height (the picture's size, in its units), u32 records,
        u32 flags (GVP_NEEDS_BAKE), u32 body size, u32 reserved
    record: u8 op, u8 a, u16 b, u32 payload size (a multiple of 4), payload

    PATH    u32 commands, u32 coordinates, f32 matrix[6] (to the picture's
            units), the commands (u8 each, GVP_MOVE...GVP_CLOSE, padded to 4),
            the coordinates (f32)
    FILL    a: rule (0 non-zero, 1 even-odd); a paint. The PATH before.
    STROKE  a: join (miter, round, bevel), b: cap (butt, round, square);
            f32 width, f32 miter limit, u32 dashes, f32 dash offset, the
            dashes (f32); a paint. The PATH before (and its FILL, if any).
    LAYER   f32 opacity, u32 flags (GVP_LAYER_*), f32 blur x, blur y (its
            standard deviations, in the picture's units), f32 region x0, y0,
            x1, y1 (the blur's, in the picture's units); then any CLIP
            sections (their coverages multiply), a MASK section if
            GVP_LAYER_MASK, the layer's own records and END. Drawn apart,
            blurred, clipped, masked, then over what is under it at its
            opacity.
    CLIP    records drawn as coverage, to END
    MASK    a: 0 luminance, 1 alpha; b: 1 if bounded by f32 region x0, y0,
            x1, y1; records to END
    END     closes a LAYER, CLIP or MASK

    paint: u8 type (GVP_SOLID, GVP_LINEAR, GVP_RADIAL), u8 spread (pad,
        reflect, repeat), u16 stops; a solid's f32 r, g, b, a (straight);
        a linear's f32 x1, y1, x2, y2, a radial's cx, cy, r, fx, fy, fr, then
        f32 matrix[6] (to the path's space) and the stops (f32 offset, r, g,
        b, a)

gvp_open checks the whole of it before anything is drawn (sizes, values,
nesting no deeper than GVP_DEPTH, every section closed), so that what reads
it after need check nothing.
*/

#ifndef __HALO_LINUX_GVP_H
#define __HALO_LINUX_GVP_H

#define GVP_HEADER_SIZE 32
#define GVP_VERSION 2
/* the deepest layers nest */
#define GVP_DEPTH 16
/* the most stops a gradient has, dashes a stroke */
#define GVP_STOPS 64
#define GVP_DASHES 64
/* flags */
#define GVP_NEEDS_BAKE 1

enum
{
	GVP_PATH = 1,
	GVP_FILL,
	GVP_STROKE,
	GVP_LAYER,
	GVP_CLIP,
	GVP_MASK,
	GVP_END
};

enum
{
	GVP_MOVE,
	GVP_LINE,
	GVP_QUAD,
	GVP_CUBIC,
	GVP_CLOSE
};

enum
{
	GVP_SOLID = 1,
	GVP_LINEAR,
	GVP_RADIAL
};

#define GVP_LAYER_CLIP 1
#define GVP_LAYER_MASK 2
#define GVP_LAYER_BLUR 4
#define GVP_LAYER_REGION 8

typedef struct gvp_reader
{
	const unsigned char *at, *end;
} gvp_reader;

typedef struct gvp_record
{
	int op, a, b;
	const unsigned char *payload;
	unsigned long size;
} gvp_record;

typedef struct gvp_document
{
	float width, height;
	unsigned long records, flags;
	gvp_reader body;
} gvp_document;

typedef struct gvp_path
{
	unsigned long commands, coordinates;
	float matrix[6];
	const unsigned char *command;
	/* (the coordinates, read with gvp_float) */
	const unsigned char *coordinate;
} gvp_path;

typedef struct gvp_paint
{
	int type, spread, stops;
	/* a solid's colour; a gradient's geometry (4 or 6) and matrix */
	float color[4], geometry[6], matrix[6];
	/* (the stops: 5 floats each, read with gvp_float) */
	const unsigned char *stop;
} gvp_paint;

typedef struct gvp_stroke
{
	int join, cap, dashes;
	float width, miter, dash_offset, dash[GVP_DASHES];
	gvp_paint paint;
} gvp_stroke;

typedef struct gvp_layer
{
	float opacity, blur[2], region[4];
	unsigned long flags;
} gvp_layer;

/* whether data is a GVP picture (its magic) */
int gvp_is(const void *data, unsigned long size);
/* the picture checked whole and opened; 0 if it is not a well-formed GVP */
int gvp_open(const void *data, unsigned long size, gvp_document *document);
/* the next record; 0 at the reader's end */
int gvp_next(gvp_reader *reader, gvp_record *record);
/* past a section (its records to their END, which is read) */
void gvp_skip(gvp_reader *reader);

float gvp_float(const unsigned char *bytes);
unsigned long gvp_u32(const unsigned char *bytes);

/* a record's contents (records gvp_open checked) */
void gvp_read_path(const gvp_record *record, gvp_path *path);
void gvp_read_paint(const unsigned char *bytes, gvp_paint *paint);
void gvp_read_fill(const gvp_record *record, int *rule, gvp_paint *paint);
void gvp_read_stroke(const gvp_record *record, gvp_stroke *stroke);
void gvp_read_layer(const gvp_record *record, gvp_layer *layer);
/* a MASK's region (x0, y0, x1, y1); 0 if it is unbounded */
int gvp_read_mask(const gvp_record *record, float *region);

#endif
