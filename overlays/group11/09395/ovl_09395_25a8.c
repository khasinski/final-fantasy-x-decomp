#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B00954;
extern HeapMgr D_01B009D8;
extern Slot80 D_01B00B10[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];



int mega_death_target_part2_update(Slot80 *p)
{
    int idx = p - D_01B00B10;
    float s;

    if (D_01B00F58 - 1 < idx) {
        return 0;
    }
    if (D_01B00F60[idx] == 0) {
        return 0;
    }
    s = D_01B00954;
    p->pose.scale[3] = 1.0f;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &D_01B009D8;
        g_PppCurrentHeapMgr = h;
    }
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
