#include "common.h"

#include "ovl_resident.h"
extern void _pppAllFreePObject(void *);
extern struct Chr *D_01B00658;
extern u8 D_01B00708;
extern float D_01B00748;
extern u8 D_01B007B8;
extern float D_01B00A10[4];
extern float D_01B00A20[4];
extern u8 D_01B00A30;
extern int D_01B00AA8;
extern u8 D_01B033D8;
extern u8 D_01B05B80;

extern void *g_PppCurrentHeapMgr;

extern void mtx_make_scale_uniform(void *, float);
extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);
extern void effect_sys_motion_seq_update(void *);
struct Chr;

int particle_free_pobject_done(void *a0)
{
    g_PppCurrentHeapMgr = &D_01B007B8;
    _pppAllFreePObject(a0);
    return 1;
}

#define SHARED_FN reaper_chr_init
#define SHARED_S1 D_01B00AA8
#define SHARED_S2 D_01B00A20
#define SHARED_S3 D_01B00748
#define SHARED_S4 D_01B00A10
#define SHARED_S5 effect_sys_motion_seq_init
#define SHARED_S6 D_01B033D8
#define SHARED_S7 D_01B00708
#include "shared/func_01B04540_09487.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7

int farplane_wind_chr_update(void)
{
    float mat[4][4];

    mtx_make_scale_uniform(mat, D_01B00748 * 0.00100000005f);
    sceVu0MulMatrix(&D_01B05B80, &D_01B00A30, mat);
    Ch_SetOrgMatrix(D_01B00658, &D_01B05B80);
    effect_sys_motion_seq_update(&D_01B033D8);
    return D_01B00AA8 == 0;
}
