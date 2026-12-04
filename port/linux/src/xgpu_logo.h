/*
XGPU_LOGO.H

The guest-to-Vulkan description of a live main-menu logo.  Maps live in
guest memory; the host validates and copies them before it draws.
*/

#ifndef __HALO_LINUX_XGPU_LOGO_H
#define __HALO_LINUX_XGPU_LOGO_H

#include <stddef.h>
#include <stdint.h>

#define XGPU_LOGO_MAGIC 0x4f474f4cu /* LOGO */
#define XGPU_LOGO_VERSION 1u
#define XGPU_LOGO_IMAGE_FORMAT 3u

struct xgpu_logo_block
{
	uint32_t magic, version;
	/* guest address and bytes of the complete LOGO-LIVE-FORMAT file */
	uint32_t maps_data, maps_size, maps_serial, frame;
	uint32_t reserved[2];
	/* the shader's p0, then p1 */
	float d, sd, op, length_px;
	float gain[3], phi0;
};

_Static_assert(sizeof(struct xgpu_logo_block) == 64, "xgpu logo block");
_Static_assert(offsetof(struct xgpu_logo_block, maps_data) == 8, "xgpu logo maps");
_Static_assert(offsetof(struct xgpu_logo_block, frame) == 20, "xgpu logo frame");
_Static_assert(offsetof(struct xgpu_logo_block, d) == 32, "xgpu logo p0");
_Static_assert(offsetof(struct xgpu_logo_block, gain) == 48, "xgpu logo p1");

#endif
