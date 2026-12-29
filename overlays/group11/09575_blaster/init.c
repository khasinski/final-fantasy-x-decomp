/* Effect 09575 (Blaster, Hyper Blaster, the version that can kill at once): init of the scene. It loads the particles
 * and picks one of two equal timelines by the motion of the caster. At frame 22 a particle and a sound start at the
 * caster; at frame 32 the damage is applied to the first target, and a hit particle appears there only if the attack
 * inflicts death. 09574 is the twin for petrification. */
#include "ffx/oef2.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/ego/effect_scheduler.h"
extern u8 g_work_mem[];
extern Oef2Hdr g_effect_oef2_data;
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_motion_177_effect_timeline[];
extern u8 g_motion_185_effect_timeline[];
extern u8 g_motion_177_tt_scene[];
extern u8 g_motion_185_tt_scene[];

extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern void *g_beam_sound_cue;
extern void *g_hit_sound_cue;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_caster_id;
extern struct Chr *g_caster_chr;
extern int g_target_id;
extern struct Chr *g_target_chr;
extern int g_caster_motion_variant;
extern int g_death_inflicted;

extern int MsGetMotionNum(int);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

#ifndef FFX_EFFECT_JP
static __inline__ void init_resources(int id, Oef2Hdr **resource_slot, u8 **work1_slot, int *id_slot)
{
    *resource_slot = &g_effect_oef2_data;
    *work1_slot = g_work_mem;
    g_ppp_packet_buf = g_work_mem + 0x80000;
    *id_slot = id;
}
#endif

int blaster_init(int eff_id)
{
    int target_count;
    int damage_status;
    u8 *target_ids;
    int motion;

#ifdef FFX_EFFECT_JP
    g_effect_id = eff_id;
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_effect_oef2 = &g_effect_oef2_data;
#else
    init_resources(eff_id, &g_effect_oef2, &g_particle_heap_buf, &g_effect_id);
#endif
    op_oef2_set2((char *)g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_beam_sound_cue, g_effect_oef2, 0);
    load_se(&g_hit_sound_cue, g_effect_oef2, 1);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    g_caster_id = MsGetEff2Chr(g_effect_id);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    target_ids = MsGetTargetList(g_effect_id, &target_count);
    g_target_id = *target_ids;
    g_target_chr = MsGetChrHandle(g_target_id);
    motion = MsGetMotionNum(g_caster_id);
    if (motion == 0xB1) {
        g_caster_motion_variant = 0;
    } else if (motion == 0xB9) {
        g_caster_motion_variant = 1;
    }
    if (g_caster_motion_variant == 0) {
        timed_effect_ring_init_quiet(g_motion_177_tt_scene, g_motion_177_effect_timeline, 5);
    } else {
        timed_effect_ring_init_quiet(g_motion_185_tt_scene, g_motion_185_effect_timeline, 5);
    }
    MsGetDamageStatus(g_effect_id, g_target_id, &damage_status, 0, 0, 0, 0, 0);
    g_death_inflicted = damage_status & 1;
    return 1;
}
