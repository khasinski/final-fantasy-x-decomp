#include "shared/draw/packet/gs_packet.h"

/* Alpha and depth test, filtered textures, depth writes on and textures that end at their edge. */
void effect_gs_set_test_tex1_zbuf_clamp_nowait(void) {
    DmaChannel *ch;
    Qword *p;

    ch = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 4);
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0), GS_REG_TEX1_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0), GS_REG_ZBUF_1);
    GS_PACKET_ADD(p, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GS_PACKET_SEND(ch);
}
