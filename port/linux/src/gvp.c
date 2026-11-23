/*
GVP.C

The menus' GVP pictures read (gvp.h): checked whole when opened, then read
record by record by menu_vector.c.
*/

#include "gvp.h"

#include <math.h>
#include <string.h>

/* the payload's bytes a paint takes, before its stops */
#define PAINT_HEAD 4
#define SOLID_SIZE (PAINT_HEAD + 16)
#define LINEAR_SIZE (PAINT_HEAD + 40)
#define RADIAL_SIZE (PAINT_HEAD + 48)
#define STOP_SIZE 20

unsigned long gvp_u32(const unsigned char *bytes)
{
	return (unsigned long)bytes[0] | (unsigned long)bytes[1] << 8 | (unsigned long)bytes[2] << 16 |
		(unsigned long)bytes[3] << 24;
}

float gvp_float(const unsigned char *bytes)
{
	unsigned int word = (unsigned int)gvp_u32(bytes);
	float value;

	memcpy(&value, &word, sizeof(value));
	return value;
}

static unsigned int u16(const unsigned char *bytes)
{
	return (unsigned int)bytes[0] | (unsigned int)bytes[1] << 8;
}

int gvp_is(const void *data, unsigned long size)
{
	return data && size >= GVP_HEADER_SIZE && !memcmp(data, "GVP2", 4);
}

int gvp_next(gvp_reader *reader, gvp_record *record)
{
	unsigned long size;

	if (reader->end - reader->at < 8)
		return 0;
	size = gvp_u32(reader->at + 4);
	record->op = reader->at[0];
	record->a = reader->at[1];
	record->b = (int)u16(reader->at + 2);
	record->payload = reader->at + 8;
	record->size = size;
	reader->at += 8 + size;
	return 1;
}

void gvp_skip(gvp_reader *reader)
{
	gvp_record record;
	int depth = 1;

	while (depth && gvp_next(reader, &record))
	{
		if (record.op == GVP_END)
			depth--;
		else if (record.op == GVP_LAYER || record.op == GVP_CLIP || record.op == GVP_MASK)
			depth++;
	}
}

/* ---------- checking */

typedef struct check
{
	gvp_reader reader;
	unsigned long records;
} check;

static int finite_floats(const unsigned char *bytes, unsigned long count)
{
	unsigned long index;

	for (index = 0; index < count; index++)
	{
		float value = gvp_float(bytes + index * 4);

		if (!isfinite(value) || fabsf(value) > 1e7f)
			return 0;
	}
	return 1;
}

/* a paint at bytes, of at most size bytes: its size, 0 if it is bad */
static unsigned long paint_check(const unsigned char *bytes, unsigned long size)
{
	unsigned long head, stops, index;
	int type;

	if (size < PAINT_HEAD)
		return 0;
	type = bytes[0];
	stops = u16(bytes + 2);
	if (type == GVP_SOLID)
	{
		if (size < SOLID_SIZE || !finite_floats(bytes + PAINT_HEAD, 4))
			return 0;
		for (index = 0; index < 4; index++)
		{
			float value = gvp_float(bytes + PAINT_HEAD + index * 4);

			if (value < 0.0f || value > 1.0f)
				return 0;
		}
		return SOLID_SIZE;
	}
	if (type != GVP_LINEAR && type != GVP_RADIAL)
		return 0;
	head = type == GVP_LINEAR ? LINEAR_SIZE : RADIAL_SIZE;
	if (bytes[1] > 2 || stops < 2 || stops > GVP_STOPS || size < head + stops * STOP_SIZE)
		return 0;
	if (!finite_floats(bytes + PAINT_HEAD, (head - PAINT_HEAD) / 4 + stops * 5))
		return 0;
	if (type == GVP_RADIAL && (gvp_float(bytes + PAINT_HEAD + 8) <= 0.0f || gvp_float(bytes + PAINT_HEAD + 20) < 0.0f))
		return 0;
	for (index = 0; index < stops * 5; index++)
	{
		float value = gvp_float(bytes + head + index * 4);

		if (value < 0.0f || value > 1.0f)
			return 0;
		/* (the offsets in order) */
		if (index % 5 == 0 && index && value < gvp_float(bytes + head + (index - 5) * 4))
			return 0;
	}
	return head + stops * STOP_SIZE;
}

