#ifndef OVL_09351_EXTERNS_H
#define OVL_09351_EXTERNS_H

#include "p8_api.h"

/* Shared extern declarations for overlay container 09351. */
extern int g_target_count;
extern unsigned char g_particle_mgr[];
extern unsigned char D_01B13FE0[];
extern unsigned char g_se_oef2_data[];

struct AnimatedParticleSlot;
extern struct AnimatedParticleSlot *animated_particle_pool_alloc(void);

#endif /* OVL_09351_EXTERNS_H */
