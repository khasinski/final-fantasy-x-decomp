#ifndef OVL_09555_EXTERNS_H
#define OVL_09555_EXTERNS_H

/* Shared extern declarations for overlay container 09555. */
extern int D_01B0AA58;
extern unsigned char g_particle_mgr[];
#include "ffx/oef2.h"
extern Oef2Hdr g_effect_oef2_data[];
extern unsigned char D_01BEC260[];
extern void particle_mgr_free(void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

#endif /* OVL_09555_EXTERNS_H */
