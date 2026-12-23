#include "common.h"
#include "externs.h"

extern void *D_01B00658;
extern int D_01B00AB4;
extern u8 D_01B00B40[];
extern u8 D_01B00B70[];
extern int D_01B00BA4;
struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void effect_sys_motion_seq_update(void *);

int death_chr_update(void)
{
    Ch_SetOrgMatrix(D_01B00658, D_01B00AF0);
    if (D_01B00AB4 != 0) {
        effect_sys_motion_seq_update(D_01B00E68);
    } else {
        effect_sys_motion_seq_update(D_01B00E78);
    }
    func_01B04150(D_01B00AC0, 5.0f);
    func_01B04148(D_01B00AF0, 20000.0f);
    func_01B04150(D_01B00B40, 5.0f);
    func_01B04150(D_01B00B70, 5.0f);
    return D_01B00BA4 == 0;
}
