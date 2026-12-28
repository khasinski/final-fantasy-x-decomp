/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
/* Resets VU0 through its control register FBRST. Sg_MainInit calls it once at program start, between the resets of
 * VIF0 and VU1. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

void sceDevVu0Reset(void) { int status; VU0_GET_FBRST(status); status |= 2; VU0_SET_FBRST(status); }
