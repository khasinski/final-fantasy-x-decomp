#include "ovl_resident.h"
/* Twin functions 0x01B00C00..0x01B00CC4 in 09575 (0x01B00C60..0x01B00D24 in 09574). */
extern int D_01B008A4;
extern int MsGetMotionNum(int);

int blaster_caster_motion_start(void)
{
    int r = MsGetMotionNum(D_01B008A4);
    if ((unsigned int)(r - 177) < 2) {
        MsEffectSetMotion(D_01B008A4, 178);
    } else if ((unsigned int)(r - 185) < 2) {
        MsEffectSetMotion(D_01B008A4, 186);
    }
    return 1;
}

int blaster_caster_motion_wait(void)
{
    if (MsEffectCheckMotion(D_01B008A4) == -1) {
        MsEffectEndMotion(D_01B008A4, 0);
        return 0;
    }
    return 1;
}
