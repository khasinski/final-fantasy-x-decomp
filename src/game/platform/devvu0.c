/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
/* Control of VU0: reads the D bit and T bit settings, reports whether VU0 is idle, running or how it was stopped,
 * starts a microprogram and reads its program counter. devvu0_pause.c uses this to pause and continue VU0. Two
 * more functions, which give up while VU0 runs, copy the control and integer registers to a buffer and back; the
 * second one also stores the float registers in the buffer instead of loading them. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

enum {
    VU0_D_BIT = 2,
    VU0_T_BIT = 3,
    VU0_RUNNING = 1,
    VU0_D_STOP = 2,
    VU0_T_STOP = 4,
    VU0_FORCE_BREAK = 8,
    VU0_TPC_MASK = 0xFFFF
};

u32 sceDevVu0GetDBit(void)
{
    u32 v;

    VU0_GET_FBRST(v);
    return (v >> VU0_D_BIT) & 1;
}

u32 sceDevVu0GetTBit(void)
{
    u32 v;

    VU0_GET_FBRST(v);
    return (v >> VU0_T_BIT) & 1;
}

int sceDevVu0Sync(void)
{
    u32 v;

    VU0_GET_VPU_STAT(v);
    if (v & VU0_D_STOP) {
        return 1;
    }
    if (v & VU0_T_STOP) {
        return 2;
    }
    if (v & VU0_FORCE_BREAK) {
        return 3;
    }
    return (v & VU0_RUNNING) ? 4 : 0;
}

void sceDevVu0Exec(int addr)
{
    VU0_EXEC(addr & VU0_TPC_MASK);
}

int sceDevVu0GetTpc(void)
{
    int v;

    VU0_GET_TPC(v);
    return v & VU0_TPC_MASK;
}

/* Each control instruction encodes its register number as an immediate. */
int sceDevVu0GetCnd(Vu0RegisterState *state)
{
    int v;

    if (sceDevVu0CheckBusy(state) != 0) {
        return 0;
    }
    VU0_GET_CONTROL_NV(v, 16); state->status = v;
    VU0_GET_CONTROL_NV(v, 17); state->mac = v;
    VU0_GET_CONTROL_NV(v, 18); state->clip = v;
    VU0_GET_CONTROL_NV(v, 20); state->r = v;
    VU0_GET_CONTROL_NV(v, 21); state->i = v;
    VU0_GET_CONTROL_NV(v, 22); state->q = v;
    VU0_GET_CONTROL_NV(v, 0);  state->vi[0] = v;
    VU0_GET_CONTROL_NV(v, 1);  state->vi[1] = v;
    VU0_GET_CONTROL_NV(v, 2);  state->vi[2] = v;
    VU0_GET_CONTROL_NV(v, 3);  state->vi[3] = v;
    VU0_GET_CONTROL_NV(v, 4);  state->vi[4] = v;
    VU0_GET_CONTROL_NV(v, 5);  state->vi[5] = v;
    VU0_GET_CONTROL_NV(v, 6);  state->vi[6] = v;
    VU0_GET_CONTROL_NV(v, 7);  state->vi[7] = v;
    VU0_GET_CONTROL_NV(v, 8);  state->vi[8] = v;
    VU0_GET_CONTROL_NV(v, 9);  state->vi[9] = v;
    VU0_GET_CONTROL_NV(v, 10); state->vi[10] = v;
    VU0_GET_CONTROL_NV(v, 11); state->vi[11] = v;
    VU0_GET_CONTROL_NV(v, 12); state->vi[12] = v;
    VU0_GET_CONTROL_NV(v, 13); state->vi[13] = v;
    VU0_GET_CONTROL_NV(v, 14); state->vi[14] = v;
    VU0_GET_CONTROL_NV(v, 15); state->vi[15] = v;
    return 1;
}

int sceDevVu0PutCnd(Vu0RegisterState *state)
{
    u_long128 *p = state->vf;
    int v;

    /* The EE call omits the unused argument. Passing it swaps the $s0 save
     * with the move to $s1. A single transfer variable keeps loads in $v0. */
    if (EE_PROTO(int (*)(void), sceDevVu0CheckBusy)(HOST_ONLY(state)) != 0) {
        return 0;
    }
    VU0_STORE_UNIT_W(p);
    VU0_SQC2(1, 0x10, p);
    VU0_SQC2(2, 0x20, p);
    VU0_SQC2(3, 0x30, p);
    VU0_SQC2(4, 0x40, p);
    VU0_SQC2(5, 0x50, p);
    VU0_SQC2(6, 0x60, p);
    VU0_SQC2(7, 0x70, p);
    VU0_SQC2(8, 0x80, p);
    VU0_SQC2(9, 0x90, p);
    VU0_SQC2(10, 0xA0, p);
    VU0_SQC2(11, 0xB0, p);
    VU0_SQC2(12, 0xC0, p);
    VU0_SQC2(13, 0xD0, p);
    VU0_SQC2(14, 0xE0, p);
    VU0_SQC2(15, 0xF0, p);
    VU0_SQC2(16, 0x100, p);
    VU0_SQC2(17, 0x110, p);
    VU0_SQC2(18, 0x120, p);
    VU0_SQC2(19, 0x130, p);
    VU0_SQC2(20, 0x140, p);
    VU0_SQC2(21, 0x150, p);
    VU0_SQC2(22, 0x160, p);
    VU0_SQC2(23, 0x170, p);
    VU0_SQC2(24, 0x180, p);
    VU0_SQC2(25, 0x190, p);
    VU0_SQC2(26, 0x1A0, p);
    VU0_SQC2(27, 0x1B0, p);
    VU0_SQC2(28, 0x1C0, p);
    VU0_SQC2(29, 0x1D0, p);
    VU0_SQC2(30, 0x1E0, p);
    VU0_SQC2(31, 0x1F0, p);
    v = state->status; VU0_SET_CONTROL(16, v);
    v = state->mac;    VU0_SET_CONTROL(17, v);
    v = state->clip;   VU0_SET_CONTROL(18, v);
    v = state->r;      VU0_SET_CONTROL(20, v);
    v = state->i;      VU0_SET_CONTROL(21, v);
    v = state->q;      VU0_SET_CONTROL(22, v);
    v = state->vi[0];  VU0_SET_CONTROL(0, v);
    v = state->vi[1];  VU0_SET_CONTROL(1, v);
    v = state->vi[2];  VU0_SET_CONTROL(2, v);
    v = state->vi[3];  VU0_SET_CONTROL(3, v);
    v = state->vi[4];  VU0_SET_CONTROL(4, v);
    v = state->vi[5];  VU0_SET_CONTROL(5, v);
    v = state->vi[6];  VU0_SET_CONTROL(6, v);
    v = state->vi[7];  VU0_SET_CONTROL(7, v);
    v = state->vi[8];  VU0_SET_CONTROL(8, v);
    v = state->vi[9];  VU0_SET_CONTROL(9, v);
    v = state->vi[10]; VU0_SET_CONTROL(10, v);
    v = state->vi[11]; VU0_SET_CONTROL(11, v);
    v = state->vi[12]; VU0_SET_CONTROL(12, v);
    v = state->vi[13]; VU0_SET_CONTROL(13, v);
    v = state->vi[14]; VU0_SET_CONTROL(14, v);
    v = state->vi[15]; VU0_SET_CONTROL(15, v);
    return 1;
}
