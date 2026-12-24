#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"

#include "ovl_resident.h"


void effect_gs_set_test_tex1_zbuf_clamp_nowait(void) {
    DmaChannel *ch;
    Qword *p;

    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000005;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008004ULL;
    p->ul64[1] = 0xE;
    p++;

    p->ul64[0] = 0x0005000DULL;
    p->ul64[1] = GS_REG_TEST_1;
    p++;

    p->ul64[0] = 0x21ULL;
    p->ul64[1] = GS_REG_TEX1_1;
    p++;

    p->ul64[0] = 0x31000108ULL;
    p->ul64[1] = GS_REG_ZBUF_1;
    p++;

    p->ul64[0] = 0x5ULL;
    p->ul64[1] = GS_REG_CLAMP_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
