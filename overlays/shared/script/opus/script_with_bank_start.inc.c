/* One function shared by containers 09198, 09214, 09327, 09466, 09651, 09750: the includer defines SHARED_BANK_OEF2, SHARED_EFFECT_OEF2 and SHARED_WORK_MEMORY and declares the types and externs. */
#include "ffx/oef2.h"
void opus_ovl_boot_with_bank(int a)
{
    OpDebugControls *hw = &g_OpDebugControls;
    void *end = SHARED_WORK_MEMORY;
    Oef2Hdr *h;

    if (g_OpDebugMode == 0) {
        (&g_OpusHandlePool)->ovl = &SHARED_EFFECT_OEF2;
    } else if (hw->resourceMask & OP_TEST_EXTRA) {
        (&g_OpusHandlePool)->ovl = hw->extra.header;
    } else {
        (&g_OpusHandlePool)->ovl = &SHARED_EFFECT_OEF2;
    }
    h = (&g_OpusHandlePool)->ovl;
    op_oef2_set2(h);
    op_oef2_set(h, SHARED_BANK_OEF2);
    opus_ovl_init(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, end, 0x200, 0, a));
}
