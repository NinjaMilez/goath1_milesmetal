/* XGPU_VULKAN_LOGO.H - Vulkan image made for the live main-menu logo. */

#ifndef __HALO_LINUX_XGPU_VULKAN_LOGO_H
#define __HALO_LINUX_XGPU_VULKAN_LOGO_H

#include "xgpu_vulkan.h"

struct xgpu_stream_texture_stage;

struct xgpu_vulkan_logo_device
{
	VkDevice device;
	PFN_vkGetDeviceProcAddr get_device_proc_addr;
	VkPipelineCache cache;
	/* xgpu_vulkan_early_commands, given rather than called by name (as the
	galaxy's: xgpu_vulkan_galaxy.h) */
	VkCommandBuffer (*early_commands)(void);
	/* nanoseconds a timestamp tick (debug.pass_times times the logo's draws) */
	float timestamp_period;
};

/* The core has made the device and its cache.  The module owns every
pipeline, descriptor, sampler and image below. */
int xgpu_vulkan_logo_create(const struct xgpu_vulkan_logo_device *device);
/* (the caller has waited for the device) */
void xgpu_vulkan_logo_destroy(void);
/* the block (xgpu_logo.h) at stage->data, its maps and stage->data's bytes
already found readable */
struct xgpu_vulkan_image *xgpu_vulkan_logo_image(const struct xgpu_stream_texture_stage *stage);
void xgpu_vulkan_logo_frame_end(void);

#endif
