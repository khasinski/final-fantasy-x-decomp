#include "gs_packet.h"

extern void effect_get_fog_params(s32 *fogDist, s32 *fogColor);

/* Upload GS TEST/TEX1/ZBUF/CLAMP/ALPHA registers for additive triangle-particle draws. */
void triangle_particles_gs_setup(void)
{
    s32 fogDist[4];
    s32 fogColor[4];
    DmaChannel *gifChan;
    Qword *spad;

    sceGsSyncPath(0, 0);
    effect_get_fog_params(fogDist, fogColor);
    gifChan = sceDmaGetChan(2);

    spad = GS_PACKET;
    spad->q = 0;
    spad->w[0] = 0x70000000 | 6;

    spad = GS_PACKET + 1;
    spad->q = 0;
    spad->d[0] = SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1);
    spad->d[1] = GIF_REG_AD;

    spad = GS_PACKET + 2;
    spad->d[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    spad->d[1] = GS_REG_TEST_1;

    spad = GS_PACKET + 3;
    spad->d[0] = SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0);
    spad->d[1] = GS_REG_TEX1_1;

    spad = GS_PACKET + 4;
    spad->d[0] = SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 1);
    spad->d[1] = GS_REG_ZBUF_1;

    spad = GS_PACKET + 5;
    spad->d[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
    spad->d[1] = GS_REG_CLAMP_1;

    spad = GS_PACKET + 6;
    spad->d[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80);
    spad->d[1] = GS_REG_ALPHA_1;

    GS_PACKET_SEND(gifChan);
}
