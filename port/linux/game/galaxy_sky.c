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
#include "../src/sky_layers.h" /* port: port/linux/src/sky_layers.c */

#include <string.h>

#include <math.h>

/* d3d8_device.c: the display's pixels for each of the 480 lines */
float halo_screen_pixel_scale(void);

#define GALAXY_TAG "sky\\sky_x10\\bitmaps\\galaxy"

/* the layers under it (sky_layers.h's order) */
static char const *const layer_tags[SKY_LAYER_COUNT] =
{
	"sky\\sky_x10\\bitmaps\\space",
	"sky\\space\\bitmaps\\stars",
	"sky\\space\\bitmaps\\star mask",
	"sky\\planets\\threshold space",
};

/* the tags (NONE: not in the map), their bitmaps looked up as drawn: a mod's
bitmap file is plugged in after the tags are loaded (mod_bitmaps.c), so the
group's bitmap then is the mod's, whose pixels are the ones drawn */
static long galaxy_group = NONE;
static long layer_groups[SKY_LAYER_COUNT];
/* the main view's heading, kept from its last frame (galaxy_sky_camera) */
static float galaxy_yaw;
static int galaxy_yaw_seen;

void galaxy_sky_tags_unloaded(void)
{
	long which;

	galaxy_group = NONE;
	for (which = 0; which < SKY_LAYER_COUNT; which++)
		layer_groups[which] = NONE;
	galaxy_yaw_seen = 0;
	galaxy_image_forget();
	sky_layers_forget();
}

void galaxy_sky_tags_loaded(void)
{
	long group;
	struct bitmap_data *bitmap;

	long which;

	galaxy_image_forget();
	sky_layers_forget();
	galaxy_group = NONE;
	galaxy_yaw_seen = 0;
	for (which = 0; which < SKY_LAYER_COUNT; which++)
		layer_groups[which] = tag_loaded(BITMAP_GROUP_TAG, layer_tags[which]);
	/* (the layers are replaced only with the galaxy: the menu's sky) */
	group = tag_loaded(BITMAP_GROUP_TAG, GALAXY_TAG);
	bitmap = group == NONE ? NULL : bitmap_group_try_and_get_bitmap(group, 0);
	if (!bitmap)
		return;
	/* (map bitmaps have no header of their own: the texture cache loads
	the pixels when first drawn, and its header's data word is their
	base_address, as hud_hires_tags.c reads it) */
	galaxy_group = group;
	/* (the display's lines: the camera's window is in the game's 480) */
	galaxy_image_register((long)(480.0f * halo_screen_pixel_scale() + 0.5f));
	sky_layers_register();
}

unsigned long galaxy_sky_data(void)
{
	struct bitmap_data *bitmap = galaxy_group == NONE ? NULL : bitmap_group_try_and_get_bitmap(galaxy_group, 0);

	return bitmap && bitmap->cache_block_index != NONE ? (unsigned long)bitmap->base_address : 0;
}

unsigned long sky_layer_data(int which)
{
	struct bitmap_data *bitmap = which >= 0 && which < SKY_LAYER_COUNT && galaxy_group != NONE &&
		layer_groups[which] != NONE ? bitmap_group_try_and_get_bitmap(layer_groups[which], 0) : NULL;

	return bitmap && bitmap->cache_block_index != NONE ? (unsigned long)bitmap->base_address : 0;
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
