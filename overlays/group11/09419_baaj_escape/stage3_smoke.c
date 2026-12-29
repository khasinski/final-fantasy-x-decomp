#include "shared/particle/looping_particle.h"

extern int g_effect_frame;
extern char g_msg_s3_smoke_init[];


extern int effect_debug_log(char *, ...);

void geosgano_escape_s3_smoke_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_smoke_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 10), 1);
    SetPartPosition(p, -1.0f, -40.5f, 18.0f);
    SetPartAngles(p, 0, -0xE000, 0);
    SetPartScale(p, 0.09249600023f);
}

int geosgano_escape_s3_smoke_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    return RunLoopingPart(p, 10);
}
