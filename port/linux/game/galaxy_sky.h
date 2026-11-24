/* GALAXY_SKY.H - the tags' side of the menu's particle galaxy (galaxy_sky.c;
port/linux/src/galaxy_image.h has the image) */

#ifndef GALAXY_SKY_H
#define GALAXY_SKY_H

void galaxy_sky_tags_loaded(void);
void galaxy_sky_tags_unloaded(void);
void galaxy_sky_begin_frame(void);
/* the texture-cache address the galaxy bitmap's pixels are loaded at (its
texture header's data word), or 0 while it is not resident */
unsigned long galaxy_sky_data(void);

#endif
