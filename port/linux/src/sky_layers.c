/*
SKY_LAYERS.C

Our own procedural replacements for ui.map's sky layers under the menu's
particle galaxy (sky_layers.h): the nebula in place of
sky\sky_x10\bitmaps\space, the stars in place of sky\space\bitmaps\stars and
the mask in place of sky\space\bitmaps\star mask. Each is a tileable function
of the layer's own coordinates, so the sky's mapping is kept, baked once into
an image when the menu loads (never evaluated per pixel per frame). The
functions and their values are the Galaxy-3D prototype's (layers.frag), fitted
to the retail layers' statistics, not their pixels: no bitmap pixels are
copied. display.menu_galaxy_contrast "raw" bakes no nebula, so the galaxy
shows against the black sky of the original painting rather than over the
faint haze the sky adds in the game.
*/

#include "sky_layers.h"
#include "../game/galaxy_sky.h" /* port: port/linux/game/galaxy_sky.c */
#include "platform.h"
#include "port_config.h"
#include "xgpu_images.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef HALO_VULKAN

/* the tiles' sizes: finer than the originals' (128, 256 and 64), as the sky
magnifies them (the nebula, soft, at twice: most of the bake's time) */
#define NEBULA_SIZE 256
#define STARS_SIZE 512
#define MASK_SIZE 256

/* the prototype's fitted values (Galaxy-3D runs/layers-u.json) */
#define STAR_CELLS 48
#define STAR_PROBABILITY 0.85f
#define STAR_B0 0.055f
#define STAR_ALPHA 1.3f
#define STAR_CORE 0.0021f
#define STAR_HALO 0.005f
#define STAR_HALO_GAIN 0.6f
#define STAR_HALO_THRESHOLD 4.0f
#define MASK_PERIOD 7
#define MASK_MEAN 0.365f
#define MASK_GAIN 1.3f
#define MASK_MAX 0.8f
#define NEBULA_PERIOD 2
#define NEBULA_GAIN 0.3f
#define NEBULA_WARP 1.0f
#define NEBULA_CONTRAST 3.0f
/* (the raw contrast's nebula: none, the painting's own black sky; the game's
haze adds about 2 of 255 there) */
#define NEBULA_GAIN_RAW 0.0f

static struct
{
	/* by contrast (game, raw): each baked once, kept, as a deleted image's
	last frames may still read its pixels */
	unsigned char *pixels[2][SKY_LAYER_COUNT];
	unsigned long size[SKY_LAYER_COUNT];
	unsigned long levels[SKY_LAYER_COUNT];
	unsigned int image[SKY_LAYER_COUNT];
	int raw;
	int chosen_said[SKY_LAYER_COUNT];
} layers;

static uint32_t layer_hash(uint32_t x, uint32_t y, uint32_t z)
{
	x = x * 1664525u + 1013904223u;
	y = y * 1664525u + 1013904223u;
	z = z * 1664525u + 1013904223u;
	x += y * z; y += z * x; z += x * y;
	x ^= x >> 16; y ^= y >> 16; z ^= z >> 16;
	x += y * z; y += z * x; z += x * y;
	return x ^ y ^ z;
}

static float h1(int cx, int cy, int period, uint32_t seed)
{
	int wx = ((cx % period) + period) % period, wy = ((cy % period) + period) % period;

	return (float)(layer_hash((uint32_t)wx, (uint32_t)wy, seed) & 0xffffffu) / 16777216.0f;
}

static float mixf(float a, float b, float t)
{
	return a + (b - a) * t;
}

static float smoothstepf(float e0, float e1, float x)
{
	float t = (x - e0) / (e1 - e0);

	t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
	return t * t * (3.0f - 2.0f * t);
}

/* periodic value noise, quintic fade */
static float vnoise(float x, float y, int period, uint32_t seed)
{
	float ix = floorf(x), iy = floorf(y), fx = x - ix, fy = y - iy;
	int cx = (int)ix, cy = (int)iy;
	float wx = fx * fx * fx * (fx * (fx * 6.0f - 15.0f) + 10.0f);
	float wy = fy * fy * fy * (fy * (fy * 6.0f - 15.0f) + 10.0f);
	float a = h1(cx, cy, period, seed), b = h1(cx + 1, cy, period, seed);
	float d = h1(cx, cy + 1, period, seed), e = h1(cx + 1, cy + 1, period, seed);

	return mixf(mixf(a, b, wx), mixf(d, e, wx), wy);
}

