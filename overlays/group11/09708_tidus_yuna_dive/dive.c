#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"
extern float g_dive_surface_y;
extern char g_msg_s1_dive_init[];

extern int effect_debug_log(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

#include "shared/battle/environment/lake_surface_matrix.inc.c"

int macalania_spring1_dive_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_dive_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.0354500003f);
    return 1;
}

int macalania_spring1_dive_update(Slot80 *p)
{
    Ch_ElemGetPos(g_tidus_chr, 3, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = g_dive_surface_y;
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    return RunLoopingPart(p, 6);
}
