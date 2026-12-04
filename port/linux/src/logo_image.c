/*
LOGO_IMAGE.C

The Vulkan-generated main-menu logo.  The menus retain their PNG frame and
fall back to it whenever this optional image or its map file is unavailable.
*/

#include "logo_image.h"
#include "platform.h"
#include "port_config.h"
#include "xgpu_images.h"
#include "xgpu_logo.h"
#include "../../third_party/zlib/zlib_prefixed.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define LOGO_CANVAS_WIDTH 3840.0f
#define LOGO_NOISE_SCALE 0.11f
#define LOGO_OPACITY 0.58f
#define LOGO_LENGTH_PIXELS 64.89992f /* 6 * |(6, 9)| */
#define LOGO_PHI0 0.98279372f
#define LOGO_PX (-0.88f)
/* the most an LGLZ file (an LGLV file deflated whole: "LGLZ", its length,
then the zlib stream) may inflate to */
#define LOGO_MAXIMUM_INFLATED (512UL * 1024 * 1024)
#define LOGO_PY (-0.67f)

/* the fitted line colours; the original shadow offset is (6, 9) of the
640-wide menu's pixels, six times as many of the 3840-wide canvas's */
static float const logo_gain[3] = { 0.93402f, 0.93375f, 0.96308f };

static struct
{
	struct xgpu_logo_block block;
	const unsigned char *maps;
	unsigned char *inflated;
	unsigned long maps_size, levels;
	unsigned int image;
	unsigned long frame;
	float planet[3], light[3], forward[3], theta_last, turn, d;
	int reference;
} logo;

static unsigned long logo_read32(const unsigned char *data)
{
	return (unsigned long)data[0] | (unsigned long)data[1] << 8 | (unsigned long)data[2] << 16 |
		(unsigned long)data[3] << 24;
}

