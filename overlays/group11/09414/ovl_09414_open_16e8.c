#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
struct Chr;
extern struct Chr *g_monster4_chr;
extern int g_effect_frame;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_sahagin_part;
extern float g_sahagin_part_pos[4];
extern char g_msg_sahagin_init[];


extern int effect_debug_log(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int sahagin_eaten_sahagin_init(void)
{
    effect_debug_log(g_msg_sahagin_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_sahagin_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    g_sahagin_part.pose.position.x = 0.0f;
    g_sahagin_part.pose.position.y = 0.0f;
    g_sahagin_part.pose.position.z = 0.0f;
    g_sahagin_part.pose.position.w = 1.0f;
    g_sahagin_part.pose.angles[0] = 0;
    g_sahagin_part.pose.angles[1] = 0;
    g_sahagin_part.pose.angles[2] = 0;
    g_sahagin_part.pose.angles[3] = 1;
    g_sahagin_part.pose.scale[2] = g_sahagin_part.pose.scale[1] = g_sahagin_part.pose.scale[0] = 0.125f;
    g_sahagin_part.pose.scale[3] = 1.0f;
    return 1;
}

int sahagin_eaten_sahagin_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    Ch_ElemGetPos(g_monster4_chr, 0xB, 0, (struct Vec4 *)g_sahagin_part_pos);
    g_sahagin_part.pose.position.x = g_sahagin_part_pos[0];
    g_sahagin_part.pose.position.y = g_sahagin_part_pos[1];
    g_sahagin_part.pose.position.z = g_sahagin_part_pos[2];
    pppSetMatrix(&g_sahagin_part);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(&g_sahagin_part, PARTICLE_STEP_CALLBACKS) == 0;
}
