/*
SKY_LAYERS.H

ui.map's sky layers under the menu's particle galaxy (the space nebula,
the stars and the star mask) drawn from our own procedural tiles, baked once
as the menu loads (sky_layers.c). The tags' side, which finds the bitmaps,
is port/linux/game/galaxy_sky.c. Without HALO_VULKAN, or with the setting
display.menu_galaxy "off", nothing is registered and the bitmaps are drawn.
*/

#ifndef SKY_LAYERS_H
#define SKY_LAYERS_H

enum
{
	SKY_LAYER_NEBULA,
	SKY_LAYER_STARS,
	SKY_LAYER_MASK,
	SKY_LAYER_COUNT
};

/* the baked images registered in the layers' bitmaps' places */
void sky_layers_register(void);
void sky_layers_forget(void);
/* the image for a texture whose data word is data, and its levels, or 0 */
unsigned int sky_layers_texture(unsigned long data, unsigned long *levels);

#endif
