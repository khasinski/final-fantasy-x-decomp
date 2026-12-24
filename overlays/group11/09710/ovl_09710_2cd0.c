#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float g_yuna_ripple_y;
extern float g_tidus_ripple_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_s3_ripple_parts[];
extern int g_effect_frame;
extern int g_tidus_chr;
extern int g_yuna_chr;
extern char g_msg_s3_hamon_init[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, int, float, float);
extern int effect_debug_log(char *, ...);

int macalania_spring3_s3_ripple_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07624399662f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

#define SHARED_FN macalania_spring3_s3_ripple_update
#define SHARED_S1 g_s3_ripple_parts
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
