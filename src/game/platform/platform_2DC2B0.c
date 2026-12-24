/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
/* Control of VU0: reads the D bit and T bit settings, reports whether VU0 is idle, running or how it was stopped,
 * starts a microprogram and reads its program counter. platform_2DC1A0.c uses this to pause and continue VU0. Two
 * more functions, which give up while VU0 runs, copy the control and integer registers to a buffer and back; the
 * second one also stores the float registers in the buffer instead of loading them. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

u32 sceDevVu0GetDBit(void)
{
    u32 v;

    VU0_GET_FBRST(v);
    return (v >> 2) & 1;
}

u32 sceDevVu0GetTBit(void)
{
    u32 v;

    VU0_GET_FBRST(v);
    return (v >> 3) & 1;
}

int sceDevVu0Sync(void)
{
    u32 v;

    VU0_GET_VPU_STAT(v);
    if (v & 2) {
        return 1;
    }
    if (v & 4) {
        return 2;
    }
    if (v & 8) {
        return 3;
    }
    return (v & 1) ? 4 : 0;
}

void sceDevVu0Exec(int addr)
{
    VU0_EXEC(addr & 0xFFFF);
}

int sceDevVu0GetTpc(void)
{
    int v;

    VU0_GET_TPC(v);
    return v & 0xFFFF;
}

int sceDevVu0GetCnd(u8 *buf)
{
    int v;

    if (sceDevVu0CheckBusy(buf) != 0) {
        return 0;
    }
    VU0_GET_CONTROL_NV(v, 16); *(u32 *)(buf + 0x200) = v;
    VU0_GET_CONTROL_NV(v, 17); *(u32 *)(buf + 0x204) = v;
    VU0_GET_CONTROL_NV(v, 18); *(u32 *)(buf + 0x208) = v;
    VU0_GET_CONTROL_NV(v, 20); *(u32 *)(buf + 0x20C) = v;
    VU0_GET_CONTROL_NV(v, 21); *(u32 *)(buf + 0x210) = v;
    VU0_GET_CONTROL_NV(v, 22); *(u32 *)(buf + 0x214) = v;
    VU0_GET_CONTROL_NV(v, 0); *(u16 *)(buf + 0x218) = v;
    VU0_GET_CONTROL_NV(v, 1); *(u16 *)(buf + 0x21A) = v;
    VU0_GET_CONTROL_NV(v, 2); *(u16 *)(buf + 0x21C) = v;
    VU0_GET_CONTROL_NV(v, 3); *(u16 *)(buf + 0x21E) = v;
    VU0_GET_CONTROL_NV(v, 4); *(u16 *)(buf + 0x220) = v;
    VU0_GET_CONTROL_NV(v, 5); *(u16 *)(buf + 0x222) = v;
    VU0_GET_CONTROL_NV(v, 6); *(u16 *)(buf + 0x224) = v;
    VU0_GET_CONTROL_NV(v, 7); *(u16 *)(buf + 0x226) = v;
    VU0_GET_CONTROL_NV(v, 8); *(u16 *)(buf + 0x228) = v;
    VU0_GET_CONTROL_NV(v, 9); *(u16 *)(buf + 0x22A) = v;
    VU0_GET_CONTROL_NV(v, 10); *(u16 *)(buf + 0x22C) = v;
    VU0_GET_CONTROL_NV(v, 11); *(u16 *)(buf + 0x22E) = v;
    VU0_GET_CONTROL_NV(v, 12); *(u16 *)(buf + 0x230) = v;
    VU0_GET_CONTROL_NV(v, 13); *(u16 *)(buf + 0x232) = v;
    VU0_GET_CONTROL_NV(v, 14); *(u16 *)(buf + 0x234) = v;
    VU0_GET_CONTROL_NV(v, 15); *(u16 *)(buf + 0x236) = v;
    return 1;
}

int sceDevVu0PutCnd(u8 *buf)
{
    u8 *p = buf;
    int v;

    if (EE_PROTO(int (*)(void), sceDevVu0CheckBusy)(HOST_ONLY(buf)) != 0) {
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
    v = *(u32 *)(buf + 0x200); VU0_SET_CONTROL(16, v);
    v = *(u32 *)(buf + 0x204); VU0_SET_CONTROL(17, v);
    v = *(u32 *)(buf + 0x208); VU0_SET_CONTROL(18, v);
    v = *(u32 *)(buf + 0x20C); VU0_SET_CONTROL(20, v);
    v = *(u32 *)(buf + 0x210); VU0_SET_CONTROL(21, v);
    v = *(u32 *)(buf + 0x214); VU0_SET_CONTROL(22, v);
    v = *(u16 *)(buf + 0x218); VU0_SET_CONTROL(0, v);
    v = *(u16 *)(buf + 0x21A); VU0_SET_CONTROL(1, v);
    v = *(u16 *)(buf + 0x21C); VU0_SET_CONTROL(2, v);
    v = *(u16 *)(buf + 0x21E); VU0_SET_CONTROL(3, v);
    v = *(u16 *)(buf + 0x220); VU0_SET_CONTROL(4, v);
    v = *(u16 *)(buf + 0x222); VU0_SET_CONTROL(5, v);
    v = *(u16 *)(buf + 0x224); VU0_SET_CONTROL(6, v);
    v = *(u16 *)(buf + 0x226); VU0_SET_CONTROL(7, v);
    v = *(u16 *)(buf + 0x228); VU0_SET_CONTROL(8, v);
    v = *(u16 *)(buf + 0x22A); VU0_SET_CONTROL(9, v);
    v = *(u16 *)(buf + 0x22C); VU0_SET_CONTROL(10, v);
    v = *(u16 *)(buf + 0x22E); VU0_SET_CONTROL(11, v);
    v = *(u16 *)(buf + 0x230); VU0_SET_CONTROL(12, v);
    v = *(u16 *)(buf + 0x232); VU0_SET_CONTROL(13, v);
    v = *(u16 *)(buf + 0x234); VU0_SET_CONTROL(14, v);
    v = *(u16 *)(buf + 0x236); VU0_SET_CONTROL(15, v);
    return 1;
}
