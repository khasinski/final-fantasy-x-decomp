#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B00FB8..0x01B01160 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float g_ripple_light_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
struct Chr;
extern struct Chr *g_tidus_chr;
extern char g_msg_s1_hamonlight_init[];

int effect_debug_log(char *, ...);
void lake_build_surface_mtx_bone(float (*)[4], void *, int, float, float);

#define SHARED_FN lake_ripple_light_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_s1_hamonlight_init
#define SHARED_S3 g_effect_frame
#define SHARED_S4 g_particle_heap_mgr
#define SHARED_S5 g_particle_cfg
#include "shared/func_01B01378_09708.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

int macalania_spring2_ripple_light_update(Slot80 *p)
{
    float m[4][4];

    lake_build_surface_mtx_bone(m, g_tidus_chr, 0x74, g_ripple_light_surface_y, p->pose.scale[0]);
    sceVu0CopyMatrix(g_pppWorldMatrix, m);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    }
    return 1;
}
