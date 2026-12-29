#include "shared/script/opus/runtime.h"

extern HeapCfg *g_particle_cfgs[64];

/* 0x01B00BB0: free every ppp resource of sub a0 */
void opus_ovl_part_unload_oef2(Oef2Hdr *sub)
{
    int i = 0;

    if (sub->cnt[8] != 0) {
        do {
            void *o = op_oef2_a_get(sub, OEF2_TABLE_PARTICLES, i);

            if (o != 0) {
                HeapCfg **tbl = g_particle_cfgs;
                int k;

                for (k = 0x3F; k >= 0; k--) {
                    if (*tbl == o) {
                        *tbl = 0;
                    }
                    tbl += 1;
                }
            }
            i += 1;
        } while (i < sub->cnt[8]);
    }
}
