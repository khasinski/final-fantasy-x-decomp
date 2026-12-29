#include "common.h"
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/oef2.h"

extern u8 g_work_mem[], g_effect_oef2_data[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_model_draw_work_buf;
extern u8 *g_unused_work_buf;
extern void *g_effect_oef2;
extern int g_effect_id;
extern void *g_reaper_sound_cue, *g_hit_sound_cue;
extern T6_PrOps g_particle_prop_ops[];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_caster_id, g_target_count;
struct Chr;
extern struct Chr *g_caster_chr;
extern void *g_target_ids;
extern u8 g_reaper_anchor_mtx[], g_tt_scene[], g_effect_timeline[];
extern void op_oef2_set2(char *);
extern int op_oef2_tex_clut_cue_multi(void *, u16, u16, int);
struct Oef2Hdr;
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern int Ch_DataRead(int);
extern void ChN_ReadSystemMGRPstart(int, int);
extern int MsGetEff2Chr(int);
extern struct Chr *MsGetChrHandle(int);
extern void *MsGetTargetRandomList(int, int *, int);
extern void reaper_compute_anchor_mtx(void *, void *);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void get_targets(void **out, int id, int *count)
{
    *out = MsGetTargetRandomList(id, count, 0);
}

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena, void **set, int *id_slot, u8 **end, u8 **last)
{
    *work = arena;
    *middle = arena + 0x80000;
    *end = arena + 0x100000;
    *last = arena + 0x180000;
    *set = g_effect_oef2_data;
    *id_slot = id;
}

int EFFECT_SETUP(int id)
{
    int n;
#ifdef FFX_EFFECT_JP
    g_effect_id = id;
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_model_draw_work_buf = g_ppp_packet_buf + 0x80000;
    g_unused_work_buf = g_model_draw_work_buf + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
#else
    init_resources(&g_particle_heap_buf, id, &g_ppp_packet_buf, g_work_mem, &g_effect_oef2, &g_effect_id, &g_model_draw_work_buf, &g_unused_work_buf);
#endif
    op_oef2_set2((char *)g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    load_se(&g_reaper_sound_cue, g_effect_oef2, 0);
    load_se(&g_hit_sound_cue, g_effect_oef2, 1);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    g_caster_id = MsGetEff2Chr(g_effect_id);
    g_caster_chr = MsGetChrHandle(g_caster_id);
    get_targets(&g_target_ids, g_effect_id, &g_target_count);
#ifdef FFX_EFFECT_JP
    for (n = 0; n < g_target_count; n++) {
    }
#else
    n = g_target_count;
    if (n > 0) {
        do {
            n--;
        } while (n != 0);
    }
#endif
    reaper_compute_anchor_mtx(g_reaper_anchor_mtx, g_caster_chr);
    timed_effect_ring_init_quiet(g_tt_scene, g_effect_timeline, EFFECT_COUNT);
    return 1;
}
