#include "particle_runtime.h"
#include "common.h"

extern s32 D_01B007F8;
extern HeapCfg *D_01B007FC;
extern HeapMgr D_01B00800;
extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern float D_01B009C0[4];

void sceVu0CopyVector(void *, void *);
void func_00294968(s32, void *, s32);

s32 ovl_09734_16d0(Slot80 *s0) {
    float v[4];
    float s;

    {
        PppPdt **parts = D_01B007FC->parts;
        g_PppCurrentHeapMgr = &D_01B00800;
        _pppStartPart(s0, 0x1000, parts[0], 1);
    }
    s = D_01B007A0;
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = s;
    s0->pose.scale[1] = s;
    s0->pose.scale[2] = s;
    s0->pose.scale[3] = 1.0f;
    sceVu0CopyVector(v, D_01B009C0);
    v[1] = D_01B009C0[1] + D_01B007A4 * D_01B00798;
    func_00294968(D_01B007F8, v, 256);
    return 1;
}
