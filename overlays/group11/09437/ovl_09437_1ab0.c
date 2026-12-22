#include "common.h"
#include "ovl_resident.h"

extern int MsEffectChrGetLoveLoveMax(void);

void func_01B01AB0(void)
{
    int v = MsEffectChrGetLoveLoveMax();
    int m = -1;
    if (v > m) {
        m = v;
    }
    MsEffectSetCameraBuf(0, m);
}
