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

#define GALAXY_TAG "sky\\sky_x10\\bitmaps\\galaxy"

void galaxy_sky_tags_unloaded(void)
{
	galaxy_image_forget();
}

void galaxy_sky_tags_loaded(void)
{
	long group;
	struct bitmap_data *bitmap;

	galaxy_image_forget();
	group = tag_loaded(BITMAP_GROUP_TAG, GALAXY_TAG);
	bitmap = group == NONE ? NULL : bitmap_group_try_and_get_bitmap(group, 0);
	if (!bitmap || !bitmap->hardware_format)
		return;
	/* The rendered camera's window, rather than a desktop display query, is
	the frame size that actually draws the menu on split or a rescaled view. */
	galaxy_image_register(bitmap->hardware_format,
		render.camera.window_bounds.y1 - render.camera.window_bounds.y0);
}

void galaxy_sky_begin_frame(void)
{
	galaxy_image_frame(atan2f(render.camera.forward.j, render.camera.forward.i));
}
