/*
XGPU_VULKAN_LOGO.C

The live main-menu logo (display.menu_logo_live): the menus folder's maps
of it (LOGO-LIVE-FORMAT, the file the guest's block names) drawn into its
image once a frame, with that frame's grain and light turn.  Like the
galaxy's (xgpu_vulkan_galaxy.c), image_get can be reached while the core is
recording a pass, so the draw is recorded in the submission's early buffer
alone, and the maps are uploaded once, when they are first seen.
*/

#include "xgpu.h"
#include "xgpu_stream.h"
#include "host.h"
#include "xgpu_logo.h"
#include "xgpu_vulkan.h"
#include "xgpu_vulkan_logo.h"
#include "xgpu_vulkan_logo_shaders.h"

#include <stdlib.h>
#include <string.h>

#define LOGO_MAXIMUM_WIDTH 8192u
#define LOGO_MAXIMUM_HEIGHT 4096u
/* the file's maps, by kind: letters, coefficients, shadow, tube, occlusion,
glow (the shader's bindings) */
#define LOGO_MAPS 6u
#define LOGO_HEADER_BYTES 72u
/* version 2: the look (seven floats and a spare) after the version 1 header;
its occlusion map is the grain's weight */
#define LOGO_HEADER_BYTES_2 104u
#define LOGO_TABLE_BYTES 32u
#define LOGO_MAXIMUM_TERMS 4u
enum { LOGO_RGBA8 = 1, LOGO_R8 = 2, LOGO_RGBA8_SIGNED = 3 };
/* debug.pass_times: draws timed in flight, and draws a logged average spans */
#define LOGO_TIMES_SLOTS 8u
#define LOGO_TIMES_LOGGED 120u

#define LOGO_FUNCTIONS(F) \
	F(vkCreateImageView) F(vkDestroyImageView) F(vkCreateSampler) F(vkDestroySampler) F(vkCreateShaderModule) \
	F(vkDestroyShaderModule) F(vkCreateDescriptorSetLayout) F(vkDestroyDescriptorSetLayout) F(vkCreatePipelineLayout) \
	F(vkDestroyPipelineLayout) F(vkCreateGraphicsPipelines) F(vkDestroyPipeline) F(vkCreateDescriptorPool) \
	F(vkDestroyDescriptorPool) F(vkAllocateDescriptorSets) F(vkUpdateDescriptorSets) F(vkCmdPipelineBarrier) \
	F(vkCmdBeginRendering) F(vkCmdEndRendering) F(vkCmdBindPipeline) F(vkCmdBindDescriptorSets) F(vkCmdPushConstants) \
	F(vkCmdSetViewport) F(vkCmdSetScissor) F(vkCmdDraw) F(vkCmdBlitImage) F(vkCreateQueryPool) F(vkDestroyQueryPool) \
	F(vkCmdResetQueryPool) F(vkCmdWriteTimestamp) F(vkGetQueryPoolResults)

/* a view or pool let go while work recorded before may still use it, kept
until the GPU has done that work */
struct logo_garbage
{
	struct logo_garbage *next;
	VkImageView view;
	VkDescriptorPool pool;
	uint64_t serial;
};

/* the shader's push constants (logo_live_game.frag's Params) */
struct logo_push
{
	float p0[4], p1[4], rect[4], scale_a[4], scale_b[4], size[4];
	uint32_t p2[4];
};
_Static_assert(sizeof(struct logo_push) == 112, "the logo shader's push constants");

static struct
{
	int ready;
	VkDevice device;
	VkPipelineCache cache;
	VkCommandBuffer (*early_commands)(void);
#define DECLARE(name) PFN_##name name;
	LOGO_FUNCTIONS(DECLARE)
#undef DECLARE
	VkSampler sampler;
	VkDescriptorSetLayout set_layout;
	VkPipelineLayout layout;
	VkShaderModule vertex, fragment;
	VkPipeline pipeline;
	/* the maps, as the block that named them last said */
	uint32_t maps_data, maps_size, maps_serial;
	int maps_valid, maps_failed;
	struct xgpu_vulkan_image *maps[LOGO_MAPS];
	float canvas_width, rect[4], scale_a[4], scale_b[4];
	uint32_t terms, version;
	VkDescriptorPool pool;
	VkDescriptorSet set;
	/* the output: the guest image's number, size and levels, and the frame
	it was drawn for */
	struct xgpu_vulkan_image *output;
	VkImageView output_level_zero;
	uint32_t number, width, height, levels, drawn_frame;
	int output_valid;
	uint64_t frame;
	int bad_said, failed_said;
	/* debug.pass_times: each draw's GPU time, read back a few frames later
	without waiting */
	VkQueryPool times;
	float timestamp_period;
	uint32_t times_next;
	int times_written[LOGO_TIMES_SLOTS], times_failed, times_said;
	uint64_t times_frame[LOGO_TIMES_SLOTS];
	double times_sum;
	uint32_t times_count;
	struct logo_garbage *garbage;
} logo;

