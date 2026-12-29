/* Effect 09473 (Death): loads the resources of the effect and sets up a timeline with two entries for the first
 * target. One applies the damage in the first frame; the other starts a particle with a 3D sound at the target
 * (particle_start.c) and runs until the particle is done. scene_update.c steps the timeline every frame and then
 * ends the effect. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"
extern u8 g_work_mem[];
extern struct Oef2Hdr g_effect_oef2_data;
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_timeline[];
extern u8 g_tt_scene[];

extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern struct Oef2Hdr *g_effect_oef2;
extern void *g_sound_cue_0;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_target_id;
extern struct Chr *g_target_chr;

extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **end, u8 *arena, int *id_slot)
{
    *end = arena + 0x80000;
    g_effect_oef2 = &g_effect_oef2_data;
    *work = arena;
    *id_slot = id;
}

int instant_death_init(int eff_id)
{
    int target_count;
    u8 *targets;

#ifdef FFX_EFFECT_JP
    g_effect_id = eff_id;
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_effect_oef2 = &g_effect_oef2_data;
#else
    init_resources(&g_particle_heap_buf, eff_id, &g_ppp_packet_buf, g_work_mem, &g_effect_id);
#endif
    op_oef2_set2((char *)g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_sound_cue_0, g_effect_oef2, 0);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init_quiet(g_tt_scene, g_effect_timeline, 2);
    targets = MsGetTargetList(g_effect_id, &target_count);
    g_target_id = *targets;
    g_target_chr = MsGetChrHandle(g_target_id);
    return 1;
}
