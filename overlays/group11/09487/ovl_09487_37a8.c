#include "common.h"
#include "ovl_resident.h"

extern int D_01B007C0;
extern int D_01B00A90;
extern int D_01B00AE0;
extern int D_01B032F0;
extern int D_01B032F4;


int death_fury_end_motion_init(void)
{
    D_01B00AE0 = 0;
}

int death_fury_end_motion_update(void)
{
    if (D_01B00AE0 == 0) {
        if ((D_01B032F0 == 1 && D_01B032F4 == 1) || (D_01B032F0 - 1 == D_01B032F4)) {
            MsEffectPlayEndMotion(D_01B007C0);
            D_01B00AE0++;
        }
    } else {
        if (MsEffectCheckMotion(D_01B00A90) == -1) {
            return 0;
        }
    }
    return 1;
}
