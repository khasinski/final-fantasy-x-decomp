#include "common.h"

#include "ovl_resident.h"
extern int D_01B006A0;
extern int D_01B006A4;
extern int D_01B006A8;
extern int D_01B006C0;

int timed_effect_ready_poll_ungated(void)
{
    if (D_01B006A0 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        D_01B006A0 = D_01B006A0 + 1;
    }
    if (D_01B006A4 == 0) {
        D_01B006A4 = 1;
        MsEffectReady(D_01B006C0, 0);
    }
    if (D_01B006A8 == 0) {
        if (MsEffectMotionLevel(D_01B006C0) > 0) {
            D_01B006A8 = D_01B006A8 + 1;
            return D_01B006A8;
        }
        return 1;
    }
    return D_01B006A8;
}
