#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
typedef unsigned long u64;

extern u64 g_GsEnvInitPacket[];


void effect_gs_restore_test_zbuf(void) {
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47ULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[6];
    p->d[1] = 0x4EULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
