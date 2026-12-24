#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern int g_effect_frame;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_pole_part;
extern float g_pole_pos[4];
extern char g_msg_pole_init[];


extern int effect_debug_log(char *, ...);

int sahagin_eaten_pole_init(void)
{
    float x, y, z;

    effect_debug_log(g_msg_pole_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_pole_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    /* The scheduler keeps the order of these stores where it can, so it is not free. */
    x = 16.6666718f;
    y = -40.2568626f;
    z = -154.371979f;
    g_pole_part.pose.position.w = 1.0f;
    g_pole_part.pose.scale[0] = 0.3125f;
    g_pole_part.pose.scale[1] = 0.3125f;
    g_pole_part.pose.scale[3] = 1.0f;
    g_pole_pos[1] = y;
    g_pole_pos[2] = z;
    g_pole_pos[3] = 1.0f;
    g_pole_part.pose.position.z = z;
    g_pole_part.pose.scale[2] = 0.3125f;
    g_pole_pos[0] = x;
    g_pole_part.pose.position.x = x;
    g_pole_part.pose.position.y = y;
    g_pole_part.pose.angles[0] = 0;
    g_pole_part.pose.angles[1] = 0;
    g_pole_part.pose.angles[2] = 0;
    g_pole_part.pose.angles[3] = 1;
    return 1;
}

int sahagin_eaten_pole_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    pppSetMatrix(&g_pole_part);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&g_pole_part, PARTICLE_STEP_CALLBACKS);
    return 1;
}
