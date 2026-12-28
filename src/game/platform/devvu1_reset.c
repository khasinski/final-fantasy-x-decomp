/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
/* Resets VU1 through the VU0 control register FBRST. Sg_MainInit calls it once at program start, after the resets of
 * VIF0 and VU0. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

void sceDevVu1Reset(void)
{
    int status;

    VU0_GET_FBRST(status);
    status |= 0x200;
    VU0_SET_FBRST(status);
}