static uint32_t logo_read32(const unsigned char *data)
{
	return (uint32_t)data[0] | (uint32_t)data[1] << 8 | (uint32_t)data[2] << 16 | (uint32_t)data[3] << 24;
}

static float logo_read_float(const unsigned char *data)
{
	uint32_t word = logo_read32(data);
	float value;

	memcpy(&value, &word, sizeof(value));
	return value;
}

static uint32_t logo_levels(uint32_t width, uint32_t height)
{
	uint32_t largest = width > height ? width : height, levels = 1;

	while (largest > 1)
	{
		largest >>= 1;
		levels++;
	}
	return levels;
}

static void logo_garbage_add(VkImageView view, VkDescriptorPool pool)
{
	struct logo_garbage *item;

	if (!view && !pool)
		return;
	item = malloc(sizeof(*item));
	if (!item)
	{
		/* (out of memory: kept until the device goes, rather than freed under
		work that may still use it) */
		host_logf(HOST_LOG_WARN, "vulkan: menu logo: out of memory for a view or pool to let go");
		return;
	}
	item->view = view;
	item->pool = pool;
	item->serial = xgpu_vulkan_serial();
	item->next = logo.garbage;
	logo.garbage = item;
}

static void logo_garbage_collect(int all)
{
	struct logo_garbage **link = &logo.garbage;
	uint64_t done = all ? 0 : xgpu_vulkan_completed();

	while (*link)
	{
		struct logo_garbage *item = *link;

		if (!all && item->serial > done)
		{
			link = &item->next;
			continue;
		}
		*link = item->next;
		if (item->view) logo.vkDestroyImageView(logo.device, item->view, NULL);
		if (item->pool) logo.vkDestroyDescriptorPool(logo.device, item->pool, NULL);
		free(item);
	}
}

static void logo_maps_forget(void)
{
	uint32_t index;

	for (index = 0; index < LOGO_MAPS; index++)
	{
		if (logo.maps[index])
			xgpu_vulkan_image_destroy(logo.maps[index]);
		logo.maps[index] = NULL;
	}
	/* (the pool may still be bound by work in flight) */
	logo_garbage_add(VK_NULL_HANDLE, logo.pool);
	logo.pool = VK_NULL_HANDLE;
	logo.set = VK_NULL_HANDLE;
	logo.maps_valid = 0;
}

static void logo_output_forget(void)
{
	logo_garbage_add(logo.output_level_zero, VK_NULL_HANDLE);
	if (logo.output)
		xgpu_vulkan_image_destroy(logo.output);
	logo.output = NULL;
	logo.output_level_zero = VK_NULL_HANDLE;
	logo.output_valid = 0;
	logo.width = logo.height = logo.levels = 0;
}

