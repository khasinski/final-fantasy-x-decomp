#include "ovl_resident.h"
extern int D_01B00688;
extern int D_01B0068C;
extern int D_01B00690;
extern int D_01B0069C;
int effect_wait_ready_gated(void) {
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B00688 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        D_01B00688++;
    }
    if (D_01B0068C == 0) {
        D_01B0068C = 1;
        MsEffectReady(D_01B0069C, 0);
    }
    if (D_01B00690 == 0) {
        if (MsEffectMotionLevel(D_01B0069C) > 0) {
            D_01B00690++;
        } else {
            return 1;
        }
    }
}
