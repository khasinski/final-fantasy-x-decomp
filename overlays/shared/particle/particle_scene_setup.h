#ifndef FFX_PARTICLE_SCENE_SETUP_H
#define FFX_PARTICLE_SCENE_SETUP_H

#include "shared/battle/resident_api.h"
#include "particle_config.h"
#include "particle_resource_bindings.h"

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern struct Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;

/* Start of the scenes with one heap: 0x80000 bytes for the particles and the packets behind them, then the textures of the
 * effect file and its particle configuration. */
static inline void SetupSceneParticles(int effectId)
{
    u8 *mem = g_work_mem;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_effect_id = effectId;
    g_effect_oef2 = (struct Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = (HeapCfg *)P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
}

#endif
