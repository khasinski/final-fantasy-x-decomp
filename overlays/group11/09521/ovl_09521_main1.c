#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef struct SceneVector_09521_main1 {
    float x, y, z, w;
} __attribute__((aligned(8))) SceneVector_09521_main1;


extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_kicksplash_part;
extern Slot80 g_landsplash_part;

extern u8 g_splash_particle_pools[];
extern float g_kicksplash_pos[4];

extern char g_msg_s5_kicksplash_init[];
extern char g_msg_s5_kicksplash_close[];
extern char g_msg_s5_landsplash_init[];
extern SceneVector_09521_main1 g_landsplash_fixed_pos;
extern char g_msg_s5_landsplash_close[];

void besaid_splash_spawn_droplet(void *, void *, float *);
int effect_debug_log(char *, ...);
struct Chr;

int besaid_splash_emit_tidus_droplets(void)
{
    float v[4];
    int i;

    Ch_OptposGet(g_tidus_chr, 6, v);
    for (i = 0; i < 5; i++) {
        besaid_splash_spawn_droplet(g_splash_particle_pools, g_splash_shape_anim, v);
    }
    return 1;
}

int besaid_splash_kick_init(void)
{
    effect_debug_log(g_msg_s5_kicksplash_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_kicksplash_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    g_kicksplash_part.pose.position.x = 0.0f;
    g_kicksplash_part.pose.position.y = 0.0f;
    g_kicksplash_part.pose.position.z = 0.0f;
    g_kicksplash_part.pose.position.w = 1.0f;
    g_kicksplash_part.pose.angles[0] = 0;
    g_kicksplash_part.pose.angles[1] = 0;
    g_kicksplash_part.pose.angles[2] = 0;
    g_kicksplash_part.pose.angles[3] = 1;
    g_kicksplash_part.pose.scale[2] = g_kicksplash_part.pose.scale[1] = g_kicksplash_part.pose.scale[0] = 0.0625f;
    g_kicksplash_part.pose.scale[3] = 1.0f;
    Ch_ElemGetPos(g_tidus_chr, 0x55, 0, (struct SceneVector_09521_main1 *)g_kicksplash_pos);
    return 1;
}

int besaid_splash_kick_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_kicksplash_part.pose.position.x = g_kicksplash_pos[0];
    g_kicksplash_part.pose.position.y = g_kicksplash_pos[1];
    g_kicksplash_part.pose.position.z = g_kicksplash_pos[2];
    pppSetMatrix(&g_kicksplash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&g_kicksplash_part, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int besaid_splash_kick_close(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_kicksplash_part);
    effect_debug_log(g_msg_s5_kicksplash_close);
    return 1;
}

int besaid_splash_land_init(void)
{
    effect_debug_log(g_msg_s5_landsplash_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_landsplash_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    g_landsplash_part.pose.position.x = 0.0f;
    g_landsplash_part.pose.position.y = 0.0f;
    g_landsplash_part.pose.position.z = 0.0f;
    g_landsplash_part.pose.position.w = 1.0f;
    g_landsplash_part.pose.angles[0] = 0;
    g_landsplash_part.pose.angles[1] = 0;
    g_landsplash_part.pose.angles[2] = 0;
    g_landsplash_part.pose.angles[3] = 1;
    g_landsplash_part.pose.scale[2] = g_landsplash_part.pose.scale[1] = g_landsplash_part.pose.scale[0] = 0.05f;
    g_landsplash_part.pose.scale[3] = 1.0f;
    return 1;
}

int besaid_splash_land_update(void)
{
    SceneVector_09521_main1 v = g_landsplash_fixed_pos;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_landsplash_part.pose.position.x = v.x;
    g_landsplash_part.pose.position.y = v.y + 5.0f;
    g_landsplash_part.pose.position.z = v.z;
    pppSetMatrix(&g_landsplash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&g_landsplash_part, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int besaid_splash_land_close(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_landsplash_part);
    effect_debug_log(g_msg_s5_landsplash_close);
    return 1;
}