/* The file's maps into images, each level and layer as the file holds them
(levels, then layers, then rows), after checking every size and offset
against the file's.  The signed coefficients are stored as unsigned bytes,
128 more (their top bit flipped): the shader takes it off. */
static int logo_maps_make(const unsigned char *file, uint32_t size)
{
	uint32_t count, index, seen = 0;
	struct xgpu_vulkan_image_description made;
	VkDescriptorPoolSize pool_size;
	VkDescriptorPoolCreateInfo pool;
	VkDescriptorSetAllocateInfo set;
	VkDescriptorImageInfo image[LOGO_MAPS];
	VkWriteDescriptorSet write[LOGO_MAPS];

	uint32_t header;

	if (size < LOGO_HEADER_BYTES || memcmp(file, "LGLV", 4) || logo_read32(file + 4) < 1 || logo_read32(file + 4) > 2)
		return 0;
	logo.version = logo_read32(file + 4);
	header = logo.version == 2 ? LOGO_HEADER_BYTES_2 : LOGO_HEADER_BYTES;
	logo.canvas_width = (float)logo_read32(file + 8);
	for (index = 0; index < 4; index++)
	{
		logo.rect[index] = logo_read_float(file + 16 + index * 4);
		logo.scale_a[index] = logo_read_float(file + 32 + index * 4);
		logo.scale_b[index] = logo_read_float(file + 48 + index * 4);
	}
	logo.terms = logo_read32(file + 64);
	count = logo_read32(file + 68);
	if (!logo.canvas_width || logo.terms > LOGO_MAXIMUM_TERMS || count != LOGO_MAPS ||
		size < header + LOGO_MAPS * LOGO_TABLE_BYTES)
		return 0;
	for (index = 0; index < LOGO_MAPS; index++)
	{
		const unsigned char *row = file + header + index * LOGO_TABLE_BYTES;
		uint32_t kind = logo_read32(row), format = logo_read32(row + 4);
		uint32_t width = logo_read32(row + 8), height = logo_read32(row + 12), layers = logo_read32(row + 16);
		uint32_t levels = logo_read32(row + 20), offset = logo_read32(row + 24), bytes = logo_read32(row + 28);
		uint32_t texel = format == LOGO_R8 ? 1 : 4, level, layer;
		uint64_t expected = 0, at;
		unsigned char *flipped = NULL;

		if (kind >= LOGO_MAPS || (seen & (1u << kind)) || format < LOGO_RGBA8 || format > LOGO_RGBA8_SIGNED ||
			!width || !height || width > LOGO_MAXIMUM_WIDTH || height > LOGO_MAXIMUM_HEIGHT ||
			layers != (kind == 1 ? 2 * logo.terms : 1) || !layers || levels != logo_levels(width, height) ||
			(format == LOGO_RGBA8_SIGNED) != (kind == 1) || (format == LOGO_R8) != (kind == 2 || kind == 4))
			return 0;
		for (level = 0; level < levels; level++)
		{
			uint32_t w = width >> level ? width >> level : 1, h = height >> level ? height >> level : 1;

			expected += (uint64_t)w * h * texel * layers;
		}
		if (expected != bytes || (uint64_t)offset + bytes > size)
			return 0;
		seen |= 1u << kind;
		memset(&made, 0, sizeof(made));
		made.type = layers > 1 ? XGPU_VULKAN_IMAGE_2D_ARRAY : XGPU_VULKAN_IMAGE_2D;
		made.format = format == LOGO_R8 ? XGPU_VULKAN_FORMAT_COVERAGE : XGPU_VULKAN_FORMAT_RGBA8;
		made.usage = XGPU_VULKAN_USAGE_SAMPLED;
		made.width = width;
		made.height = height;
		made.depth_or_layers = layers;
		made.levels = levels;
		logo.maps[kind] = xgpu_vulkan_image_create(&made);
		if (!logo.maps[kind])
			return 0;
		if (format == LOGO_RGBA8_SIGNED && !(flipped = malloc((size_t)width * height * 4)))
			return 0;
		at = offset;
		for (level = 0; level < levels; level++)
		{
			uint32_t w = width >> level ? width >> level : 1, h = height >> level ? height >> level : 1;
			uint32_t level_bytes = w * h * texel;

			for (layer = 0; layer < layers; layer++)
			{
				const unsigned char *data = file + at;

				if (flipped)
				{
					uint32_t byte;

					for (byte = 0; byte < level_bytes; byte++)
						flipped[byte] = data[byte] ^ 0x80u;
					data = flipped;
				}
				xgpu_vulkan_image_upload(logo.maps[kind], level, layer, 0, 0, 0, w, h, 1, data, w * texel, 0);
				at += level_bytes;
			}
		}
		free(flipped);
	}
	memset(&pool_size, 0, sizeof(pool_size));
	pool_size.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	pool_size.descriptorCount = LOGO_MAPS;
	memset(&pool, 0, sizeof(pool));
	pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	pool.maxSets = 1;
	pool.poolSizeCount = 1;
	pool.pPoolSizes = &pool_size;
	if (logo.vkCreateDescriptorPool(logo.device, &pool, NULL, &logo.pool) != VK_SUCCESS)
	{
		logo.pool = VK_NULL_HANDLE;
		return 0;
	}
	memset(&set, 0, sizeof(set));
	set.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	set.descriptorPool = logo.pool;
	set.descriptorSetCount = 1;
	set.pSetLayouts = &logo.set_layout;
	if (logo.vkAllocateDescriptorSets(logo.device, &set, &logo.set) != VK_SUCCESS)
		return 0;
	memset(image, 0, sizeof(image));
	memset(write, 0, sizeof(write));
	for (index = 0; index < LOGO_MAPS; index++)
	{
		image[index].sampler = logo.sampler;
		image[index].imageView = xgpu_vulkan_image_view(logo.maps[index]);
		image[index].imageLayout = VK_IMAGE_LAYOUT_GENERAL;
		write[index].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		write[index].dstSet = logo.set;
		write[index].dstBinding = index;
		write[index].descriptorCount = 1;
		write[index].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		write[index].pImageInfo = &image[index];
	}
	logo.vkUpdateDescriptorSets(logo.device, LOGO_MAPS, write, 0, NULL);
	logo.maps_valid = 1;
	return 1;
}

