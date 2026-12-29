#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"
extern int g_tt_scene;
extern float g_ripple2_tidus_surface_y;
extern float g_ripple2_yuna_surface_y;
extern Slot80 g_ripple2_parts[];
extern char g_msg_s1_hamon2_init[];


extern int effect_debug_log(char *, ...);

int macalania_spring1_ripple2_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon2_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 13), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    if (p - g_ripple2_parts == 0) {
        SetPartScale(p, 0.0762439966f);
    } else {
        SetPartScale(p, 0.0494199991f);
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
    return RunLoopingPart(p, 13);
}
