/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

/* VPU-STAT (vi29): 1 when VU0 is busy or VU1 reports state 1 in bits 8..11 */
int sceVuCheckBusy(void)
{
    u32 st;

    VU0_CFC2_NI(st, 29);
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
    VU0_CFC2_NI(vi1, 1);
    val.d[0] = lo;
    __asm__ volatile("qmfc2.ni %0, $vf1" : "=r"(vf1));
    __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(*(u_long128 *)&val));
    __asm__ volatile("ctc2.ni %0, $vi1" : : "r"(addr));
    __asm__ volatile("vsqi.xyzw $vf1, ($vi1++)");
    __asm__ volatile("ctc2.ni %0, $vi1" : : "r"(vi1));
    __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(vf1));
}

#define VU0_CFC2_NI_NV(v, vi) __asm__("cfc2.ni %0, $vi" #vi : "=r"(v))
#define VU0_QMFC2_NI_NV(v, vf) __asm__("qmfc2.ni %0, $vf" #vf : "=r"(v))

V7VuQword sceVu0MemReadQ(u16 addr)
{
    V7VuQword val;
    int vi1;
    u_long128 vf1;
    u_long128 res;

    VU0_CFC2_NI_NV(vi1, 1);
    VU0_QMFC2_NI_NV(vf1, 1);
    __asm__ volatile("ctc2.ni %0, $vi1" : : "r"(addr));
    __asm__ volatile("vlqi.xyzw $vf1, ($vi1++)");
    __asm__ volatile("qmfc2.ni %0, $vf1" : "=r"(res));
    __asm__ volatile("ctc2.ni %0, $vi1" : : "r"(vi1));
    __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(vf1));
    *(u_long128 *)&val = res;
    return val;
}
