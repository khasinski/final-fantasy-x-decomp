#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B007AC;
extern HeapMgr D_01B00808;
extern s32 D_01B009C4;


s32 func_01B01648(Slot80 *s1) {
    float f;

    if (D_01B009C4 == 0) {
        return 0;
    }
    f = D_01B007AC;
    s1->pose.scale[3] = 1.0f;
    s1->pose.scale[2] = s1->pose.scale[1] = s1->pose.scale[0] = f;
    func_002675B0(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00808);
    return func_00267FA0(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
