/*
GALAXY_IMAGE.C

The particle strip substituted for ui.map's sky\sky_x10\bitmaps\galaxy
(galaxy_image.h). It is deliberately only a registration layer: every
rendered particle and the resolve live in Vulkan, and non-Vulkan guests
leave the map bitmap alone.
*/

#include "galaxy_image.h"
#include "embedded_assets.h"
#include "port_config.h"
#include "xgpu_galaxy.h"
#include "xgpu_images.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#define GALAXY_WIDTH 1024
#define GALAXY_HEIGHT 256
#define GALAXY_DRIFT 0.15f

/* The p6 fit for the 1024 by 256 reference strip.  cx, cy, scale and the
pixel sigmas are multiplied by the chosen strip scale below. */
static float const galaxy_cam0[4] = { 494.1357f, 122.0043f, 482.6781f, 1.48227f };
static float const galaxy_cam1[4] = { -0.003646f, 0.026180f, 0.0f, 0.0f };
static float const galaxy_fit[4] = { GALAXY_WIDTH, GALAXY_HEIGHT, 0.0060192f, 2.5f };
static float const galaxy_sig[4] = { 0.4f, 12.0f, 0.05f, 1.0f };
static float const galaxy_tone[4] = { 1.0f, 0.75f, 0.0f, 0.0f };

extern const unsigned int galaxy_particles_offset, galaxy_particles_size;
void xgpu_texture_replacements_changed(void);

static struct
{
	struct xgpu_galaxy_block block;
	void *rows;
	unsigned int image;
	unsigned long source_data;
	unsigned long levels;
	float yaw_last, turned;
	int yaw_set;
} galaxy;

#ifdef HALO_VULKAN
static unsigned long galaxy_read32(unsigned char const *at)
{
	return (unsigned long)at[0] | (unsigned long)at[1] << 8 |
		(unsigned long)at[2] << 16 | (unsigned long)at[3] << 24;
}

static int galaxy_rows_read(void)
{
	unsigned char *rows = NULL;
	uLongf size;
	unsigned long count;

	if (!galaxy_particles_size)
		return 0;
	/* The host also caps this, but reject malformed embedded data before it
	becomes a guest allocation. */
	size = 16 + 2000000UL * 16;
	rows = malloc(size);
	if (!rows || uncompress(rows, &size, embedded_assets_data(galaxy_particles_offset, galaxy_particles_size),
		galaxy_particles_size) != Z_OK || size < 16 || memcmp(rows, "GALX", 4) || galaxy_read32(rows + 4) != 1 ||
		galaxy_read32(rows + 12) != 0)
	{
		free(rows);
		return 0;
	}
	count = galaxy_read32(rows + 8);
	if (count > 2000000UL || size != 16 + count * 16)
	{
		free(rows);
		return 0;
	}
	/* (the rows alone kept: the room for the largest file let go) */
	galaxy.rows = realloc(rows, size);
	if (!galaxy.rows)
		galaxy.rows = rows;
	galaxy.block.instance_count = (uint32_t)count;
	galaxy.block.instance_data = (uint32_t)(uintptr_t)((unsigned char *)galaxy.rows + 16);
	galaxy.block.instance_serial = 1;
	return 1;
}

static uint32_t galaxy_mode(void)
{
	char const *value = config_string("display.menu_galaxy");

	return !strcmp(value, "live") ? XGPU_GALAXY_LIVE : !strcmp(value, "stored") ? XGPU_GALAXY_STORED :
		XGPU_GALAXY_AUTO;
}
#endif

void galaxy_image_forget(void)
{
#ifdef HALO_VULKAN
	if (galaxy.image)
	{
		xgpu_image_delete(galaxy.image);
		xgpu_texture_replacements_changed();
	}
	free(galaxy.rows);
#endif
	memset(&galaxy, 0, sizeof(galaxy));
}

