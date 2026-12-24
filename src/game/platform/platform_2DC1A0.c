/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
/* Pauses and continues a VU0 microprogram, by the state that sceDevVu0Sync in platform_2DC2B0.c reports. Pause sends
 * a force break to a running program; continue restarts a stopped program at its saved program counter. The twin for
 * VU1 is ffx_2DC650.c. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

int sceDevVu0Pause(void)
{
    int r = 0;

    switch (sceDevVu0Sync()) {
    case 4: {
        u32 v;

        VU0_GET_FBRST(v);
        VU0_SET_FBRST(v | 1);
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

int sceDevVu0Continue(void)
{
    int r = 0;
    int n = sceDevVu0Sync();

    if (n < 4) {
        if (n > 0) {
            r = 1;
            sceDevVu0Exec(sceDevVu0GetTpc());
        }
    }
    return r;
}
