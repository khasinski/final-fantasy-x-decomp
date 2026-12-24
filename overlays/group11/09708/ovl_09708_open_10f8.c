#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern int g_tt_scene;
extern float g_ripple2_tidus_surface_y;
extern float g_ripple2_yuna_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_ripple2_parts[];
extern char g_msg_s1_hamon2_init[];


extern int effect_debug_log(char *, ...);

int macalania_spring1_ripple2_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon2_init, g_effect_frame);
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
    if (p - g_ripple2_parts == 0) {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0762439966f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0494199991f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}

int macalania_spring1_ripple2_update(Slot80 *p)
{
    float m[4][4];

    if (p - g_ripple2_parts == 0) {
        lake_build_surface_mtx_bone3(m, g_tidus_chr, g_ripple2_tidus_surface_y, p->pose.scale[0]);
        if (g_tt_scene >= 0xB91) {
            if (FadeParticleAlpha(p, 0x199) <= 0) {
                return 0;
            }
        }
    } else {
        lake_build_surface_mtx_bone3(m, g_yuna_chr, g_ripple2_yuna_surface_y, p->pose.scale[0]);
    }
    sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    }
    return 1;
}
