/*
STICK_ZONE_GEOMETRY.INC

Pure geometry for the Stick Test and its future Settings-row preview.
*/

#include <math.h>

/* the largest magnitude a game stick reading can have */
#define STICK_ZONE_TRAVEL 32767L
/* a rim sample must be at least ninety percent from the centre */
#define STICK_ZONE_RIM_LEAST 29490L

enum stick_zone_shape
{
	STICK_ZONE_SHAPE_AXIAL,
	STICK_ZONE_SHAPE_ROUND
};

struct stick_zone_axis_bars
{
	double x_start, x_end;
	double y_start, y_end;
};

struct stick_zone_rim
{
	long min_x, max_x, min_y, max_y;
	int have_sample, positive_x, negative_x, positive_y, negative_y;
};

/* clamp one stick coordinate without depending on engine helpers */
static long stick_zone_clamp(long value)
{
	if (value < -STICK_ZONE_TRAVEL)
		return -STICK_ZONE_TRAVEL;
	if (value > STICK_ZONE_TRAVEL)
		return STICK_ZONE_TRAVEL;
	return value;
}

/* resolve a look-stick shape setting: NULL and unfamiliar settings are Auto */
static enum stick_zone_shape stick_zone_shape(char const *setting, int modern_aim)
{
	if (setting != 0 && setting[0] == 'r' && setting[1] == 'o' && setting[2] == 'u' && setting[3] == 'n' && setting[4] == 'd' && setting[5] == 0)
		return STICK_ZONE_SHAPE_ROUND;
	if (setting != 0 && setting[0] == 'a' && setting[1] == 'x' && setting[2] == 'i' && setting[3] == 'a' && setting[4] == 'l' && setting[5] == 0)
		return STICK_ZONE_SHAPE_AXIAL;
	return modern_aim ? STICK_ZONE_SHAPE_ROUND : STICK_ZONE_SHAPE_AXIAL;
}

/* centre-to-reading horizontal and vertical bars, with menu y downward */
static void stick_zone_axis_bars(long x, long y, double radius, struct stick_zone_axis_bars *out)
{
	double x_value;
	double y_value;

	x_value = (double)stick_zone_clamp(x) * radius / (double)STICK_ZONE_TRAVEL;
	y_value = -(double)stick_zone_clamp(y) * radius / (double)STICK_ZONE_TRAVEL;
	out->x_start = x_value < 0.0 ? x_value : 0.0;
	out->x_end = x_value > 0.0 ? x_value : 0.0;
	out->y_start = y_value < 0.0 ? y_value : 0.0;
	out->y_end = y_value > 0.0 ? y_value : 0.0;
}

/* a trigger reading as a one-sided bar, with its input confined to a byte */
static double stick_zone_trigger_bar(long value, double length)
{
	if (value < 0L)
		value = 0L;
	if (value > 255L)
		value = 255L;
	return (double)value * length / 255.0;
}

/* a rest drift's ring radius in menu units */
static double stick_zone_drift_mark(long drift, double radius)
{
	if (drift < 0L)
		drift = 0L;
	if (drift > STICK_ZONE_TRAVEL)
		drift = STICK_ZONE_TRAVEL;
	return (double)drift * radius / (double)STICK_ZONE_TRAVEL;
}

/* make an empty rotate-the-stick accumulator */
static void stick_zone_rim_clear(struct stick_zone_rim *rim)
{
	rim->min_x = rim->max_x = rim->min_y = rim->max_y = 0L;
	rim->have_sample = rim->positive_x = rim->negative_x = rim->positive_y = rim->negative_y = 0;
}

/* add a sufficiently far reading and remember the four rim half-axes */
static void stick_zone_rim_add(struct stick_zone_rim *rim, long x, long y)
{
	double distance;

	x = stick_zone_clamp(x);
	y = stick_zone_clamp(y);
	distance = sqrt((double)x * (double)x + (double)y * (double)y);
	if (distance < (double)STICK_ZONE_RIM_LEAST)
		return;
	if (!rim->have_sample)
	{
		rim->min_x = rim->max_x = x;
		rim->min_y = rim->max_y = y;
		rim->have_sample = 1;
	}
	else
	{
		if (x < rim->min_x) rim->min_x = x;
		if (x > rim->max_x) rim->max_x = x;
		if (y < rim->min_y) rim->min_y = y;
		if (y > rim->max_y) rim->max_y = y;
	}
	if (x >= STICK_ZONE_RIM_LEAST) rim->positive_x = 1;
	if (x <= -STICK_ZONE_RIM_LEAST) rim->negative_x = 1;
	if (y >= STICK_ZONE_RIM_LEAST) rim->positive_y = 1;
	if (y <= -STICK_ZONE_RIM_LEAST) rim->negative_y = 1;
}

/* larger inferred centre displacement as a percentage of full stick travel */
static double stick_zone_rim_centre_error(struct stick_zone_rim const *rim)
{
	double x_error;
	double y_error;

	if (!rim->positive_x || !rim->negative_x || !rim->positive_y || !rim->negative_y)
		return -1.0;
	x_error = fabs((double)(rim->max_x + rim->min_x) / 2.0);
	y_error = fabs((double)(rim->max_y + rim->min_y) / 2.0);
	return (x_error > y_error ? x_error : y_error) * 100.0 / (double)STICK_ZONE_TRAVEL;
}

/* colour band for an inferred centre error */
static int stick_zone_rim_band(double error)
{
	if (error < 0.0)
		return -1;
	if (error < 3.0)
		return 0;
	if (error < 5.0)
		return 1;
	return 2;
}
