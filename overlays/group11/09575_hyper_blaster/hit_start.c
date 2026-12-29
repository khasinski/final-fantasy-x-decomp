#include "shared/particle/particle_resource_bindings.h"

extern float g_hit_part_scale;
extern void *g_hit_sound_cue;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern sptr g_target_chr;
extern int g_death_inflicted;
extern float g_hit_pos[];

struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *pos, int b);

#ifndef FFX_EFFECT_JP
static __inline__ void start_part(HeapMgr *env, Slot80 *p, HeapMgr **envslot)
{
    DISC_WORD(PppPdt) *args = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
    *envslot = env;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, args[0]), 1);
}
#endif

int blaster_hit_part_start(Slot80 *p)
{
#ifdef FFX_EFFECT_JP
    DISC_WORD(PppPdt) *args = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, args[0]), 1);
#else
    start_part(&g_particle_heap_mgr, p, &g_PppCurrentHeapMgr);
#endif
    Ch_OptposGet((struct Chr *)g_target_chr, 0x10, &p->pose.position.x);
    {
#ifdef FFX_EFFECT_JP
        float s = g_hit_part_scale;
        p->pose.scale[0] = s;
        p->pose.scale[1] = s;
        p->pose.scale[2] = s;
        p->pose.scale[3] = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        Ch_OptposGet((struct Chr *)g_target_chr, 0x10, g_hit_pos);
#else
        /* DEBT(REG): keep the character handle in a0 during the transform writes. */
        register sptr actor __asm__("$4");
        /* DEBT(CAST): the scale is no constant (0db0 reads it anew after stores); read as one, it does not hold up the stores. */
        float s = *(const float *)&g_hit_part_scale;
        p->pose.angles[3] = 1;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        actor = *(volatile sptr *)&g_target_chr;
        p->pose.scale[3] = 1.0f;
        p->pose.scale[0] = s;
        p->pose.scale[1] = s;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.scale[2] = s;
        Ch_OptposGet((struct Chr *)actor, 0x10, g_hit_pos);
#endif
    }
    if (g_death_inflicted != 0) {
        op_oef2_se_3d_on(g_hit_sound_cue, g_hit_pos, 0x100);
    }
    return 1;
}
