#include "shared/draw/packet/gs_packet.h"

extern u64 g_GsEnvInitPacket[];

void effect_gs_restore_zbuf(void)
{
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);
    GS_PACKET_BEGIN(p, 1);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[6], GS_REG_ZBUF_1);
    GS_PACKET_SEND(ch);
}
