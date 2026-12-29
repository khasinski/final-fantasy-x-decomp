/* One function shared by containers 09044, 09335; the includer declares the types and externs. */
#include "ffx/oef2.h"
void opus_ovl_boot_debug_direct(int a)
{
    OpDebugControls *hw = &g_OpDebugControls;
    void *end = g_work_mem;
    Oef2Hdr *h;

    if (g_OpDebugMode != 0) {
        (&g_OpusHandlePool)->ovl = hw->extra.header;
    } else {
        (&g_OpusHandlePool)->ovl = &g_effect_oef2;
    }
    h = (&g_OpusHandlePool)->ovl;
    op_oef2_set2(h);
    opus_ovl_init_debug_direct(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, end, 0x200, 0, a));
}