void galaxy_image_register(void const *texture, long view_height)
{
#ifdef HALO_VULKAN
	float scale;
	long largest;

	galaxy_image_forget();
	if (!texture || !strcmp(config_string("display.menu_galaxy"), "off") || !galaxy_rows_read())
		return;
	/* (the strip at 2x, or 4x past a 1600-pixel view, so its stars stay
	finer than the view's pixels) */
	scale = view_height > 1600 ? 4.0f : 2.0f;
	galaxy.block.magic = XGPU_GALAXY_MAGIC;
	galaxy.block.version = XGPU_GALAXY_VERSION;
	galaxy.block.mode = galaxy_mode();
	memcpy(galaxy.block.cam0, galaxy_cam0, sizeof(galaxy.block.cam0));
	memcpy(galaxy.block.cam1, galaxy_cam1, sizeof(galaxy.block.cam1));
	memcpy(galaxy.block.fit, galaxy_fit, sizeof(galaxy.block.fit));
	memcpy(galaxy.block.sig, galaxy_sig, sizeof(galaxy.block.sig));
	memcpy(galaxy.block.tone, galaxy_tone, sizeof(galaxy.block.tone));
	galaxy.block.cam0[0] *= scale;
	galaxy.block.cam0[1] *= scale;
	galaxy.block.cam0[2] *= scale;
	galaxy.block.sig[0] *= scale;
	galaxy.block.sig[1] *= scale;
	galaxy.block.fit[0] *= scale;
	galaxy.block.fit[1] *= scale;
	galaxy.levels = 1;
	for (largest = (long)galaxy.block.fit[0] > (long)galaxy.block.fit[1] ? (long)galaxy.block.fit[0] :
		(long)galaxy.block.fit[1]; largest > 1; largest >>= 1)
		galaxy.levels++;
	galaxy.image = xgpu_image_create(&galaxy.block, (unsigned long)galaxy.block.fit[0],
		(unsigned long)galaxy.block.fit[1], galaxy.levels, XGPU_IMAGE_GALAXY, FALSE);
	if (!galaxy.image)
	{
		free(galaxy.rows);
		memset(&galaxy, 0, sizeof(galaxy));
		return;
	}
	/* (the key menu art and replacement_choose use: the texture header's
	data word, halo_menus_art_register_frame) */
	galaxy.source_data = ((unsigned long const *)texture)[1];
	xgpu_texture_replacements_changed();
#else
	(void)texture;
	(void)view_height;
#endif
}

void galaxy_image_frame(float yaw)
{
#ifdef HALO_VULKAN
	float delta;

	if (!galaxy.image)
		return;
	if (!galaxy.yaw_set)
	{
		galaxy.yaw_last = yaw;
		galaxy.yaw_set = 1;
	}
	/* (the turn since the first frame, unwrapped across the heading's
	-pi to pi seam, so the galaxy never jumps a turn) */
	delta = yaw - galaxy.yaw_last;
	if (delta > 3.14159265f)
		delta -= 6.28318531f;
	else if (delta < -3.14159265f)
		delta += 6.28318531f;
	galaxy.turned += delta;
	galaxy.yaw_last = yaw;
	galaxy.block.cam1[2] = GALAXY_DRIFT * galaxy.turned;
	galaxy.block.mode = galaxy_mode();
	galaxy.block.frame++;
	xgpu_image_changed(galaxy.image);
#else
	(void)yaw;
#endif
}

unsigned int galaxy_sky_texture(unsigned long data, unsigned long *levels)
{
	if (galaxy.image && data == galaxy.source_data)
	{
		*levels = galaxy.levels;
		return galaxy.image;
	}
	return 0;
}

/* whether a stage of these is the galaxy's bitmap (d3d8_device.c: the
draw's HDR tag); its header's second word is its data, as
replacement_choose reads it */
int galaxy_sky_bound(void *const *textures, unsigned long count)
{
	unsigned long stage;

	if (!galaxy.image)
		return 0;
	for (stage = 0; stage < count; stage++)
		if (textures[stage] && ((unsigned long const *)textures[stage])[1] == galaxy.source_data)
			return 1;
	return 0;
}
