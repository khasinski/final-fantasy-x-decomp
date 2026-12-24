#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ovl_resident.h"

typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
} Qword1370;

extern void effect_get_fog_params(s32 *a0, s32 *a1);

void effect_gs_setup_shards_fog(void)
{
    s32 buf0[4];
    s32 buf1[4];
    DmaChannel *ch;
    Qword1370 *spad;

    sceGsSyncPath(0, 0);
    effect_get_fog_params(buf0, buf1);
    ch = sceDmaGetChan(2);

    spad = (Qword1370 *)0x70000000;
    spad->q = 0;
    spad->w[0] = 0x70000006;

    spad = (Qword1370 *)0x70000010;
    spad->q = 0;
    spad->d[0] = 0x1000000000008005UL;
    spad->d[1] = 14;

    spad = (Qword1370 *)0x70000020;
    spad->d[0] = 0x0005000DUL;
    spad->d[1] = GS_REG_TEST_1;

    spad = (Qword1370 *)0x70000030;
    spad->d[0] = 33;
    spad->d[1] = GS_REG_TEX1_1;

    spad = (Qword1370 *)0x70000040;
    spad->d[0] = 0x000131000108UL;
    spad->d[1] = GS_REG_ZBUF_1;

    spad = (Qword1370 *)0x70000050;
    spad->d[0] = 0;
    spad->d[1] = GS_REG_CLAMP_1;

    spad = (Qword1370 *)0x70000060;
    spad->d[0] = (u64)buf1[0] | ((u64)buf1[1] << 8) | ((u64)buf1[2] << 16);
    spad->d[1] = GS_REG_FOGCOL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
