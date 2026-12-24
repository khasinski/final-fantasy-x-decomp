#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

extern u64 g_GsEnvInitPacket[];

void effect_gs_restore_test_zbuf(void)
{
    DmaChannel *ch;
    Qword *spad;

    ch = sceDmaGetChan(2);

    spad = (Qword *)0x70000000;
    spad->q = 0;
    spad->w[0] = 0x70000003;

    spad = (Qword *)0x70000010;
    spad->q = 0;
    spad->d[0] = 0x2000000000008001UL;
    spad->d[1] = 0xEE;

    spad = (Qword *)0x70000020;
    spad->d[0] = g_GsEnvInitPacket[12];
    spad->d[1] = 71;

    spad = (Qword *)0x70000030;
    spad->d[0] = g_GsEnvInitPacket[6];
    spad->d[1] = 78;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