static int logo_output_make(uint32_t width, uint32_t height)
{
	struct xgpu_vulkan_image_description made;
	VkImageViewCreateInfo view;

	if (logo.output && logo.width == width && logo.height == height)
		return 1;
	logo_output_forget();
	memset(&made, 0, sizeof(made));
	made.type = XGPU_VULKAN_IMAGE_2D;
	made.format = XGPU_VULKAN_FORMAT_RGBA8;
	made.usage = XGPU_VULKAN_USAGE_TARGET | XGPU_VULKAN_USAGE_SAMPLED | XGPU_VULKAN_USAGE_COPIED;
	made.width = width;
	made.height = height;
	made.depth_or_layers = 1;
	made.levels = logo_levels(width, height);
	logo.output = xgpu_vulkan_image_create(&made);
	if (!logo.output)
		return 0;
	memset(&view, 0, sizeof(view));
	view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	view.image = xgpu_vulkan_image_handle(logo.output);
	view.viewType = VK_IMAGE_VIEW_TYPE_2D;
	view.format = xgpu_vulkan_image_format(logo.output);
	view.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	view.subresourceRange.levelCount = 1;
	view.subresourceRange.layerCount = 1;
	if (logo.vkCreateImageView(logo.device, &view, NULL, &logo.output_level_zero) != VK_SUCCESS)
	{
		logo.output_level_zero = VK_NULL_HANDLE;
		logo_output_forget();
		return 0;
	}
	logo.width = width;
	logo.height = height;
	logo.levels = made.levels;
	return 1;
}

static VkShaderModule logo_shader(const struct xgpu_vulkan_logo_module *program)
{
	VkShaderModuleCreateInfo info;
	VkShaderModule module = VK_NULL_HANDLE;

	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	info.codeSize = program->count * sizeof(program->words[0]);
	info.pCode = program->words;
	if (logo.vkCreateShaderModule(logo.device, &info, NULL, &module) != VK_SUCCESS)
		return VK_NULL_HANDLE;
	return module;
}

