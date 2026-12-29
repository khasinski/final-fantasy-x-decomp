#include "shared/particle/looping_particle.h"
extern float g_rise_splash_y;
extern int g_effect_frame;
struct Chr;
extern struct Chr *g_tidus_chr;
extern char g_msg_s1_splash_rise_init[];

extern int effect_debug_log(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int macalania_spring3_rise_splash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_splash_rise_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.01647759974f);
    Ch_ElemGetPos(g_tidus_chr, 3, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = g_rise_splash_y;
    return 1;
}
