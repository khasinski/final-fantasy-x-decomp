#include "shared/draw/packet/gs_packet.h"

/* Configure GS TEST/TEX1/ZBUF/CLAMP state for UV-scrolled character overlay meshes. */
void effect_gs_set_overlay_blend_state(void)
{
    DmaChannel *gifChan;
    Qword *spad;

    sceGsSyncPath(0, 0);
    gifChan = sceDmaGetChan(2);

    spad = GS_PACKET;
    spad->q = 0;
    spad->w[0] = 0x70000000 | 5;

    spad = GS_PACKET + 1;
    spad->q = 0;
    spad->d[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    spad->d[1] = GIF_REG_AD;

    spad = GS_PACKET + 2;
    spad->d[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    spad->d[1] = GS_REG_TEST_1;

    spad = GS_PACKET + 3;
    spad->d[0] = SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0);
    spad->d[1] = GS_REG_TEX1_1;

    spad = GS_PACKET + 4;
    spad->d[0] = SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0);
    spad->d[1] = GS_REG_ZBUF_1;

    spad = GS_PACKET + 5;
    spad->d[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
    spad->d[1] = GS_REG_CLAMP_1;

    GS_PACKET_SEND(gifChan);
}
