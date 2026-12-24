#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float g_s3_move_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern int g_yuna_chr;
extern char g_msg_s3_move_init[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void mtx_make_scale_uniform(void *, float);
extern int effect_debug_log(char *, ...);
extern void func_01B04860(void *, float);

int macalania_spring3_s3_move_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_move_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1059499979f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

#define SHARED_FN macalania_spring3_s3_move_update
#define SHARED_S1 g_s3_move_y
#include "shared/func_01B01F78_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
