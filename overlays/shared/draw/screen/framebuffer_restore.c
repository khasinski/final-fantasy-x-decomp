#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/gs_psm.h"
#include "shared/draw/packet/resident_packet.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/overdrive/overdrive_gs_globals.h"

extern void *g_framebuffer_save_buf;

extern int sceGsSetDefLoadImage(GsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(GsLoadImage *, void *);

/* The saved picture: 512 x 416 points of 16 bits in the memory of the GS. */
#define SAVED_BASE 0x1A00
#define SAVED_WIDTH64 8                     /* in units of 64 points */
#define SAVED_FORMAT SCE_GS_PSMCT16S

/* Loads the saved picture into the memory of the GS and draws it over the whole screen. */
void effect_framebuffer_restore(void) {
    GsLoadImage img;
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&img, SAVED_BASE, SAVED_WIDTH64, SAVED_FORMAT, 0, 0, 512, 416);
    FlushCache(0);
    sceGsExecLoadImage(&img, g_framebuffer_save_buf);
    sceGsSyncPath(0, 0);

    ch = sceDmaGetChan(2);

    PACKET_BEGIN(p, 1, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE); /* address and data */
    PACKET_ADD(p, 0, GS_REG_TEXFLUSH);
    PACKET_SEND(ch);

    PACKET_BEGIN(p, 4, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    PACKET_ADD(p, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415), GS_REG_CLAMP_1);
    PACKET_ADD(p, SCE_GS_SET_TEX0(SAVED_BASE, SAVED_WIDTH64, SAVED_FORMAT, 9, 9, 1, 0, 0, 0, 0, 0, 0), GS_REG_TEX0_1);
    PACKET_ADD(p, 0x80 | (1 << 15) | (0x80UL << 32), GS_REG_TEXA); /* alpha 0x80, but 0 for black */
    PACKET_SEND(ch);

    /* A sprite with its texture: colour, two times texture point and corner, one register. */
    PACKET_BEGIN(p, 6, SCE_GIF_SET_TAG(1, 1, 1, 6 | 0x10 | 0x100, 0, 6), 0xE53531);
    PACKET_COLOR(p, 0x80, 0x80, 0x80, 0x80);
    PACKET_UV(p, 0, 0);
    PACKET_CORNER(p, 0, 0);
    PACKET_UV(p, 512, 416);
    PACKET_CORNER(p, 512, 416);
    PACKET_ADD(p, g_GsEnvInitPacket[12], GS_REG_TEST_1);
    PACKET_SEND(ch);
}
