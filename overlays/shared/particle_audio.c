#include "shared/particle/particle_resource_bindings.h"
#include "beam_state.h"

extern float g_beam_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;

struct Chr;
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *a, int b);

int effect_ppp_start_part_with_3d_se(Slot80 *p)
{
    float mtx[16];

    Ch_GetRootGlobalMatrix(g_caster_chr, mtx);
    {
        HeapMgr **p3924 = &g_PppCurrentHeapMgr;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
        HeapMgr *env = &g_particle_heap_mgr;
        *p3924 = env;
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    }

    p->pose.position.x = 0.0f;
    {
        float s = g_beam_scale;
        /* DEBT(REG): Keep one in $f0 to avoid an extra move. */
        register float one __asm__("$f0") = 1.0f;
        p->pose.position.w = one;
        p->pose.angles[3] = 1;
        p->pose.position.y = 0.0f;
        p->pose.position.z = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.scale[0] = s;
        p->pose.scale[1] = s;
        p->pose.scale[2] = s;
        p->pose.scale[3] = one;
    }

    op_oef2_se_3d_on(g_beam_sound_cue, &mtx[12], 0x100);
    return 1;
}