static int logo_pipeline_make(void)
{
	VkPipelineShaderStageCreateInfo stages[2];
	VkPipelineVertexInputStateCreateInfo vertex;
	VkPipelineInputAssemblyStateCreateInfo assembly;
	VkPipelineViewportStateCreateInfo viewport;
	VkPipelineRasterizationStateCreateInfo raster;
	VkPipelineMultisampleStateCreateInfo samples;
	VkPipelineDepthStencilStateCreateInfo depth;
	VkPipelineColorBlendAttachmentState blend;
	VkPipelineColorBlendStateCreateInfo colour;
	VkDynamicState states[2];
	VkPipelineDynamicStateCreateInfo dynamic;
	VkPipelineRenderingCreateInfo rendering;
	VkGraphicsPipelineCreateInfo info;
	VkFormat format;

	if (logo.pipeline)
		return 1;
	if (!logo.vertex)
		logo.vertex = logo_shader(&xgpu_vulkan_logo_vertex);
	if (!logo.fragment)
		logo.fragment = logo_shader(&xgpu_vulkan_logo_fragment);
	if (!logo.vertex || !logo.fragment)
		return 0;
	memset(stages, 0, sizeof(stages));
	stages[0].sType = stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
	stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	stages[0].pName = stages[1].pName = "main";
	stages[0].module = logo.vertex;
	stages[1].module = logo.fragment;
	memset(&vertex, 0, sizeof(vertex));
	vertex.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	memset(&assembly, 0, sizeof(assembly));
	assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	memset(&viewport, 0, sizeof(viewport));
	viewport.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	viewport.viewportCount = viewport.scissorCount = 1;
	memset(&raster, 0, sizeof(raster));
	raster.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	raster.polygonMode = VK_POLYGON_MODE_FILL;
	raster.cullMode = VK_CULL_MODE_NONE;
	raster.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
	raster.lineWidth = 1.0f;
	memset(&samples, 0, sizeof(samples));
	samples.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	samples.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
	memset(&depth, 0, sizeof(depth));
	depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
	memset(&blend, 0, sizeof(blend));
	blend.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT |
		VK_COLOR_COMPONENT_A_BIT;
	memset(&colour, 0, sizeof(colour));
	colour.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	colour.attachmentCount = 1;
	colour.pAttachments = &blend;
	states[0] = VK_DYNAMIC_STATE_VIEWPORT;
	states[1] = VK_DYNAMIC_STATE_SCISSOR;
	memset(&dynamic, 0, sizeof(dynamic));
	dynamic.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	dynamic.dynamicStateCount = 2;
	dynamic.pDynamicStates = states;
	format = xgpu_vulkan_image_format(logo.output);
	memset(&rendering, 0, sizeof(rendering));
	rendering.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
	rendering.colorAttachmentCount = 1;
	rendering.pColorAttachmentFormats = &format;
	memset(&info, 0, sizeof(info));
	info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	info.pNext = &rendering;
	info.stageCount = 2;
	info.pStages = stages;
	info.pVertexInputState = &vertex;
	info.pInputAssemblyState = &assembly;
	info.pViewportState = &viewport;
	info.pRasterizationState = &raster;
	info.pMultisampleState = &samples;
	info.pDepthStencilState = &depth;
	info.pColorBlendState = &colour;
	info.pDynamicState = &dynamic;
	info.layout = logo.layout;
	if (logo.vkCreateGraphicsPipelines(logo.device, logo.cache, 1, &info, NULL, &logo.pipeline) != VK_SUCCESS)
	{
		logo.pipeline = VK_NULL_HANDLE;
		return 0;
	}
	return 1;
}

static void logo_barrier(VkCommandBuffer commands, VkPipelineStageFlags from, VkAccessFlags writes,
	VkPipelineStageFlags to, VkAccessFlags reads)
{
	VkMemoryBarrier barrier;

	memset(&barrier, 0, sizeof(barrier));
	barrier.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
	barrier.srcAccessMask = writes;
	barrier.dstAccessMask = reads;
	logo.vkCmdPipelineBarrier(commands, from, to, 0, 1, &barrier, 0, NULL, 0, NULL);
}

