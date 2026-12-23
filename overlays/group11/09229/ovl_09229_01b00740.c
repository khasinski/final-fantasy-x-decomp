#include "scene.h"

s32 earthquake_init(s32 arg0) {
    Mat4 m00;
    SceneVector v40;
    SceneVector v50;
    u8 *targets;
    s32 i;

    D_01B01A30 = arg0;
    D_01D01C04 = MsGetEff2Chr(arg0);
    targets = MsGetTargetList(D_01B01A30, &D_01D01C0C);
    D_01D01C08 = MsGetChrHandle(D_01D01C04);
    D_01D01ED0 = (s32)((Ch_GetDir(D_01D01C08) * 32768.0f) / 3.14159274f);

    for (i = 0; i < D_01D01C0C; i++) {
        SceneTarget *t = &D_01D01C10[i];
        s32 id = targets[i];
        t->id = id;
        t->chr = MsGetChrHandle(id);
        Ch_GetRootGlobalMatrix(t->chr, t->root.matrix);
        t->displaced.row[0] = t->root.row[0];
        t->displaced.row[1] = t->root.row[1];
        t->displaced.row[2] = t->root.row[2];
        t->displaced.row[3] = t->root.row[3];
    }

    Ch_GetRootGlobalMatrix(D_01D01C08, D_01D01DD0);
    *(u_long128 *)D_01D01DC0 = *(u_long128 *)D_01D01DD0[3];
    *(u_long128 *)D_01D01DD0[3] = 0;
    D_01D01DC0[3] = 1.0f;
    D_01D01DD0[3][3] = 1.0f;
    sceVu0ScaleVector(D_01D01DD0[0], D_01D01DD0[0], 100.0f);
    sceVu0ScaleVector(D_01D01DD0[1], D_01D01DD0[1], 100.0f);
    sceVu0ScaleVector(D_01D01DD0[2], D_01D01DD0[2], 100.0f);

    pppGetRotMatrixY(m00, 0);
    sceVu0MulMatrix(D_01D01E10, D_01D01DD0, m00);
    *(u_long128 *)D_01D01E10[3] = *(u_long128 *)D_01D01DC0;
    D_01D01E10[3][1] -= 25.0f;

    pppGetRotMatrixY(m00, 0);
    sceVu0MulMatrix(D_01D01E50, D_01D01DD0, m00);
    v40[0] = 50.0f;
    v40[1] = 0.0f;
    v40[2] = -50.0f;
    v40[3] = 1.0f;
    sceVu0ApplyMatrix(v50, D_01D01DD0, v40);
    sceVu0AddVector(D_01D01E50[3], D_01D01DC0, v50);
    D_01D01E50[3][3] = 1.0f;

    pppGetRotMatrixY(m00, 0);
    sceVu0MulMatrix(D_01D01E90, D_01D01DD0, m00);
    v40[0] = -50.0f;
    v40[1] = 0.0f;
    v40[2] = -50.0f;
    v40[3] = 1.0f;
    sceVu0ApplyMatrix(v50, D_01D01DD0, v40);
    sceVu0AddVector(D_01D01E90[3], D_01D01DC0, v50);
    D_01D01E90[3][3] = 1.0f;

    D_01D01C00 = 0;
    opus_cue_oef2_tex_sound_shapes(D_01D0E790);
    _pppInitData(&D_01D02EF0, D_01B00040);
    pppInitEnv(&D_01B01BC0, &D_01D02EF0, D_01B01BF0, 0x100000);
    SelectParticleHeap(&D_01B01BC0);
    _pppStartPart(&D_01B01A40, 0x1000, PARTICLE_PART(D_01D02EF0.parts, 0), 1);
    SelectParticleHeap(&D_01B01BC0);
    _pppStartPart(&D_01B01AC0, 0x1000, PARTICLE_PART(D_01D02EF0.parts, 1), 1);
    SelectParticleHeap(&D_01B01BC0);
    _pppStartPart(&D_01B01B40, 0x1000, PARTICLE_PART(D_01D02EF0.parts, 2), 1);
    D_01B01B40.slotIndex = 1;
    D_01B01AC0.slotIndex = 1;
    D_01B01A40.slotIndex = 1;
    earthquake_debris_clear();
    return 0;
}
