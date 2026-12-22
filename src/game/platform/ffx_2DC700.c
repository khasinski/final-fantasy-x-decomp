/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

void sceDevVu1PutDBit(int enabled) {
    u32 status;
    VU0_CFC2_NI(status, 28);
    if (enabled == 1) status |= 0x400;
    else status &= 0xFFFFFBFF;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(status));
}

void sceDevVu1PutTBit(int enabled) {
    u32 status;
    VU0_CFC2_NI(status, 28);
    if (enabled == 1) status |= 0x800;
    else status &= 0xFFFFF7FF;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(status));
}

u32 sceDevVu1GetDBit(void)
{
    u32 v;

    VU0_CFC2_NI(v, 28);
    return (v >> 10) & 1;
}

u32 sceDevVu1GetTBit(void)
{
    u32 v;

    VU0_CFC2_NI(v, 28);
    return (v >> 11) & 1;
}

int sceDevVu1Sync(void) {
    u32 status;
    VU0_CFC2_NI(status, 29);
    if (status & 0x200) status = 1;
    else if (status & 0x400) status = 2;
    else if (status & 0x800) status = 3;
    else if (status & 0x100) status = 4;
    else status = 0;
    return status;
}

void sceDevVu1Exec(int value)
{
    value &= 0xFFFF;
    __asm__ volatile("ctc2.ni %0, $vi31" : : "r"(value));
}
