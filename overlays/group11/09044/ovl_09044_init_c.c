#include "v6_runtime.h"

extern HeapCfg *D_01B09BB0[64];
extern HeapCfg *D_01B09CB8[64];
void opus_ovl_part_reset_all(int a0);

/* 0x01B009F8: save the id table to the backup copy, then free all */
void opus_ovl_part_push_cfgs(void)
{
    HeapCfg **dst = &D_01B09CB8[0];
    HeapCfg **src = &D_01B09BB0[0];
    int i;

    for (i = 0x3F; i >= 0; i--) {
        *dst = *src;
        dst += 1;
        src += 1;
    }
    opus_ovl_part_reset_all(0);
}

/* 0x01B00A38: restore the id table from the backup copy */
void opus_ovl_part_pop_cfgs(void)
{
    HeapCfg **dst = &D_01B09BB0[0];
    HeapCfg **src = &D_01B09CB8[0];
    int i;

    for (i = 0x3F; i >= 0; i--) {
        *dst = *src;
        dst += 1;
        src += 1;
    }
}
