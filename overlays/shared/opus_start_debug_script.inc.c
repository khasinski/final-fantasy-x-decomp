/* One function shared by containers 09044, 09335: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
#include "ffx/oef2.h"
void SHARED_FN(int a)
{
    V6DebugState *hw = &g_OpDebugControls;
    void *end = SHARED_S1;
    Oef2Hdr *h;

    if (g_OpDebugMode != 0) {
        (&g_OpusHandlePool)->ovl = hw->wA8;
    } else {
        (&g_OpusHandlePool)->ovl = &SHARED_S2;
    }
    h = (&g_OpusHandlePool)->ovl;
    op_oef2_set2(h);
    SHARED_S3(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, end, 0x200, 0, a));
}
