#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern float D_01B00FA0[16];
extern float D_01B01010[4];
extern void *D_01B00788;
extern int D_01B01004;

extern void func_01B04890(void *, void *, int);
extern void func_01B05450(void *, float);
extern void effect_sys_motion_seq_update(void *);
extern void func_01B05458(void *, float);

int mega_death_chr_update(void)
{
    float mat0[4][4];
    float mat1[4][4];
    float f;

    func_01B04890(D_01B00F70, D_01B00F80, 0);
    func_01B04890(D_01B01010, 0, 0);
    f = D_01B00950;
    D_01B00F90[0] = f;
    D_01B00F90[1] = f;
    D_01B00F90[2] = f;
    D_01B00F90[3] = 1.0f;
    sceVu0UnitMatrix(D_01B00FA0);
    sceVu0UnitMatrix(mat1);
    sceVu0UnitMatrix(mat0);
    sceVu0RotMatrixY(mat1, mat1, D_01B00F80[1]);
    sceVu0MulMatrix(D_01B00FA0, mat1, D_01B00FA0);
    sceVu0TransMatrix(D_01B00FA0, D_01B00FA0, D_01B00F70);
    func_01B05450(D_01B00FA0, 15.0f);
    mat0[0][0] = D_01B00F90[0] * 0.0010000001f;
    mat0[1][1] = D_01B00F90[1] * 0.0010000001f;
    mat0[2][2] = D_01B00F90[2] * 0.0010000001f;
    sceVu0MulMatrix(D_01B00FA0, D_01B00FA0, mat0);
    Ch_SetOrgMatrix(D_01B00788, D_01B00FA0);
    effect_sys_motion_seq_update(D_01B01308);
    func_01B05458(D_01B01010, 5.0f);
    return D_01B01004 == 0;
}
