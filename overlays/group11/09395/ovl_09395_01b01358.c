#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
struct Chr;
extern struct Chr *D_01B00788;
extern void *D_01B00978;
extern void *D_01B009AC;

extern void *g_SgPacketPtr;
extern s32 Ch_SetCalcNorm(struct Chr *, s32);

void effect_chr_build_mdc_delhide(void)
{
    Ch_SetCalcNorm(D_01B00788, 1);
    op_mdc_size_get(D_01B00788, 2, 1);
    if (D_01B00978 == 0) {
        D_01B00978 = D_01B009AC;
    }
    func_002DA610(0, 0);
    op_mdc_all_make_delhide(D_01B00978, D_01B00788, 2, g_SgPacketPtr);
    D_01B0131C = D_01B01318 = 0;
    D_01B01324 = D_01B01320 = 0x1CCC8;
}
