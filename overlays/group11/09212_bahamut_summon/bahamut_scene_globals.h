#ifndef OVL_09212_EXTERNS_H
#define OVL_09212_EXTERNS_H

#include "shared/battle/effect_api.h"
#include "bahamut_summon_scene.h"

/* Shared extern declarations for overlay container 09212. */
extern unsigned char g_particle_mgr[];
extern unsigned char *g_scene_work;
extern unsigned char g_effect_oef2_data[];
extern unsigned char g_stream_oef2_data[];

extern void model_trail_init(void *trail, void *resource);

#endif /* OVL_09212_EXTERNS_H */
