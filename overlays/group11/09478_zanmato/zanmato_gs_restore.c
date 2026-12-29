#include "shared/draw/packet/gs_packet.h"

extern void effect_get_fog_params(s32 *, s32 *);

void effect_gs_restore_zbuf_clamp_fog(void)
{
    s32 fogParams[4];
    s32 fogColor[4];
    DmaChannel *ch;
    Qword *p;

    effect_get_fog_params(fogParams, fogColor);
    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);
    GS_PACKET_BEGIN(p, 3);
    GS_PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, 0x31, 0), GS_REG_ZBUF_1);
    GS_PACKET_ADD(p, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GS_PACKET_ADD(p, SCE_GS_SET_FOGCOL(fogColor[0], fogColor[1], fogColor[2]), GS_REG_FOGCOL);
    GS_PACKET_SEND(ch);
}
