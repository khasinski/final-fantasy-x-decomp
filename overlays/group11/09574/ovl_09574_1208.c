#include "ffx/oef2.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
#include "p6_overlay.h"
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
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_caster_id;
extern int g_target_id;
extern struct Chr *g_target_chr;
extern int g_caster_motion_variant;
extern int g_stone_inflicted;

extern int MsGetMotionNum(int);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, int *id_slot)
{
    /* DEBT(ORDER): preserve the resource binding before arena initialization. */
    *(Oef2Hdr *volatile *)&g_effect_oef2 = &g_effect_oef2_data;
    *work = g_work_mem;
    g_ppp_packet_buf = g_work_mem + 0x80000;
    *id_slot = id;
}

static __inline__ void finish_setup(int input)
{
    int value;
    int *out;
    int mode;
    out = &g_stone_inflicted;
    value = input;
    mode = g_caster_motion_variant;
    value >>= 2;
    value &= 1;
    *out = value;
    if (mode == 0) {
        timed_effect_ring_init_quiet(g_motion_177_tt_scene, g_motion_177_effect_timeline, 5);
    } else {
        timed_effect_ring_init_quiet(g_motion_185_tt_scene, g_motion_185_effect_timeline, 5);
    }
}

int blaster_beam_init(int a0)
{
    int sp00;
    int sp04;
    u8 *p;
    int v;

    init_resources(&g_particle_heap_buf, a0, &g_effect_id);
    op_oef2_set2((char *)&g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_beam_sound_cue, g_effect_oef2, 0);
    load_se(&g_hit_sound_cue, g_effect_oef2, 1);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    g_caster_id = MsGetEff2Chr(g_effect_id);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    p = MsGetTargetList(g_effect_id, &sp00);
    g_target_id = *p;
    g_target_chr = MsGetChrHandle(g_target_id);
    v = MsGetMotionNum(g_caster_id);
    if (v == 0xB1) {
        g_caster_motion_variant = 0;
    } else if (v == 0xB9) {
        g_caster_motion_variant = 1;
    }
    MsGetDamageStatus(g_effect_id, g_target_id, &sp04, 0, 0, 0, 0, 0);
    finish_setup(sp04);
    return 1;
}