static void logo_draw_commands(VkCommandBuffer commands, const struct logo_push *push)
{
	VkRenderingAttachmentInfo attachment;
	VkRenderingInfo rendering;
	VkViewport viewport;
	VkRect2D scissor;
	uint32_t level;

	/* (the maps' uploads, and the previous frame's sampling and blits of the
	output: queue order alone orders nothing) */
	logo_barrier(commands, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT |
		VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT,
		VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
		VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
		VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT);
	memset(&attachment, 0, sizeof(attachment));
	attachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
	attachment.imageView = logo.output_level_zero;
	attachment.imageLayout = VK_IMAGE_LAYOUT_GENERAL;
	/* (the triangle covers every pixel) */
	attachment.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	memset(&rendering, 0, sizeof(rendering));
	rendering.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
	rendering.renderArea.extent.width = logo.width;
	rendering.renderArea.extent.height = logo.height;
	rendering.layerCount = 1;
	rendering.colorAttachmentCount = 1;
	rendering.pColorAttachments = &attachment;
	logo.vkCmdBeginRendering(commands, &rendering);
	memset(&viewport, 0, sizeof(viewport));
	viewport.width = (float)logo.width;
	viewport.height = (float)logo.height;
	viewport.maxDepth = 1.0f;
	memset(&scissor, 0, sizeof(scissor));
	scissor.extent.width = logo.width;
	scissor.extent.height = logo.height;
	logo.vkCmdBindPipeline(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, logo.pipeline);
	logo.vkCmdSetViewport(commands, 0, 1, &viewport);
	logo.vkCmdSetScissor(commands, 0, 1, &scissor);
	logo.vkCmdBindDescriptorSets(commands, VK_PIPELINE_BIND_POINT_GRAPHICS, logo.layout, 0, 1, &logo.set, 0, NULL);
	logo.vkCmdPushConstants(commands, logo.layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(*push), push);
	logo.vkCmdDraw(commands, 3, 1, 0, 0);
	logo.vkCmdEndRendering(commands);
	logo_barrier(commands, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
		VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT);
	/* the levels, each from the one before (as the galaxy's) */
	for (level = 1; level < logo.levels; level++)
	{
		VkImageBlit blit;
		uint32_t source_width = logo.width >> (level - 1), source_height = logo.height >> (level - 1);
		uint32_t destination_width = logo.width >> level, destination_height = logo.height >> level;

		memset(&blit, 0, sizeof(blit));
		blit.srcSubresource.aspectMask = blit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		blit.srcSubresource.mipLevel = level - 1;
		blit.dstSubresource.mipLevel = level;
		blit.srcSubresource.layerCount = blit.dstSubresource.layerCount = 1;
		blit.srcOffsets[1].x = (int32_t)(source_width ? source_width : 1);
		blit.srcOffsets[1].y = (int32_t)(source_height ? source_height : 1);
		blit.srcOffsets[1].z = 1;
		blit.dstOffsets[1].x = (int32_t)(destination_width ? destination_width : 1);
		blit.dstOffsets[1].y = (int32_t)(destination_height ? destination_height : 1);
		blit.dstOffsets[1].z = 1;
		logo.vkCmdBlitImage(commands, xgpu_vulkan_image_handle(logo.output), VK_IMAGE_LAYOUT_GENERAL,
			xgpu_vulkan_image_handle(logo.output), VK_IMAGE_LAYOUT_GENERAL, 1, &blit, VK_FILTER_LINEAR);
		logo_barrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT,
			VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT);
	}
	/* The main command buffer samples it after the early work. */
	logo_barrier(commands, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT,
		VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
		VK_ACCESS_SHADER_READ_BIT);
}

/* debug.pass_times: a slot's two timestamps, read once they are ready */
static void logo_times_read(uint32_t slot)
{
	uint64_t stamps[2];
	double milliseconds;

	if (!logo.times_written[slot] || logo.frame - logo.times_frame[slot] < 3)
		return;
	if (logo.vkGetQueryPoolResults(logo.device, logo.times, slot * 2, 2, sizeof(stamps), stamps, sizeof(stamps[0]),
		VK_QUERY_RESULT_64_BIT) != VK_SUCCESS)
		return;
	logo.times_written[slot] = 0;
	milliseconds = (double)(stamps[1] - stamps[0]) * (double)logo.timestamp_period * 1.0e-6;
	logo.times_sum += milliseconds;
	if (!logo.times_said)
		host_logf(HOST_LOG_INFO, "vulkan: menu logo: %.3f ms on the GPU, the first timed draw (%ux%u, %u levels; "
			"debug.pass_times)", milliseconds, logo.width, logo.height, logo.levels);
	logo.times_said = 1;
	if (++logo.times_count < LOGO_TIMES_LOGGED)
		return;
	host_logf(HOST_LOG_INFO, "vulkan: menu logo: %.3f ms on the GPU a draw (%ux%u; the last %u draws, "
		"debug.pass_times)", logo.times_sum / logo.times_count, logo.width, logo.height, logo.times_count);
	logo.times_sum = 0.0;
	logo.times_count = 0;
}

