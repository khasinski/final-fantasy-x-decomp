#include "ffx/model_work.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern void *D_01B006A8;
extern void *D_01B007EC;
extern void *g_SgPacketPtr;

struct Chr;

void doom_mdc_delhide_init(void) {
    op_mdc_size_get(D_01B006A8, 2, 1);
    if (D_01B007B8 == 0) {
        D_01B007B8 = D_01B007EC;
        op_mdc_all_make_delhide(D_01B007EC, D_01B006A8, 2, g_SgPacketPtr);
    }
    {
        s32 v0 = 0x1CCC8;
        D_01B00BCC = D_01B00BC8 = 0;
        D_01B00BD4 = D_01B00BD0 = v0;
    }
}
