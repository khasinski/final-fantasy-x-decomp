#include "shared/script/opus/runtime.h"

extern HeapCfg *g_particle_cfgs[64];
extern HeapCfg *g_saved_particle_cfgs[64];
void opus_ovl_part_reset_all(int unused);

/* 0x01B009F8: save the id table to the backup copy, then free all */
void opus_ovl_part_push_cfgs(void)
{
    HeapCfg **dst = &g_saved_particle_cfgs[0];
    HeapCfg **src = &g_particle_cfgs[0];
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
    HeapCfg **dst = &g_particle_cfgs[0];
    HeapCfg **src = &g_saved_particle_cfgs[0];
    int i;

    for (i = 0x3F; i >= 0; i--) {
        *dst = *src;
        dst += 1;
        src += 1;
    }
}
