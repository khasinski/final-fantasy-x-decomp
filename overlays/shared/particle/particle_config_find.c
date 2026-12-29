#include "shared/script/opus/runtime.h"

extern Oef2Hdr *g_OpusOverlayOef2Hdr;

/* 0x01B00DD8 */
void opus_ovl_optional_callbacks_stub(void)
{
}

/* 0x01B00DE0: find the ppp env for sub a0 (-1 = none) */
int opus_ovl_part_find_cfg(void *sub)
{
    Oef2Hdr *env = g_OpusOverlayOef2Hdr;
    int i;

    if (env != 0) {
        for (i = 0; i < env->cnt[8]; i++) {
            if (op_oef2_a_get(env, OEF2_TABLE_PARTICLES, i) == sub) {
                return i;
            }
        }
    }
    return -1;
}
