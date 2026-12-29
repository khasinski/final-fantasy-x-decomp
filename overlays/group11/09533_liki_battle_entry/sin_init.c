#include "shared/particle/particle_resource_bindings.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_sin_parts[];
extern void *g_monster1_chr;
extern s32 g_effect_frame;
extern u8 g_msg_s4_sin_init[];

extern int effect_debug_log(void *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_sin_init(Slot80 *p)
{
    float s;

    effect_debug_log(g_msg_s4_sin_init, g_effect_frame);
    Ch_ElemGetPos(g_monster1_chr, 0x6E, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.x = 0.917477011680603f;
    p->pose.position.z = -28.732973098754883f;
    if (p - g_sin_parts == 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
        s = 0.1875f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
        p->pose.position.y += -10.0f;
        p->pose.position.y += -10.0f;
        s = 0.625f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
