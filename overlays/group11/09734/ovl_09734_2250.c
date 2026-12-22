#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
int func_001CDAF8(int);

extern int D_01B007D4;
extern int D_01B007D8;

int func_01B02250(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B007D4 == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        D_01B007D4 = D_01B007D4 + 1;
    }
    if (D_01B007D8 == 0) {
        D_01B007D8 = 1;
        MsEffectReady(D_01B007F0, 1);
    }
    if (D_01B007DC == 0) {
        if (func_001CDAF8(D_01B007F0) > 0) {
            D_01B007DC = D_01B007DC + 1;
            return D_01B007DC;
        }
        return 1;
    }
    return D_01B007DC;
}
