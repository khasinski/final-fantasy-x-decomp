/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
/* Control of VU1 through VU0 control registers: turns the D bit and T bit stops on and off, reads them back, reports
 * whether VU1 is idle, running or how it was stopped, and starts a microprogram at an address. devvu1_pause.c uses the
 * state and the start function to pause and continue VU1. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

void sceDevVu1PutDBit(int enabled) {
    u32 status;
    VU0_GET_FBRST(status);
    if (enabled == 1) status |= 0x400;
    else status &= 0xFFFFFBFF;
    VU0_SET_FBRST(status);
}

void sceDevVu1PutTBit(int enabled) {
    u32 status;
    VU0_GET_FBRST(status);
    if (enabled == 1) status |= 0x800;
    else status &= 0xFFFFF7FF;
    VU0_SET_FBRST(status);
}

u32 sceDevVu1GetDBit(void)
{
    u32 v;

    VU0_GET_FBRST(v);
    return (v >> 10) & 1;
}

u32 sceDevVu1GetTBit(void)
{
    u32 v;

    VU0_GET_FBRST(v);
    return (v >> 11) & 1;
}

int sceDevVu1Sync(void) {
    u32 status;
    VU0_GET_VPU_STAT(status);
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
    VU1_EXEC(value);
}