static float fbm(float u, float v, int period, uint32_t seed, int octaves)
{
	float value = 0.0f, amplitude = 0.5f, sum = 0.0f;
	int k;

	for (k = 0; k < octaves; k++)
	{
		value += amplitude * vnoise(u * (float)period, v * (float)period, period, seed + (uint32_t)k * 77u);
		sum += amplitude;
		amplitude *= 0.5f;
		period *= 2;
	}
	return value / sum;
}

static float layer_mask(float u, float v)
{
	float f = fbm(u, v, MASK_PERIOD, 11u, 4), m = MASK_MEAN + (f - 0.5f) * MASK_GAIN;

	return m < 0.0f ? 0.0f : m > MASK_MAX ? MASK_MAX : m;
}

static void layer_nebula(float u, float v, float gain, float rgb[3])
{
	int p = NEBULA_PERIOD;
	uint32_t s = 31u;
	float qx = fbm(u, v, p, s, 4), qy = fbm(u + 0.37f, v + 0.37f, p, s + 5u, 4);
	float wu = u + NEBULA_WARP * (qx - 0.5f) / (float)p, wv = v + NEBULA_WARP * (qy - 0.5f) / (float)p;
	float d = fbm(wu, wv, p, s + 9u, 6);
	float hue = fbm(wu + 0.11f, wv + 0.11f, p, s + 13u, 3);
	float fil = 1.0f - fabsf(2.0f * fbm(wu * 2.0f + 0.5f, wv * 2.0f + 0.5f, p, s + 17u, 4) - 1.0f);
	float dens = powf(smoothstepf(0.45f, 0.75f, d) * (0.1f + 0.9f * fbm(wu * 3.0f, wv * 3.0f, p, s + 23u, 4)) * 1.6f,
		NEBULA_CONTRAST);
	static float const blue[3] = { 0.36f, 0.48f, 1.0f }, mag[3] = { 0.62f, 0.16f, 0.55f }, org[3] = { 0.95f, 0.5f, 0.15f };
	float t = smoothstepf(0.25f, 0.55f, hue);
	float f10 = powf(fil, 10.0f) * smoothstepf(0.45f, 0.6f, d) * (1.0f - smoothstepf(0.3f, 0.6f, hue));
	int c;

	for (c = 0; c < 3; c++)
		rgb[c] = gain * dens * (mixf(mag[c], blue[c], t) + 0.6f * org[c] * f10);
}

static float layer_stars(float u, float v)
{
	float n = (float)STAR_CELLS, x = u * n, y = v * n, sum = 0.0f;
	int cx0 = (int)floorf(x), cy0 = (int)floorf(y), i, j;
	uint32_t s = 101u;

	for (j = -1; j <= 1; j++)
		for (i = -1; i <= 1; i++)
		{
			int cx = cx0 + i, cy = cy0 + j;
			float px, py, braw, b, dx, dy, r2;

			if (h1(cx, cy, STAR_CELLS, s) > STAR_PROBABILITY)
				continue;
			px = (float)cx + h1(cx, cy, STAR_CELLS, s + 1u);
			py = (float)cy + h1(cx, cy, STAR_CELLS, s + 2u);
			braw = STAR_B0 * powf(fmaxf(h1(cx, cy, STAR_CELLS, s + 3u), 1e-6f), -1.0f / STAR_ALPHA);
			b = braw < 1.0f ? braw : 1.0f;
			dx = (x - px) / n;
			dy = (y - py) / n;
			r2 = dx * dx + dy * dy;
			sum += b * expf(-0.5f * r2 / (STAR_CORE * STAR_CORE));
			if (braw > STAR_HALO_THRESHOLD)
				sum += STAR_HALO_GAIN * b * expf(-0.5f * r2 / (STAR_HALO * STAR_HALO));
		}
	return sum < 1.0f ? sum : 1.0f;
}