static void logo_draw(const struct logo_push *push)
{
	VkCommandBuffer commands = logo.early_commands();
	uint32_t slot;

	if (host_pass_times > 0 && !logo.times && !logo.times_failed && logo.timestamp_period > 0.0f)
	{
		/* (made when first wanted: the setting is read after the device is made) */
		VkQueryPoolCreateInfo times;

		memset(&times, 0, sizeof(times));
		times.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
		times.queryType = VK_QUERY_TYPE_TIMESTAMP;
		times.queryCount = LOGO_TIMES_SLOTS * 2;
		if (logo.vkCreateQueryPool(logo.device, &times, NULL, &logo.times) != VK_SUCCESS)
		{
			logo.times = VK_NULL_HANDLE;
			logo.times_failed = 1;
		}
	}
	if (host_pass_times <= 0 || !logo.times)
	{
		logo_draw_commands(commands, push);
		return;
	}
	slot = logo.times_next++ % LOGO_TIMES_SLOTS;
	logo_times_read(slot);
	if (logo.times_written[slot])
	{
		/* (still in flight: this draw goes untimed) */
		logo_draw_commands(commands, push);
		return;
	}
	logo.vkCmdResetQueryPool(commands, logo.times, slot * 2, 2);
	logo.vkCmdWriteTimestamp(commands, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, logo.times, slot * 2);
	logo_draw_commands(commands, push);
	logo.vkCmdWriteTimestamp(commands, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, logo.times, slot * 2 + 1);
	logo.times_written[slot] = 1;
	logo.times_frame[slot] = logo.frame;
}

static struct xgpu_vulkan_image *logo_invalid(void)
{
	if (!logo.bad_said)
		host_logf(HOST_LOG_WARN, "vulkan: menu logo's block or maps are invalid: it is not drawn");
	logo.bad_said = 1;
	return NULL;
}

struct xgpu_vulkan_image *xgpu_vulkan_logo_image(const struct xgpu_stream_texture_stage *stage)
{
	const struct xgpu_logo_block *block;
	struct logo_push push;

	if (!logo.ready || !stage || stage->resource_format != XGPU_LOGO_IMAGE_FORMAT || !stage->data || !stage->width ||
		!stage->height || stage->width > LOGO_MAXIMUM_WIDTH || stage->height > LOGO_MAXIMUM_HEIGHT)
		return logo_invalid();
	block = host_pointer(stage->data);
	if (!block || block->magic != XGPU_LOGO_MAGIC || block->version != XGPU_LOGO_VERSION || !block->maps_data)
		return logo_invalid();
	if (!logo.maps_valid || block->maps_data != logo.maps_data || block->maps_size != logo.maps_size ||
		block->maps_serial != logo.maps_serial)
	{
		/* (a file that failed once is not uploaded again until the guest names
		another) */
		if (logo.maps_failed && block->maps_data == logo.maps_data && block->maps_size == logo.maps_size &&
			block->maps_serial == logo.maps_serial)
			return NULL;
		logo_maps_forget();
		logo.maps_data = block->maps_data;
		logo.maps_size = block->maps_size;
		logo.maps_serial = block->maps_serial;
		logo.maps_failed = !logo_maps_make(host_pointer(block->maps_data), block->maps_size);
		if (logo.maps_failed)
		{
			logo_maps_forget();
			return logo_invalid();
		}
		logo.output_valid = 0;
	}
	if (!logo_output_make(stage->width, stage->height) || !logo_pipeline_make())
	{
		if (!logo.failed_said)
			host_logf(HOST_LOG_WARN, "vulkan: menu logo's resources cannot be made");
		logo.failed_said = 1;
		return NULL;
	}
	if (stage->resource != logo.number)
	{
		logo.number = stage->resource;
		logo.output_valid = 0;
	}
	/* once a frame: the guest's frame number changes with each */
	if (logo.output_valid && block->frame == logo.drawn_frame)
		return logo.output;
	memset(&push, 0, sizeof(push));
	push.p0[0] = block->d;
	push.p0[1] = block->sd;
	push.p0[2] = block->op;
	push.p0[3] = block->length_px;
	memcpy(push.p1, block->gain, sizeof(block->gain));
	push.p1[3] = block->phi0;
	memcpy(push.rect, logo.rect, sizeof(push.rect));
	memcpy(push.scale_a, logo.scale_a, sizeof(push.scale_a));
	memcpy(push.scale_b, logo.scale_b, sizeof(push.scale_b));
	push.size[0] = (float)logo.width;
	push.size[1] = (float)logo.height;
	push.size[2] = logo.canvas_width;
	push.p2[0] = block->frame;
	push.p2[1] = logo.terms;
	push.p2[2] = logo.version >= 2;
	logo_draw(&push);
	logo.drawn_frame = block->frame;
	logo.output_valid = 1;
	return logo.output;
}

