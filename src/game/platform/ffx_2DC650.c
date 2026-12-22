/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

int sceDevVu1Pause(void)
{
    int r = 0;

    switch (sceDevVu1Sync()) {
    case 4: {
        u32 v;

        VU0_CFC2_NI(v, 28);
        __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(v | 0x100));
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
