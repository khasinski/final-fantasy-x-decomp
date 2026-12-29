#include "shared/draw/packet/gs_packet.h"

extern u64 g_GsEnvInitPacket[];

/* Restore default GS TEST_1 and ZBUF_1 registers from g_GsEnvInitPacket. */
void effect_gs_restore_test_zbuf(void)
{
    DmaChannel *gifChan;
    Qword *spad;

    gifChan = sceDmaGetChan(2);

    spad = GS_PACKET;
    spad->q = 0;
    spad->w[0] = 0x70000000 | 3;

    spad = GS_PACKET + 1;
    spad->q = 0;
    spad->d[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    spad->d[1] = GIF_REGS2(GIF_REG_AD, GIF_REG_AD);

    spad = GS_PACKET + 2;
    spad->d[0] = g_GsEnvInitPacket[GS_ENV_TEST];
    spad->d[1] = GS_REG_TEST_1;

    spad = GS_PACKET + 3;
    spad->d[0] = g_GsEnvInitPacket[GS_ENV_ZBUF];
    spad->d[1] = GS_REG_ZBUF_1;

    GS_PACKET_SEND(gifChan);
}