void xgpu_vulkan_logo_frame_end(void)
{
	uint32_t slot;

	if (!logo.ready)
		return;
	logo.frame++;
	logo_garbage_collect(0);
	if (logo.times)
	{
		for (slot = 0; slot < LOGO_TIMES_SLOTS; slot++)
			logo_times_read(slot);
	}
}

int xgpu_vulkan_logo_create(const struct xgpu_vulkan_logo_device *device)
{
	VkDescriptorSetLayoutBinding binding[LOGO_MAPS];
	VkDescriptorSetLayoutCreateInfo set;
	VkPushConstantRange push;
	VkPipelineLayoutCreateInfo layout;
	VkSamplerCreateInfo sampler;
	uint32_t index;

	memset(&logo, 0, sizeof(logo));
	logo.device = device->device;
	logo.cache = device->cache;
	logo.early_commands = device->early_commands;
	logo.timestamp_period = device->timestamp_period;
	if (!logo.early_commands)
		goto failed;
#define LOAD(name) logo.name = (PFN_##name)device->get_device_proc_addr(device->device, #name); if (!logo.name) goto failed;
	LOGO_FUNCTIONS(LOAD)
#undef LOAD
	memset(binding, 0, sizeof(binding));
	for (index = 0; index < LOGO_MAPS; index++)
	{
		binding[index].binding = index;
		binding[index].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		binding[index].descriptorCount = 1;
		binding[index].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
	}
	memset(&set, 0, sizeof(set));
	set.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	set.bindingCount = LOGO_MAPS;
	set.pBindings = binding;
	if (logo.vkCreateDescriptorSetLayout(logo.device, &set, NULL, &logo.set_layout) != VK_SUCCESS)
		goto failed;
	memset(&push, 0, sizeof(push));
	push.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
	push.size = sizeof(struct logo_push);
	memset(&layout, 0, sizeof(layout));
	layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	layout.setLayoutCount = 1;
	layout.pSetLayouts = &logo.set_layout;
	layout.pushConstantRangeCount = 1;
	layout.pPushConstantRanges = &push;
	if (logo.vkCreatePipelineLayout(logo.device, &layout, NULL, &logo.layout) != VK_SUCCESS)
		goto failed;
	memset(&sampler, 0, sizeof(sampler));
	sampler.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	sampler.magFilter = sampler.minFilter = VK_FILTER_LINEAR;
	sampler.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
	sampler.addressModeU = sampler.addressModeV = sampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	sampler.maxLod = 1000.0f;
	if (logo.vkCreateSampler(logo.device, &sampler, NULL, &logo.sampler) != VK_SUCCESS)
		goto failed;
	logo.ready = 1;
	return 1;
failed:
	host_logf(HOST_LOG_WARN, "vulkan: menu logo cannot be set up: its PNG is drawn");
	xgpu_vulkan_logo_destroy();
	return 0;
}

void xgpu_vulkan_logo_destroy(void)
{
	uint32_t index;

	if (!logo.device || !logo.vkDestroySampler)
	{
		memset(&logo, 0, sizeof(logo));
		return;
	}
	for (index = 0; index < LOGO_MAPS; index++)
		if (logo.maps[index])
			xgpu_vulkan_image_destroy(logo.maps[index]);
	if (logo.output)
		xgpu_vulkan_image_destroy(logo.output);
	if (logo.output_level_zero) logo.vkDestroyImageView(logo.device, logo.output_level_zero, NULL);
	if (logo.pool) logo.vkDestroyDescriptorPool(logo.device, logo.pool, NULL);
	logo_garbage_collect(1);
	if (logo.times) logo.vkDestroyQueryPool(logo.device, logo.times, NULL);
	if (logo.pipeline) logo.vkDestroyPipeline(logo.device, logo.pipeline, NULL);
	if (logo.vertex) logo.vkDestroyShaderModule(logo.device, logo.vertex, NULL);
	if (logo.fragment) logo.vkDestroyShaderModule(logo.device, logo.fragment, NULL);
	if (logo.sampler) logo.vkDestroySampler(logo.device, logo.sampler, NULL);
	if (logo.layout) logo.vkDestroyPipelineLayout(logo.device, logo.layout, NULL);
	if (logo.set_layout) logo.vkDestroyDescriptorSetLayout(logo.device, logo.set_layout, NULL);
	memset(&logo, 0, sizeof(logo));
}
