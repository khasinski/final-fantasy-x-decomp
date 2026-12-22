/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

u32 sceDevVu0GetDBit(void)
{
    u32 v;

    VU0_CFC2_NI(v, 28);
    return (v >> 2) & 1;
}

u32 sceDevVu0GetTBit(void)
{
    u32 v;

    VU0_CFC2_NI(v, 28);
    return (v >> 3) & 1;
}

int sceDevVu0Sync(void)
{
    u32 v;

    VU0_CFC2_NI(v, 29);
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
    __asm__ volatile("ctc2.ni  %0, $vi27\n"
                     "vcallmsr $vi27"
                     :
                     : "r"(addr & 0xFFFF));
}

int sceDevVu0GetTpc(void)
{
    int v;

    VU0_CFC2_NI(v, 26);
    return v & 0xFFFF;
}

#define VU0_CFC2_NI_NV(v, vi) __asm__("cfc2.ni %0, $vi" #vi : "=r"(v))

int sceDevVu0GetCnd(u8 *buf)
{
    int v;

    if (sceDevVu0CheckBusy(buf) != 0) {
        return 0;
    }
    VU0_CFC2_NI_NV(v, 16); *(u32 *)(buf + 0x200) = v;
    VU0_CFC2_NI_NV(v, 17); *(u32 *)(buf + 0x204) = v;
    VU0_CFC2_NI_NV(v, 18); *(u32 *)(buf + 0x208) = v;
    VU0_CFC2_NI_NV(v, 20); *(u32 *)(buf + 0x20C) = v;
    VU0_CFC2_NI_NV(v, 21); *(u32 *)(buf + 0x210) = v;
    VU0_CFC2_NI_NV(v, 22); *(u32 *)(buf + 0x214) = v;
    VU0_CFC2_NI_NV(v, 0); *(u16 *)(buf + 0x218) = v;
    VU0_CFC2_NI_NV(v, 1); *(u16 *)(buf + 0x21A) = v;
    VU0_CFC2_NI_NV(v, 2); *(u16 *)(buf + 0x21C) = v;
    VU0_CFC2_NI_NV(v, 3); *(u16 *)(buf + 0x21E) = v;
    VU0_CFC2_NI_NV(v, 4); *(u16 *)(buf + 0x220) = v;
    VU0_CFC2_NI_NV(v, 5); *(u16 *)(buf + 0x222) = v;
    VU0_CFC2_NI_NV(v, 6); *(u16 *)(buf + 0x224) = v;
    VU0_CFC2_NI_NV(v, 7); *(u16 *)(buf + 0x226) = v;
    VU0_CFC2_NI_NV(v, 8); *(u16 *)(buf + 0x228) = v;
    VU0_CFC2_NI_NV(v, 9); *(u16 *)(buf + 0x22A) = v;
    VU0_CFC2_NI_NV(v, 10); *(u16 *)(buf + 0x22C) = v;
    VU0_CFC2_NI_NV(v, 11); *(u16 *)(buf + 0x22E) = v;
    VU0_CFC2_NI_NV(v, 12); *(u16 *)(buf + 0x230) = v;
    VU0_CFC2_NI_NV(v, 13); *(u16 *)(buf + 0x232) = v;
    VU0_CFC2_NI_NV(v, 14); *(u16 *)(buf + 0x234) = v;
    VU0_CFC2_NI_NV(v, 15); *(u16 *)(buf + 0x236) = v;
    return 1;
}

int sceDevVu0PutCnd(u8 *buf)
{
    u8 *p = buf;
    int v;

    if (sceDevVu0CheckBusy() != 0) {
        return 0;
    }
    VU0_STORE_UNIT_W(p);
    __asm__ volatile("sqc2 $vf1, 0x10(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf2, 0x20(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf3, 0x30(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf4, 0x40(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf5, 0x50(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf6, 0x60(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf7, 0x70(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf8, 0x80(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf9, 0x90(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf10, 0xA0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf11, 0xB0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf12, 0xC0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf13, 0xD0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf14, 0xE0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf15, 0xF0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf16, 0x100(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf17, 0x110(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf18, 0x120(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf19, 0x130(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf20, 0x140(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf21, 0x150(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf22, 0x160(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf23, 0x170(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf24, 0x180(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf25, 0x190(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf26, 0x1A0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf27, 0x1B0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf28, 0x1C0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf29, 0x1D0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf30, 0x1E0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sqc2 $vf31, 0x1F0(%0)" : : "r"(p) : "memory");
    v = *(u32 *)(buf + 0x200); VU0_CTC2_NI(16, v);
    v = *(u32 *)(buf + 0x204); VU0_CTC2_NI(17, v);
    v = *(u32 *)(buf + 0x208); VU0_CTC2_NI(18, v);
    v = *(u32 *)(buf + 0x20C); VU0_CTC2_NI(20, v);
    v = *(u32 *)(buf + 0x210); VU0_CTC2_NI(21, v);
    v = *(u32 *)(buf + 0x214); VU0_CTC2_NI(22, v);
    v = *(u16 *)(buf + 0x218); VU0_CTC2_NI(0, v);
    v = *(u16 *)(buf + 0x21A); VU0_CTC2_NI(1, v);
    v = *(u16 *)(buf + 0x21C); VU0_CTC2_NI(2, v);
    v = *(u16 *)(buf + 0x21E); VU0_CTC2_NI(3, v);
    v = *(u16 *)(buf + 0x220); VU0_CTC2_NI(4, v);
    v = *(u16 *)(buf + 0x222); VU0_CTC2_NI(5, v);
    v = *(u16 *)(buf + 0x224); VU0_CTC2_NI(6, v);
    v = *(u16 *)(buf + 0x226); VU0_CTC2_NI(7, v);
    v = *(u16 *)(buf + 0x228); VU0_CTC2_NI(8, v);
    v = *(u16 *)(buf + 0x22A); VU0_CTC2_NI(9, v);
    v = *(u16 *)(buf + 0x22C); VU0_CTC2_NI(10, v);
    v = *(u16 *)(buf + 0x22E); VU0_CTC2_NI(11, v);
    v = *(u16 *)(buf + 0x230); VU0_CTC2_NI(12, v);
    v = *(u16 *)(buf + 0x232); VU0_CTC2_NI(13, v);
    v = *(u16 *)(buf + 0x234); VU0_CTC2_NI(14, v);
    v = *(u16 *)(buf + 0x236); VU0_CTC2_NI(15, v);
    return 1;
}