static int path_check(const gvp_record *record)
{
	static const unsigned char takes[5] = { 2, 2, 4, 6, 0 };
	unsigned long commands, coordinates, padded, index, total = 0;

	if (record->size < 32)
		return 0;
	commands = gvp_u32(record->payload);
	coordinates = gvp_u32(record->payload + 4);
	if (commands > record->size || coordinates > record->size / 4)
		return 0;
	padded = (commands + 3) & ~3UL;
	if (record->size != 32 + padded + coordinates * 4 || !finite_floats(record->payload + 8, 6))
		return 0;
	for (index = 0; index < commands; index++)
	{
		unsigned int command = record->payload[32 + index];

		if (command > GVP_CLOSE)
			return 0;
		total += takes[command];
	}
	return total == coordinates && finite_floats(record->payload + 32 + padded, coordinates);
}

static int stroke_check(const gvp_record *record)
{
	unsigned long dashes, used, index;

	if (record->a > 2 || record->b > 2 || record->size < 16 || !finite_floats(record->payload, 2) ||
		!finite_floats(record->payload + 12, 1))
		return 0;
	if (!(gvp_float(record->payload) > 0.0f) || gvp_float(record->payload + 4) < 1.0f)
		return 0;
	dashes = gvp_u32(record->payload + 8);
	if (dashes > GVP_DASHES || dashes % 2 || record->size < 16 + dashes * 4 ||
		!finite_floats(record->payload + 16, dashes))
		return 0;
	for (index = 0; index < dashes; index++)
	{
		if (gvp_float(record->payload + 16 + index * 4) < 0.0f)
			return 0;
	}
	used = paint_check(record->payload + 16 + dashes * 4, record->size - 16 - dashes * 4);
	return used && 16 + dashes * 4 + used <= record->size;
}

static int layer_check(const gvp_record *record)
{
	float opacity;

	if (record->size != 32 || !finite_floats(record->payload, 1) || !finite_floats(record->payload + 8, 6))
		return 0;
	opacity = gvp_float(record->payload);
	return opacity >= 0.0f && opacity <= 1.0f && gvp_float(record->payload + 8) >= 0.0f &&
		gvp_float(record->payload + 12) >= 0.0f && gvp_u32(record->payload + 4) < 16;
}

static int sequence_check(check *check, int depth, int closed);

/* a LAYER's sections and content */
static int layer_body_check(check *check, int depth, unsigned long flags)
{
	gvp_reader before;
	gvp_record record;
	int clips = 0, masks = 0;

	for (;;)
	{
		before = check->reader;
		if (!gvp_next(&check->reader, &record))
			return 0;
		check->records++;
		if (record.op == GVP_CLIP && !masks && record.size == 0)
		{
			clips++;
			if (!sequence_check(check, depth + 1, 1))
				return 0;
		}
		else if (record.op == GVP_MASK && !masks)
		{
			if (record.a > 1 || record.b > 1 || record.size != 16 || !finite_floats(record.payload, 4))
				return 0;
			masks++;
			if (!sequence_check(check, depth + 1, 1))
				return 0;
		}
		else
		{
			/* (the content: from this record) */
			check->reader = before;
			check->records--;
			break;
		}
	}
	if (!(flags & GVP_LAYER_CLIP) != !clips || !(flags & GVP_LAYER_MASK) != !masks)
		return 0;
	return sequence_check(check, depth + 1, 1);
}

/* records to an END (closed) or the body's end */
static int sequence_check(check *check, int depth, int closed)
{
	gvp_record record;
	int path = 0;

	if (depth > GVP_DEPTH)
		return 0;
	for (;;)
	{
		if (check->reader.at == check->reader.end)
			return !closed;
		if (check->reader.end - check->reader.at < 8 ||
			gvp_u32(check->reader.at + 4) > (unsigned long)(check->reader.end - check->reader.at - 8) ||
			gvp_u32(check->reader.at + 4) % 4)
			return 0;
		gvp_next(&check->reader, &record);
		check->records++;
		switch (record.op)
		{
		case GVP_PATH:
			if (!path_check(&record))
				return 0;
			path = 1;
			break;
		case GVP_FILL:
			if (path != 1 || record.a > 1 || record.b ||
				paint_check(record.payload, record.size) == 0)
				return 0;
			path = 2;
			break;
		case GVP_STROKE:
			if (!path || path == 3 || !stroke_check(&record))
				return 0;
			path = 3;
			break;
		case GVP_LAYER:
			if (!layer_check(&record) || !layer_body_check(check, depth, gvp_u32(record.payload + 4)))
				return 0;
			path = 0;
			break;
		case GVP_END:
			return closed;
		default:
			return 0;
		}
	}
}

