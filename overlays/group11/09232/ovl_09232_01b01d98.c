#include "common.h"
#include "externs.h"

extern void *D_01B006A8;
extern u8 D_01B00A50[];
extern u8 D_01B00A80[];
extern int D_01B00AB4;

extern void doom_build_reaper_mtx(void *);
struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void effect_sys_motion_seq_update(void *);
extern void func_01B03780(void *, float);

int doom_chr_update(void)
{
    u8 unused[0xA0];
    float f = D_01B00798;

    (void)unused;
    D_01B009F0[0] = f;
    D_01B009F0[1] = f;
    D_01B009F0[2] = f;
    D_01B009F0[3] = 1.0f;
    doom_build_reaper_mtx(D_01B00A00);
    Ch_SetOrgMatrix(D_01B006A8, D_01B00A00);
    effect_sys_motion_seq_update(D_01B00BC8);
    func_01B03780(D_01B00A50, 5.0f);
    func_01B03780(D_01B00A80, 5.0f);
    return D_01B00AB4 == 0;
}
