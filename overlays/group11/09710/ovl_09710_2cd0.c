#include "looping_particle.h"
#include "ovl_resident.h"
extern float g_yuna_ripple_y;
extern float g_tidus_ripple_y;
extern Slot80 g_s3_ripple_parts[];
extern int g_effect_frame;
extern struct Chr *g_tidus_chr;
extern struct Chr *g_yuna_chr;
extern char g_msg_s3_hamon_init[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, struct Chr *, float, float);
extern int effect_debug_log(char *, ...);

int macalania_spring3_s3_ripple_init(Slot80 *p)
{
    effect_debug_log(g_msg_s3_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.07624399662f);
    return 1;
}

#define SHARED_FN macalania_spring3_s3_ripple_update
#define SHARED_S1 g_s3_ripple_parts
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