int gvp_open(const void *data, unsigned long size, gvp_document *document)
{
	const unsigned char *bytes = data;
	unsigned long body;
	check check;

	if (!gvp_is(data, size) || u16(bytes + 4) != GVP_VERSION || u16(bytes + 6) != GVP_HEADER_SIZE)
		return 0;
	body = gvp_u32(bytes + 24);
	if (body != size - GVP_HEADER_SIZE || gvp_u32(bytes + 28) || !finite_floats(bytes + 8, 2))
		return 0;
	document->width = gvp_float(bytes + 8);
	document->height = gvp_float(bytes + 12);
	document->records = gvp_u32(bytes + 16);
	document->flags = gvp_u32(bytes + 20);
	document->body.at = bytes + GVP_HEADER_SIZE;
	document->body.end = bytes + size;
	if (!(document->width > 0.0f) || !(document->height > 0.0f))
		return 0;
	check.reader = document->body;
	check.records = 0;
	if (!sequence_check(&check, 0, 0))
		return 0;
	return check.records == document->records;
}

/* ---------- reading */

void gvp_read_path(const gvp_record *record, gvp_path *path)
{
	int index;

	path->commands = gvp_u32(record->payload);
	path->coordinates = gvp_u32(record->payload + 4);
	for (index = 0; index < 6; index++)
		path->matrix[index] = gvp_float(record->payload + 8 + index * 4);
	path->command = record->payload + 32;
	path->coordinate = record->payload + 32 + ((path->commands + 3) & ~3UL);
}

void gvp_read_paint(const unsigned char *bytes, gvp_paint *paint)
{
	int index, geometry;

	memset(paint, 0, sizeof(*paint));
	paint->type = bytes[0];
	paint->spread = bytes[1];
	paint->stops = (int)u16(bytes + 2);
	if (paint->type == GVP_SOLID)
	{
		for (index = 0; index < 4; index++)
			paint->color[index] = gvp_float(bytes + PAINT_HEAD + index * 4);
		return;
	}
	geometry = paint->type == GVP_LINEAR ? 4 : 6;
	for (index = 0; index < geometry; index++)
		paint->geometry[index] = gvp_float(bytes + PAINT_HEAD + index * 4);
	for (index = 0; index < 6; index++)
		paint->matrix[index] = gvp_float(bytes + PAINT_HEAD + (geometry + index) * 4);
	paint->stop = bytes + PAINT_HEAD + (geometry + 6) * 4;
}

void gvp_read_fill(const gvp_record *record, int *rule, gvp_paint *paint)
{
	*rule = record->a;
	gvp_read_paint(record->payload, paint);
}

void gvp_read_stroke(const gvp_record *record, gvp_stroke *stroke)
{
	int index;

	stroke->join = record->a;
	stroke->cap = record->b;
	stroke->width = gvp_float(record->payload);
	stroke->miter = gvp_float(record->payload + 4);
	stroke->dashes = (int)gvp_u32(record->payload + 8);
	stroke->dash_offset = gvp_float(record->payload + 12);
	for (index = 0; index < stroke->dashes; index++)
		stroke->dash[index] = gvp_float(record->payload + 16 + index * 4);
	gvp_read_paint(record->payload + 16 + stroke->dashes * 4, &stroke->paint);
}

void gvp_read_layer(const gvp_record *record, gvp_layer *layer)
{
	int index;

	layer->opacity = gvp_float(record->payload);
	layer->flags = gvp_u32(record->payload + 4);
	layer->blur[0] = gvp_float(record->payload + 8);
	layer->blur[1] = gvp_float(record->payload + 12);
	for (index = 0; index < 4; index++)
		layer->region[index] = gvp_float(record->payload + 16 + index * 4);
}

int gvp_read_mask(const gvp_record *record, float *region)
{
	int index;

	for (index = 0; index < 4; index++)
		region[index] = gvp_float(record->payload + index * 4);
	return record->b;
}
