#ifndef OVL_09348_EXTERNS_H
#define OVL_09348_EXTERNS_H

#include "p8_api.h"

/* Shared extern declarations for overlay container 09348. */
extern unsigned char g_particle_mgr_cfg0[];
extern unsigned char *g_shape_packet_buf;
extern unsigned char g_effect_oef2_data[];
extern unsigned char g_tex_se_oef2_data[];

struct AnimatedParticleSlot;
extern struct AnimatedParticleSlot *animated_particle_pool_alloc(void);

#endif /* OVL_09348_EXTERNS_H */
