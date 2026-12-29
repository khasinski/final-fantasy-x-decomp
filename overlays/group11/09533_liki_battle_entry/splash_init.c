#include "shared/particle/particle_resource_bindings.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_splash_parts[];
struct Chr;
extern struct Chr *g_tidus_chr;
extern int g_effect_frame;
extern char g_msg_s0_splash_init[];

extern int effect_debug_log(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s0_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1724999994f;
    p->pose.scale[3] = 1.0f;
    Ch_ElemGetPos(g_tidus_chr, 0x25, 0, (struct Vec4 *)&p->pose.position.x);
    switch (p - g_splash_parts) {
    case 0:
        break;
    case 1:
        p->pose.position.x = -19.43784142f;
        p->pose.position.y = -106.4545898f;
        p->pose.position.z = -119.1160812f;
        p->pose.position.w = 1.0f;
        break;
    case 2:
        p->pose.position.x = -19.43784142f;
        p->pose.position.y = -106.4545898f;
        p->pose.position.z = -126.1160736f;
        p->pose.position.w = 1.0f;
        break;
    case 3:
        p->pose.position.x = -18.74062538f;
        p->pose.position.y = -107.749321f;
        p->pose.position.z = -121.3746033f;
        p->pose.position.w = 1.0f;
        break;
    }
    return 1;
}
