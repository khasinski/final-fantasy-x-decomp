#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"

extern float g_leg_surface_y;
extern Slot80 g_leg_parts[];
extern char g_msg_s1_leg_init[];


extern int effect_debug_log(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int macalania_spring1_leg_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_leg_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.127597004f);
    return 1;
}

int macalania_spring1_leg_update(Slot80 *p)
{
    if (p - g_leg_parts == 0) {
        Ch_ElemGetPos(g_tidus_chr, 0xBA, 0, (struct Vec4 *)&p->pose.position.x);
        p->pose.position.y = g_leg_surface_y;
    } else {
        Ch_ElemGetPos(g_tidus_chr, 0xBE, 0, (struct Vec4 *)&p->pose.position.x);
        p->pose.position.y = g_leg_surface_y;
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    return RunLoopingPart(p, 3);
}
