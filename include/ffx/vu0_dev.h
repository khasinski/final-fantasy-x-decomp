#ifndef FFX_VU0_DEV_H
#define FFX_VU0_DEV_H

/* Control registers and data memory of the vector units, for the device library (sceDevVu0*, sceDevVu1*, sceVu0Mem*).
 * A port has no vector unit that could run a microprogram: in C the status registers read 0 (idle), starting a program does
 * nothing, and the other registers and the data memory are plain variables (vu0_regs, VU0_DATA_MEM). */

#include "vu0.h"

/* The condition buffer starts with the 32 quadword vector registers.
 * The control words omit VI19 and the integer registers use halfwords. */
typedef struct Vu0RegisterState {
    u_long128 vf[32];
    u32 status;
    u32 mac;
    u32 clip;
    u32 r;
    u32 i;
    u32 q;
    u16 vi[16];
} Vu0RegisterState;

int sceDevVu0GetCnd(Vu0RegisterState *state);
int sceDevVu0PutCnd(Vu0RegisterState *state);

/* VU0_GET_CONTROL(v, n), VU0_SET_CONTROL(n, v): control register n: 0-15 = integer registers, 16 = status flags, 17 = MAC flags,
 * 18 = clip flags, 20 = R, 21 = I, 22 = Q. The _NV form is not volatile, so the compiler may move it. n is a literal. */
#if VU0_ASM
#define VU0_GET_CONTROL(v, n) VU0_CFC2_NI(v, n)
#define VU0_GET_CONTROL_NV(v, n) __asm__("cfc2.ni %0, $vi" #n : "=r"(v))
#define VU0_SET_CONTROL(n, v) VU0_CTC2_NI(n, v)
#else
static inline u32 vu0m_get_control(int n)
{
    switch (n) {
    case 16: return vu0_regs.status;
    case 17: return (u32)vu0_regs.mac;
    case 18: return vu0_regs.clip;
    case 20: return vu0_regs.r;
    case 21: return (u32)vu0m_bits(vu0_regs.i);
    case 22: return (u32)vu0m_bits(vu0_regs.q);
    }
    return n < 16 ? vu0_regs.vi[n] : 0;
}
static inline void vu0m_set_control(int n, u32 v)
{
    switch (n) {
    case 16: vu0_regs.status = v; break;
    case 17: vu0_regs.mac = (s32)v; break;
    case 18: vu0_regs.clip = v; break;
    case 20: vu0_regs.r = v & 0x7FFFFF; break;
    case 21: vu0_regs.i = vu0m_float((s32)v); break;
    case 22: vu0_regs.q = vu0m_float((s32)v); break;
    default:
        if (n > 0 && n < 16) {
            vu0_regs.vi[n] = (u16)v; /* vi0 is always 0 */
        }
    }
}
#define VU0_GET_CONTROL(v, n) ((v) = vu0m_get_control(n))
#define VU0_GET_CONTROL_NV(v, n) ((v) = vu0m_get_control(n))
#define VU0_SET_CONTROL(n, v) vu0m_set_control(n, v)
#endif

/* FBRST: reset, force-break and D/T-bit enables, bits 0-3 for VU0 and 8-11 for VU1. VPU-STAT: run state, bits 0-3 for VU0 and
 * 8-11 for VU1. TPC: address of the VU0 microprogram. VU0_EXEC and VU1_EXEC start the microprogram at an address. */
#if VU0_ASM
#define VU0_GET_FBRST(v) VU0_CFC2_NI(v, 28)
#define VU0_SET_FBRST(v) VU0_CTC2_NI(28, v)
#define VU0_GET_VPU_STAT(v) VU0_CFC2_NI(v, 29)
#define VU0_GET_TPC(v) VU0_CFC2_NI(v, 26)
#define VU0_EXEC(addr) __asm__ volatile("ctc2.ni %0, $vi27\n\tvcallmsr $vi27" : : "r"(addr))
#define VU1_EXEC(addr) VU0_CTC2_NI(31, addr)
#else
#define VU0_GET_FBRST(v) ((v) = 0)
#define VU0_SET_FBRST(v) ((void)(v))
#define VU0_GET_VPU_STAT(v) ((v) = 0)
#define VU0_GET_TPC(v) ((v) = 0)
#define VU0_EXEC(addr) ((void)(addr))
#define VU1_EXEC(addr) ((void)(addr))
#endif

/* Resets VU0 (FBRST bit 1) and waits for the pipeline, as one block through $t0 */
#if VU0_ASM
#define VU0_RESET_SYNC() __asm__ volatile("cfc2.ni $8, $vi28\n\tori $8, $8, 2\n\tctc2.ni $8, $vi28\n\tsync.p" : : : "$8")
#else
#define VU0_RESET_SYNC() ((void)0)
#endif

/* Quadword access to VU0 data memory through $vf1 at the quadword address in $vi1, which goes up by one:
 *   VU0_GET_VF1(q), VU0_GET_VF1_NV(q), VU0_SET_VF1(q)   $vf1 to and from a 128-bit variable
 *   VU0_MEM_STORE_VF1(), VU0_MEM_LOAD_VF1()             memory[$vi1++] = $vf1, $vf1 = memory[$vi1++] */
#if VU0_ASM
#define VU0_GET_VF1(q) VU0_QMFC2_NI(q, 1)
#define VU0_GET_VF1_NV(q) __asm__("qmfc2.ni %0, $vf1" : "=r"(q))
#define VU0_SET_VF1(q) VU0_QMTC2_NI(1, q)
#define VU0_MEM_STORE_VF1() __asm__ volatile("vsqi.xyzw $vf1, ($vi1++)")
#define VU0_MEM_LOAD_VF1() __asm__ volatile("vlqi.xyzw $vf1, ($vi1++)")
#else
#define VU0_GET_VF1(q) ((void)__builtin_memcpy(&(q), &vu0_regs.vf[1], 16))
#define VU0_GET_VF1_NV(q) VU0_GET_VF1(q)
#define VU0_SET_VF1(q) ((void)({ __typeof__(q) _q = (q); __builtin_memcpy(&vu0_regs.vf[1], &_q, 16); }))
#define VU0_MEM_STORE_VF1() (VU0_DATA_MEM[vu0_regs.vi[1]++ & 0xFF] = vu0_regs.vf[1])
#define VU0_MEM_LOAD_VF1() (vu0_regs.vf[1] = VU0_DATA_MEM[vu0_regs.vi[1]++ & 0xFF])
#endif

#endif /* FFX_VU0_DEV_H */
