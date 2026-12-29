#include "shared/draw/packet/gs_packet.h"

extern u64 g_GsEnvInitPacket[];

/* Restore default GS TEST_1 and ZBUF_1 registers from g_GsEnvInitPacket. */
void effect_gs_restore_test_zbuf(void) {
    DmaChannel *gifChan;
    Qword *p;

    sceGsSyncPath(0, 0);
    gifChan = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 2);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_TEST], GS_REG_TEST_1);

    p->d[0] = g_GsEnvInitPacket[GS_ENV_ZBUF];
    p->d[1] = GS_REG_ZBUF_1;

    GS_PACKET_SEND(gifChan);
}
