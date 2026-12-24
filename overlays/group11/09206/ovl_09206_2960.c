#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"


void effect_gs_set_test_tex1_zbuf_clamp(void) {
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000005;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008004ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0x0005000DULL;
    p->d[1] = GS_REG_TEST_1;
    p++;

    p->d[0] = 0x21ULL;
    p->d[1] = GS_REG_TEX1_1;
    p++;

    p->d[0] = 0x31000108ULL;
    p->d[1] = GS_REG_ZBUF_1;
    p++;

    p->d[0] = 0x5ULL;
    p->d[1] = GS_REG_CLAMP_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
