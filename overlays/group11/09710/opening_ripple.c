#include "shared/particle/looping_particle.h"
#include "shared/battle/resident_api.h"
#include "ripple_heights.h"
extern Slot80 g_s1_ripple_parts[];


extern void lake_build_surface_mtx_bone3(void *, void *, float, float);

int macalania_spring3_s1_ripple_update(Slot80 *p)
{
    float m[4][4];

    if (p - g_s1_ripple_parts == 0) {
        lake_build_surface_mtx_bone3(m, g_yuna_chr, g_yuna_ripple_y, p->pose.scale[0]);
        sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    } else {
        lake_build_surface_mtx_bone3(m, g_tidus_chr, g_tidus_ripple_y, p->pose.scale[0]);
        sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    }
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    return RunLoopingPart(p, 13);
}
