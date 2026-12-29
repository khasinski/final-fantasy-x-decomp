#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"

extern float g_spirit2_scale;
extern int g_effect_frame;
extern char g_msg_s1_spirit2_init[];


extern int effect_debug_log(char *, ...);

int yu_yevon_s1_spirit2_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_spirit2_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.127597004f);
    return 1;
}

int yu_yevon_s1_spirit2_update(Slot80 *p)
{
    SetPartScale(p, g_spirit2_scale);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    return RunLoopingPart(p, 2);
}
