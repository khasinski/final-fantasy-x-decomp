#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_ballup_part;
extern float g_ballup_pos[4];
extern char g_msg_scene_ballup_init[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern int effect_debug_log(char *, ...);

void blitzoff_ballup_init(void)
{
    effect_debug_log(g_msg_scene_ballup_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_ballup_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    g_ballup_part.pose.position.x = 0.0f;
    g_ballup_part.pose.position.y = 0.0f;
    g_ballup_part.pose.position.z = 0.0f;
    g_ballup_part.pose.position.w = 1.0f;
    g_ballup_part.pose.angles[0] = 0;
    g_ballup_part.pose.angles[1] = 0;
    g_ballup_part.pose.angles[2] = 0;
    g_ballup_part.pose.angles[3] = 1;
    g_ballup_part.pose.scale[0] = 0.03125f;
    g_ballup_part.pose.scale[1] = 0.0375000015f;
    g_ballup_part.pose.scale[2] = 0.03125f;
    g_ballup_part.pose.scale[3] = 1.0f;
    g_ballup_pos[0] = 0.0f;
    g_ballup_pos[1] = -505.0f;
    g_ballup_pos[2] = 0.0f;
    g_ballup_pos[3] = 1.0f;
}

#define SHARED_FN blitzoff_ballup_update
#define SHARED_S1 g_ballup_part
#define SHARED_S2 g_ballup_pos
#include "shared/func_01B05660_09549.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
