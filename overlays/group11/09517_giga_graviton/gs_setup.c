#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"

#include "shared/battle/resident_api.h"


#define SCRATCHPAD_QWORD(n) ((Qword *)(0x70000000 + (n) * 0x10))

void effect_gs_set_test_tex1_zbuf_clamp_repeat(void)
{
    DmaChannel *ch;
    Qword *spad;

    ch = sceDmaGetChan(2);

    spad = SCRATCHPAD_QWORD(0);
    spad->ul128 = 0;
    spad->ui32[0] = 0x70000005;

    spad = SCRATCHPAD_QWORD(1);
    spad->ul128 = 0;
    spad->ul64[0] = 0x1000000000008004UL;
    spad->ul64[1] = 14;

    spad = SCRATCHPAD_QWORD(2);
    spad->ul64[0] = 0x0005000DUL;
    spad->ul64[1] = GS_REG_TEST_1;

    spad = SCRATCHPAD_QWORD(3);
    spad->ul64[0] = 33;
    spad->ul64[1] = GS_REG_TEX1_1;

    spad = SCRATCHPAD_QWORD(4);
    spad->ul64[0] = 0x31000108UL;
    spad->ul64[1] = GS_REG_ZBUF_1;

    spad = SCRATCHPAD_QWORD(5);
    spad->ul64[0] = 0;
    spad->ul64[1] = GS_REG_CLAMP_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
