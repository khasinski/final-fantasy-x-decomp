#include "shared/particle/particle_resource_bindings.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_hit_parts[];
struct Chr;
struct Vec4;
extern struct Chr *g_monster2_chr;
extern struct Chr *g_monster3_chr;
extern int g_effect_frame;
extern char g_msg_s2_hit_init[];

extern int effect_debug_log(char *, ...);
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_hit_init(Slot80 *p)
{
    effect_debug_log(g_msg_s2_hit_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0625f;
    p->pose.scale[3] = 1.0f;
    if (p - g_hit_parts == 0) {
        Ch_ElemGetPos(g_monster2_chr, 5, 0, (struct Vec4 *)&p->pose.position.x);
    } else {
        Ch_ElemGetPos(g_monster3_chr, 5, 0, (struct Vec4 *)&p->pose.position.x);
    }
    return 1;
}
