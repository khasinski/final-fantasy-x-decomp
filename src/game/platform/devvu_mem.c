/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
/* Device library of the vector units: a test whether VU0 or VU1 is running, and the read and write of one quadword of
 * VU0 data memory. Both transfers save and restore the two VU0 registers they use. devvu1_state.c reads and writes the
 * VU1 registers through them. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

/* VPU-STAT (vi29): 1 when VU0 is busy or VU1 reports state 1 in bits 8..11 */
int sceVuCheckBusy(void)
{
    u32 st;

    VU0_GET_VPU_STAT(st);
    if ((st & 0xF) == 1) {
        return 1;
    }
    if ((st & 0xF00) == 0x100) {
        return 1;
    }
    return 0;
}

void sceVu0MemWriteQ(u16 addr, V7VuQword *p)
{
    V7VuQword val;
    int vi1;
    u_long128 vf1;
    u64 hi = p->d[1];
    u64 lo = p->d[0];
    val.d[1] = hi;
    VU0_GET_CONTROL(vi1, 1);
    val.d[0] = lo;
    VU0_GET_VF1(vf1);
    VU0_SET_VF1(*(u_long128 *)&val);
    VU0_SET_CONTROL(1, addr);
    VU0_MEM_STORE_VF1();
    VU0_SET_CONTROL(1, vi1);
    VU0_SET_VF1(vf1);
}

V7VuQword sceVu0MemReadQ(u16 addr)
{
    V7VuQword val;
    int vi1;
    u_long128 vf1;
    u_long128 res;

    VU0_GET_CONTROL_NV(vi1, 1);
    VU0_GET_VF1_NV(vf1);
    VU0_SET_CONTROL(1, addr);
    VU0_MEM_LOAD_VF1();
    VU0_GET_VF1(res);
    VU0_SET_CONTROL(1, vi1);
    VU0_SET_VF1(vf1);
    *(u_long128 *)&val = res;
    return val;
}
