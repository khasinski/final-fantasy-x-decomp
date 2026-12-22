/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

void sceDevVu0PutDBit(int enabled) {
    u32 status;
    VU0_CFC2_NI(status, 28);
    if (enabled == 1) status |= 0x4;
    else status &= 0xFFFFFFFB;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(status));
}

void sceDevVu0PutTBit(int enabled) {
    u32 status;
    VU0_CFC2_NI(status, 28);
    if (enabled == 1) status |= 0x8;
    else status &= 0xFFFFFFF7;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(status));
}
