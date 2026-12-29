#include "shared/particle/looping_particle.h"
/* Battle-effect overlay 09709: 0x01B011B0..0x01B013BC */

#include "shared/battle/resident_api.h"
#include "scene_state.h"
extern float g_ripple_yuna_surface_y;
extern float g_ripple_tidus_surface_y;
extern Slot80 g_ripple_parts[];
extern struct Chr *g_yuna_chr;
extern char g_msg_s1_hamon_init[];

int effect_debug_log(char *, ...);
void lake_build_surface_mtx_bone(float (*)[4], void *, int, float, float);

int macalania_spring2_ripple_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    if (p - g_ripple_parts == 0) {
        SetPartScale(p, 0.0555990003f);
    } else {
        SetPartScale(p, 0.0588990003f);
    }
    return 1;
}

int macalania_spring2_ripple_update(Slot80 *p)
{
    float m[4][4];

    if (p - g_ripple_parts == 0) {
        lake_build_surface_mtx_bone(m, g_yuna_chr, 3, g_ripple_yuna_surface_y, p->pose.scale[0]);
    } else {
        lake_build_surface_mtx_bone(m, g_tidus_chr, 3, g_ripple_tidus_surface_y, p->pose.scale[0]);
    }
    sceVu0CopyMatrix(g_pppWorldMatrix, m);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    return RunLoopingPart(p, 13);
}
