#include "common.h"

#include "ovl_resident.h"
extern u8 D_01B00AC0[];
extern u8 D_01B00B70[];

extern void func_01B03018(void *, void *, void *);

void func_01B015A0(float *a0, float *a1) {
    float scale[4][4];
    float rot[4][4];

    sceVu0UnitMatrix(a0);
    sceVu0UnitMatrix(rot);
    sceVu0UnitMatrix(scale);
    func_01B03018(rot, D_01B00B70, D_01B00AC0);
    sceVu0MulMatrix(a0, rot, a0);
    sceVu0TransMatrix(a0, a0, D_01B00AC0);
    scale[0][0] = a1[0];
    scale[1][1] = a1[1];
    scale[2][2] = a1[2];
    sceVu0MulMatrix(a0, a0, scale);
}
