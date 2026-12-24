#include "looping_particle.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float g_flash_scale;
extern int g_effect_frame;
extern char g_msg_s1_flash_init[];


extern void effect_debug_log(char *, ...);

int yu_yevon_s1_flash_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_flash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(p, -11.0f, -80.0f, -7.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.127597004f);
    return 1;
}

int yu_yevon_s1_flash_update(Slot80 *p)
{
    SetPartScale(p, g_flash_scale);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
