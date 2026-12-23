#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapMgr D_01B00878;
extern u8 D_01B00BB0[];

extern void func_01B04148(void *, float);

s32 death_scythe_slash_update(Slot80 *s2) {
    func_01B04148(D_01B00BB0, 208.333333f);
    sceVu0CopyMatrix(g_pppWorldMatrix, D_01B00BB0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00878);
    return _pppRunPart(s2, PARTICLE_STEP_CALLBACKS) == 0;
}