static unsigned char layer_byte(float value)
{
	value = value * 255.0f + 0.5f;
	return value <= 0.0f ? 0 : value >= 255.0f ? 255 : (unsigned char)value;
}

static int layers_bake(int raw)
{
	static unsigned long const sizes[SKY_LAYER_COUNT] = { NEBULA_SIZE, STARS_SIZE, MASK_SIZE };
	float gain = raw ? NEBULA_GAIN_RAW : NEBULA_GAIN;
	unsigned long started = GetTickCount(), x, y;
	int which;

	for (which = 0; which < SKY_LAYER_COUNT; which++)
	{
		unsigned long size = sizes[which], largest;
		unsigned char *pixels = malloc(size * size * 4);

		if (!pixels)
			return 0;
		layers.pixels[raw][which] = pixels;
		layers.size[which] = size;
		layers.levels[which] = 1;
		for (largest = size; largest > 1; largest >>= 1)
			layers.levels[which]++;
		for (y = 0; y < size; y++)
			for (x = 0; x < size; x++)
			{
				float u = ((float)x + 0.5f) / (float)size, v = ((float)y + 0.5f) / (float)size, rgb[3];
				unsigned char *out = pixels + (y * size + x) * 4;

				if (which == SKY_LAYER_NEBULA)
					layer_nebula(u, v, gain, rgb);
				else
					rgb[0] = rgb[1] = rgb[2] = which == SKY_LAYER_STARS ? layer_stars(u, v) : layer_mask(u, v);
				out[0] = layer_byte(rgb[0]);
				out[1] = layer_byte(rgb[1]);
				out[2] = layer_byte(rgb[2]);
				out[3] = 255;
			}
	}
	platform_log("sky layers: nebula %d, stars %d and mask %d baked in %lu ms (%s contrast)", NEBULA_SIZE, STARS_SIZE,
		MASK_SIZE, GetTickCount() - started, raw ? "raw" : "game");
	return 1;
}

#endif

void sky_layers_forget(void)
{
#ifdef HALO_VULKAN
	int which, changed = 0;

	for (which = 0; which < SKY_LAYER_COUNT; which++)
	{
		if (layers.image[which])
		{
			xgpu_image_delete(layers.image[which]);
			changed = 1;
		}
		layers.image[which] = 0;
		layers.chosen_said[which] = 0;
	}
	if (changed)
		xgpu_texture_replacements_changed();
#endif
}

void sky_layers_register(void)
{
#ifdef HALO_VULKAN
	int which, raw;

	sky_layers_forget();
	if (!strcmp(config_string("display.menu_galaxy"), "off"))
		return;
	raw = !strcmp(config_string("display.menu_galaxy_contrast"), "raw");
	/* (each contrast baked once, when first chosen) */
	if (!layers.pixels[raw][SKY_LAYER_COUNT - 1] && !layers_bake(raw))
	{
		platform_log("sky layers: no memory for the baked layers: the original bitmaps are drawn");
		return;
	}
	for (which = 0; which < SKY_LAYER_COUNT; which++)
		layers.image[which] = xgpu_image_create(layers.pixels[raw][which], layers.size[which], layers.size[which],
			layers.levels[which], XGPU_IMAGE_RGBA, FALSE);
	xgpu_texture_replacements_changed();
#endif
}

unsigned int sky_layers_texture(unsigned long data, unsigned long *levels)
{
#ifdef HALO_VULKAN
	int which;

	for (which = 0; which < SKY_LAYER_COUNT; which++)
	{
		unsigned long source = layers.image[which] ? sky_layer_data(which) : 0;

		if (source && (unsigned long)PLATFORM_PHYSICAL_TO_VIRTUAL(data) == source)
		{
			if (!layers.chosen_said[which])
				platform_log("sky layers: the baked %s is drawn in the bitmap's place",
					which == SKY_LAYER_NEBULA ? "nebula" : which == SKY_LAYER_STARS ? "stars" : "star mask");
			layers.chosen_said[which] = 1;
			*levels = layers.levels[which];
			return layers.image[which];
		}
	}
#else
	(void)data;
	(void)levels;
#endif
	return 0;
}
