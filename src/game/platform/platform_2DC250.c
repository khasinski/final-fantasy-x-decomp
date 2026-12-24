/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
/* Turns the D bit and T bit stops of VU0 on and off in its control register FBRST. platform_2DC2B0.c reads the two
 * settings back. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

void sceDevVu0PutDBit(int enabled) {
    u32 status;
    VU0_GET_FBRST(status);
    if (enabled == 1) status |= 0x4;
    else status &= 0xFFFFFFFB;
    VU0_SET_FBRST(status);
}

void sceDevVu0PutTBit(int enabled) {
    u32 status;
    VU0_GET_FBRST(status);
    if (enabled == 1) status |= 0x8;
    else status &= 0xFFFFFFF7;
    VU0_SET_FBRST(status);
}
