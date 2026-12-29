#include "shared/draw/packet/gs_primitive.h"

extern u64 g_GsEnvInitPacket[];

/* Copy the current front framebuffer into VRAM page 0xD0 (16-bit texture copy) and restore FRAME/TEST. */
void effect_gs_copy_fb_to_vram_d00(void) {
    s32 dbuff;
    DmaChannel *gifChan;
    Qword *p;

    sceGsSyncPath(0, 0);
    gifChan = sceDmaGetChan(2);

    p = GS_PACKET;
    p->q = 0;
    p->w[0] = 0x70000000 | 12;
    p++;

    Sg_GetDBuffDC(&dbuff);
    {
        s32 field = dbuff;
        s32 tbp;

        GS_PRIMITIVE_TAG(p,
            SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_UV, 0, 11),
            0x0EEE535136EEULL);

        GS_PACKET_ADD(p, SCE_GS_SET_FRAME(0xD0, 8, SCE_GS_PSMCT16S, 0), GS_REG_FRAME_1);
        GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);

        if (field & 1) {
            tbp = 0;
        } else {
            tbp = 0xD00;
        }
        p->d[0] = (u64)(tbp | (8 << 14) | (9 << 26)) | ((u64)9 << 30);
        p++;
    }

    p->w[0] = 0;
    p->w[1] = 0;
    p++;

    GS_PRIMITIVE_COLOR(p, 0x80, 0x80, 0x80, 0x80);
    GS_PRIMITIVE_POINT(p, GS_SCREEN_X(0), GS_SCREEN_Y(0));

    p->w[0] = 512 << 4;
    p->w[1] = 416 << 4;
    p++;

    GS_PRIMITIVE_POINT(p, GS_SCREEN_X(512), GS_SCREEN_Y(416));
    GS_PACKET_ADD(p, 0, GS_REG_TEXFLUSH);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_FRAME], GS_REG_FRAME_1);

    p->d[0] = g_GsEnvInitPacket[GS_ENV_TEST];
    p->d[1] = GS_REG_TEST_1;

    GS_PACKET_SEND(gifChan);
}
