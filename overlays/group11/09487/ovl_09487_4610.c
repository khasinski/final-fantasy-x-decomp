#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 D_01B00A50;
extern int D_01B00A94;
extern u8 D_01B05C90;

extern void func_01B03700(void *, int);
extern void effect_sys_motion_seq_update(void *);

int func_01B04610(void)
{
    float mat[4][4];

    func_01B03700(&D_01B00A50, D_01B00A94);
    mtx_make_scale_uniform(mat, D_01B00760 * 0.00100000005f);
    sceVu0MulMatrix(&D_01B05C90, &D_01B00A50, mat);
    Ch_SetOrgMatrix(D_01B00658, &D_01B05C90);
    effect_sys_motion_seq_update(&D_01B03408);
    return D_01B00AC8 == 0;
}
