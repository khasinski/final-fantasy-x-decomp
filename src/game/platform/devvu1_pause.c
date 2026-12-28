/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
/* Pauses and continues a VU1 microprogram, by the state that sceDevVu1Sync in ffx_2DC700.c reports. Pause sends a
 * force break to a running program; continue restarts a stopped program at its saved program counter. The twin for
 * VU0 is platform_2DC1A0.c. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

int sceDevVu1Pause(void)
{
    int r = 0;

    switch (sceDevVu1Sync()) {
    case 4: {
        u32 v;

        VU0_GET_FBRST(v);
        VU0_SET_FBRST(v | 0x100);
    }
    /* fallthrough */
    case 0:
    case 3:
        r = 1;
        break;
    case 1:
    case 2:
        break;
    }
    return r;
}

int sceDevVu1Continue(void)
{
    int r = 0;
    int n = sceDevVu1Sync();

    if (n < 4) {
        if (n > 0) {
            r = 1;
            sceDevVu1Exec(sceDevVu1GetTpc());
        }
    }
    return r;
}
