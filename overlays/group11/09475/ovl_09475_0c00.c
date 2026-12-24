#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/types.h"

#include "ovl_resident.h"

extern u64 g_GsEnvInitPacket[];


void effect_gs_restore_test_zbuf(void) {
    DmaChannel *ch;
    Qword *p;

    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000003;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008002ULL;
    p->ul64[1] = 0xE;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[12];
    p->ul64[1] = GS_REG_TEST_1;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[6];
    p->ul64[1] = GS_REG_ZBUF_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