static float logo_dot(const float a[3], const float b[3])
{
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void logo_normalize(float value[3])
{
	float length = sqrtf(logo_dot(value, value));

	if (length > 0.0f)
	{
		value[0] /= length;
		value[1] /= length;
		value[2] /= length;
	}
}

/* the camera's axes, made unit length, and its right: render_camera_build_frustum's
x axis, forward cross up */
static void logo_basis(const float camera_forward[3], const float camera_up[3], float forward[3], float up[3],
	float right[3])
{
	memcpy(forward, camera_forward, sizeof(float) * 3);
	memcpy(up, camera_up, sizeof(float) * 3);
	right[0] = forward[1] * up[2] - forward[2] * up[1];
	right[1] = forward[2] * up[0] - forward[0] * up[2];
	right[2] = forward[0] * up[1] - forward[1] * up[0];
	logo_normalize(forward);
	logo_normalize(up);
	logo_normalize(right);
}

void logo_image_maps(const unsigned char *data, unsigned long size)
{
#ifdef HALO_VULKAN
	/* (the menus' file table's bytes, kept while the game runs: menu_files.c;
	an LGLZ file's are inflated into memory of its own, kept until the next
	maps or logo_image_forget) */
	free(logo.inflated);
	logo.inflated = NULL;
	if (data && size >= 8 && !memcmp(data, "LGLZ", 4))
	{
		uLongf inflated = (uLongf)logo_read32(data + 4);

		if (inflated < 8 || inflated > LOGO_MAXIMUM_INFLATED || !(logo.inflated = malloc(inflated)) ||
			z_uncompress(logo.inflated, &inflated, data + 8, (uLong)(size - 8)) != Z_OK ||
			inflated != (uLongf)logo_read32(data + 4))
		{
			platform_log("logo: live maps do not inflate");
			free(logo.inflated);
			logo.inflated = NULL;
			data = NULL;
		}
		else
		{
			data = logo.inflated;
			size = (unsigned long)inflated;
		}
	}
	if (data && size && (size < 8 || memcmp(data, "LGLV", 4) || logo_read32(data + 4) < 1 ||
		logo_read32(data + 4) > 2 || (logo_read32(data + 4) == 2 && size < 104)))
	{
		platform_log("logo: live maps have no LGLV version 1 or 2 header");
		data = NULL;
	}
	logo.maps = data && size ? data : NULL;
	logo.maps_size = logo.maps ? size : 0;
	logo.block.maps_data = (uint32_t)(uintptr_t)logo.maps;
	logo.block.maps_size = (uint32_t)logo.maps_size;
	logo.block.maps_serial++;
	logo.reference = 0;
#else
	(void)data;
	(void)size;
#endif
}

void logo_image_forget(void)
{
#ifdef HALO_VULKAN
	if (logo.image)
		xgpu_image_delete(logo.image);
#endif
	free(logo.inflated);
	memset(&logo, 0, sizeof(logo));
}

unsigned int logo_image_texture(unsigned long *levels)
{
#ifdef HALO_VULKAN
	long width, height, largest;

	if (!config_boolean("display.menu_logo_live") || !logo.maps || logo.maps_size < 16)
		return 0;
	/* (drawn at the canvas the maps were made at, the size of the PNG it
	replaces, so the menus scale it down to the screen as they would that PNG) */
	width = (long)logo_read32(logo.maps + 8);
	height = (long)logo_read32(logo.maps + 12);
	if (width <= 0 || height <= 0 || width > 8192 || height > 4096)
		return 0;
	if (!logo.image || (unsigned long)width != logo.block.reserved[0] || (unsigned long)height != logo.block.reserved[1])
	{
		if (logo.image)
			xgpu_image_delete(logo.image);
		logo.image = 0;
		logo.levels = 1;
		largest = width > height ? width : height;
		while (largest > 1)
		{
			largest >>= 1;
			logo.levels++;
		}
		logo.block.reserved[0] = (uint32_t)width;
		logo.block.reserved[1] = (uint32_t)height;
		logo.block.magic = XGPU_LOGO_MAGIC;
		logo.block.version = XGPU_LOGO_VERSION;
		logo.block.sd = LOGO_NOISE_SCALE * (float)width / LOGO_CANVAS_WIDTH;
		logo.block.op = LOGO_OPACITY;
		logo.block.length_px = LOGO_LENGTH_PIXELS;
		memcpy(logo.block.gain, logo_gain, sizeof(logo_gain));
		logo.block.phi0 = LOGO_PHI0;
		if (logo_read32(logo.maps + 4) == 2)
		{
			/* (version 2 carries its look after the version 1 header: the
			grain's noise scale at the canvas, the cast shadow's opacity,
			length in canvas pixels and angle, and the lines' gain) */
			float look[7];
			int index;
			for (index = 0; index < 7; index++)
			{
				uint32_t word = (uint32_t)logo_read32(logo.maps + 72 + index * 4);
				memcpy(&look[index], &word, 4);
			}
			logo.block.sd = look[0] * (float)width / LOGO_CANVAS_WIDTH;
			logo.block.op = look[1];
			logo.block.length_px = look[2];
			logo.block.phi0 = look[3];
			memcpy(logo.block.gain, look + 4, sizeof(logo.block.gain));
		}
		logo.reference = 0;
		logo.image = xgpu_image_create(&logo.block, (unsigned long)width, (unsigned long)height, logo.levels,
			XGPU_IMAGE_LOGO, FALSE);
		if (!logo.image)
		{
			platform_log("logo: no image for the live main-menu logo");
			return 0;
		}
	}
	*levels = logo.levels;
	return logo.image;
#else
	(void)levels;
	return 0;
#endif
}

void logo_image_camera(const float camera_forward[3], const float camera_up[3], float vertical_field_of_view,
	float aspect)
{
#ifdef HALO_VULKAN
	float forward[3], up[3], right[3], planet_camera[3], light_camera[3], tangent, theta, gain, delta;
	int first = 0;

	/* (the view's camera is all zeros until the game has set it up: the
	reference is the first real one) */
	if (!logo.image || !camera_forward || !camera_up || logo_dot(camera_forward, camera_forward) < 0.25f ||
		logo_dot(camera_up, camera_up) < 0.25f)
		return;
	logo_basis(camera_forward, camera_up, forward, up, right);
	memcpy(logo.forward, forward, sizeof(logo.forward));
	if (!logo.reference)
	{
		if (!(aspect > 0.0f))
			aspect = 4.0f / 3.0f;
		tangent = tanf(vertical_field_of_view * 0.5f);
		logo.planet[0] = forward[0] + LOGO_PX * tangent * aspect * right[0] + LOGO_PY * tangent * up[0];
		logo.planet[1] = forward[1] + LOGO_PX * tangent * aspect * right[1] + LOGO_PY * tangent * up[1];
		logo.planet[2] = forward[2] + LOGO_PX * tangent * aspect * right[2] + LOGO_PY * tangent * up[2];
		/* sky_planet.c's key light (x right, y up, z toward the viewer) */
		logo.light[0] = -0.6350f * right[0] - 0.6910f * up[0] + 0.3450f * forward[0];
		logo.light[1] = -0.6350f * right[1] - 0.6910f * up[1] + 0.3450f * forward[1];
		logo.light[2] = -0.6350f * right[2] - 0.6910f * up[2] + 0.3450f * forward[2];
		logo_normalize(logo.planet);
		logo_normalize(logo.light);
		logo.reference = 1;
		first = 1;
	}
	planet_camera[0] = logo_dot(logo.planet, right);
	planet_camera[1] = logo_dot(logo.planet, up);
	planet_camera[2] = logo_dot(logo.planet, forward);
	light_camera[0] = logo_dot(logo.light, right);
	light_camera[1] = logo_dot(logo.light, up);
	light_camera[2] = logo_dot(logo.light, forward);
	/* (never at the reference, where the planet is on screen) */
	if (planet_camera[2] <= 1e-4f)
		return;
	theta = atan2f(light_camera[1] * planet_camera[2] - planet_camera[1] * light_camera[2],
		light_camera[0] * planet_camera[2] - planet_camera[0] * light_camera[2]);
	/* (the turn since the reference, added up a frame at a time so that it
	runs on past half a turn without a jump when display.menu_logo_light_turn
	multiplies it) */
	if (first)
	{
		logo.theta_last = theta;
		logo.turn = 0.0f;
	}
	delta = theta - logo.theta_last;
	if (delta <= -3.14159265f)
		delta += 6.28318531f;
	else if (delta > 3.14159265f)
		delta -= 6.28318531f;
	logo.theta_last = theta;
	logo.turn += delta;
	gain = (float)config_real("display.menu_logo_light_turn");
	logo.d = logo.turn * (gain > 0.0f ? (gain < 8.0f ? gain : 8.0f) : 0.0f);
#else
	(void)camera_forward;
	(void)camera_up;
	(void)vertical_field_of_view;
	(void)aspect;
#endif
}

void logo_image_begin_frame(void)
{
#ifdef HALO_VULKAN
	/* (each frame while the image exists: the menus keep its number once they
	have it, and the host draws it only when a frame samples it) */
	if (!logo.image)
		return;
	logo.block.frame = (uint32_t)++logo.frame;
	logo.block.d = logo.d;
	xgpu_image_changed(logo.image);
	if (logo.frame == 1 || logo.frame % 120 == 0)
		platform_log("logo: frame %lu d %.4f deg (camera forward %.4f %.4f %.4f)", logo.frame,
			(double)(logo.d * 57.2957795f), (double)logo.forward[0], (double)logo.forward[1], (double)logo.forward[2]);
#endif
}
