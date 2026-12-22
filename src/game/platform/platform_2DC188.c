/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

void sceDevVu0Reset(void) { int status; VU0_CFC2_NI(status, 28); status |= 2; VU0_CTC2_NI(28, status); }
