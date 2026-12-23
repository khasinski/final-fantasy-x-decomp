#include "common.h"
#include "ovl_resident.h"

extern int MsEffectChrGetLoveLoveMax(void);

void blitz_ace_set_partner_cam_buf(void)
{
    int v = MsEffectChrGetLoveLoveMax();
    int m = -1;
    if (v > m) {
        m = v;
    }
    MsEffectSetCameraBuf(0, m);
}
