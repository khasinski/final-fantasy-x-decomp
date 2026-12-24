#include "gs_packet.h"

extern u64 g_GsEnvInitPacket[];

void effect_gs_restore_test_zbuf(void) {
    DmaChannel *ch;
    Qword *p;

    ch = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 2);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_TEST], GS_REG_TEST_1);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_ZBUF], GS_REG_ZBUF_1);
    GS_PACKET_SEND(ch);
}
