#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
typedef unsigned int u128 __attribute__((mode(TI)));


void effect_gs_set_overlay_blend_state(void)
{
    DmaChannel *ch;
    Qword *spad;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    spad = (Qword *)0x70000000;
    spad->q = 0;
    spad->w[0] = 0x70000005;

    spad = (Qword *)0x70000010;
    spad->q = 0;
    spad->d[0] = 0x1000000000008004UL;
    spad->d[1] = 14;

    spad = (Qword *)0x70000020;
    spad->d[0] = 0x0005000DUL;
    spad->d[1] = GS_REG_TEST_1;

    spad = (Qword *)0x70000030;
    spad->d[0] = 33;
    spad->d[1] = GS_REG_TEX1_1;

    spad = (Qword *)0x70000040;
    spad->d[0] = 0x31000108UL;
    spad->d[1] = GS_REG_ZBUF_1;

    spad = (Qword *)0x70000050;
    spad->d[0] = 0;
    spad->d[1] = GS_REG_CLAMP_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
