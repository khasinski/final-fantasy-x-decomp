#include "looping_particle.h"
/* Battle-effect overlay 09709: 0x01B015C0..0x01B0175C */
#include "ovl_globals.h"
#include "externs.h"

extern float g_swim_surface_y;
extern char g_msg_s1_swim_init[];

int effect_debug_log(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void sceVu0MulMatrix(void *, void *, void *);

int macalania_spring2_swim_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_swim_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.0900000036f);
    return 1;
}

int macalania_spring2_swim_update(Slot80 *p)
{
    Ch_ElemGetPos(g_tidus_chr, 7, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = g_swim_surface_y;
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    return RunLoopingPart(p, 13);
}
