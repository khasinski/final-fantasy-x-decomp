#include "shared/particle/particle_resource_bindings.h"
#include "shared/beam_state.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_target_chr;
extern s32 g_stone_inflicted;

struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *a, int b);

#ifndef FFX_EFFECT_JP
static __inline__ void start_part(HeapMgr *env, Slot80 *p, HeapMgr **envslot)
{
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
    *envslot = env;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
}
#endif

int blaster_beam_part_start(Slot80 *p)
{
    float s;
#ifdef FFX_EFFECT_JP
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
#else
    s32 flag;
    start_part(&g_particle_heap_mgr, p, &g_PppCurrentHeapMgr);
#endif
    Ch_OptposGet(g_target_chr, 0x10, &p->pose.position.x);

    s = g_hit_part_scale;
#ifndef FFX_EFFECT_JP
    flag = g_stone_inflicted;
#endif
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;

#ifdef FFX_EFFECT_JP
    if (g_stone_inflicted != 0) {
#else
    if (flag != 0) {
#endif
        op_oef2_se_3d_on(g_hit_sound_cue, &p->pose.position.x, 0x100);
    }
    return 1;
}
