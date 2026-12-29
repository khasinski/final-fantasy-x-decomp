#include "shared/draw/packet/gs_packet.h"

extern void effect_get_fog_params(s32 *, s32 *);

void effect_gs_setup_shards_fog(void)
{
    s32 fogParams[4];
    s32 fogColor[4];
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    effect_get_fog_params(fogParams, fogColor);
    ch = sceDmaGetChan(2);
    GS_PACKET_BEGIN(p, 5);
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0), GS_REG_TEX1_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, 0x31, 1), GS_REG_ZBUF_1);
    GS_PACKET_ADD(p, SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GS_PACKET_ADD(p, SCE_GS_SET_FOGCOL(fogColor[0], fogColor[1], fogColor[2]), GS_REG_FOGCOL);
    GS_PACKET_SEND(ch);
}
