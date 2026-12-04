/* LOGO_IMAGE.H - live Vulkan main-menu logo (logo_image.c). */

#ifndef LOGO_IMAGE_H
#define LOGO_IMAGE_H

void logo_image_maps(const unsigned char *data, unsigned long size);
/* the live image, at its maps' canvas size (the PNG it replaces), or 0 */
unsigned int logo_image_texture(unsigned long *levels);
/* the menu camera this frame: its forward and up axes (world), vertical field of
view (radians) and width over height */
void logo_image_camera(const float forward[3], const float up[3], float vertical_field_of_view, float aspect);
void logo_image_begin_frame(void);
void logo_image_forget(void);

#endif
