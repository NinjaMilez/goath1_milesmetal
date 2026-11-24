/*
GALAXY_SKY.C

The tags' side of the menu's particle galaxy (port/linux/src/galaxy_image.h):
ui.map's sky\sky_x10\bitmaps\galaxy found when the tags are loaded, its
texture handed to the image registered in its place, and the menu camera's
heading given each frame, which turns the galaxy as the camera drifts.
*/

#include "cseries.h"
#include "bitmaps/bitmap_group.h"
#include "bitmaps/bitmap_group_lookup.h"
#include "tag_files/tag_groups.h"
#include "render/render.h"
#include "render/render_cameras.h"
#include "galaxy_sky.h"
#include "../src/galaxy_image.h" /* port: port/linux/src/galaxy_image.c */

#include <math.h>

/* d3d8_device.c: the display's pixels for each of the 480 lines */
float halo_screen_pixel_scale(void);

#define GALAXY_TAG "sky\\sky_x10\\bitmaps\\galaxy"

static struct bitmap_data *galaxy_bitmap;
/* the main view's heading, kept from its last frame (galaxy_sky_camera) */
static float galaxy_yaw;
static int galaxy_yaw_seen;

void galaxy_sky_tags_unloaded(void)
{
	galaxy_bitmap = NULL;
	galaxy_yaw_seen = 0;
	galaxy_image_forget();
}

void galaxy_sky_tags_loaded(void)
{
	long group;
	struct bitmap_data *bitmap;

	galaxy_image_forget();
	galaxy_bitmap = NULL;
	galaxy_yaw_seen = 0;
	group = tag_loaded(BITMAP_GROUP_TAG, GALAXY_TAG);
	bitmap = group == NONE ? NULL : bitmap_group_try_and_get_bitmap(group, 0);
	if (!bitmap)
		return;
	/* (map bitmaps have no header of their own: the texture cache loads
	the pixels when first drawn, and its header's data word is their
	base_address, as hud_hires_tags.c reads it) */
	galaxy_bitmap = bitmap;
	/* (the display's lines: the camera's window is in the game's 480) */
	galaxy_image_register((long)(480.0f * halo_screen_pixel_scale() + 0.5f));
}

unsigned long galaxy_sky_data(void)
{
	return galaxy_bitmap && galaxy_bitmap->cache_block_index != NONE ?
		(unsigned long)galaxy_bitmap->base_address : 0;
}

void galaxy_sky_camera(const struct render_camera *camera)
{
	galaxy_yaw = atan2f(camera->forward.j, camera->forward.i);
	galaxy_yaw_seen = 1;
}

void galaxy_sky_begin_frame(void)
{
	/* (from the first view drawn, so the turn starts at the menu's first heading) */
	if (galaxy_yaw_seen)
		galaxy_image_frame(galaxy_yaw);
}
