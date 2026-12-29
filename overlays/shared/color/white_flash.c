/* 09715, 09757: the white flash of the screen, a sprite over the whole picture. */

#include "shared/draw/packet/gs_packet.h"
#include "shared/draw/screen/screen_state.h"

extern Qword g_GsEnvTestEntry;

extern int particle_mgr_update(void *, void *);

void screen_overlay_draw_white_flash_cb(void *unused0, void *unused1)
{
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 2);
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), GS_REG_ALPHA_1);
    GS_PACKET_SEND(ch);

    p = GS_PACKET;
    p->q = 0;
    p->w[0] = 0x70000004;
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, 0x46, 0, 3);     /* one sprite, blended */
    p->d[1] = 0x551;                                    /* RGBAQ, XYZ2, XYZ2 */
    p++;
    p->w[0] = 255;
    p->w[1] = 255;
    p->w[2] = 255;
    p->w[3] = 128;
    p++;
    p->w[0] = 28664;
    p->w[1] = 29432;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    p->w[0] = 0x8FF8;
    p->w[1] = 0x8CF8;
    p->w[2] = 0;
    p->w[3] = 0;
    GS_PACKET_SEND(ch);

    GS_PACKET_BEGIN(p, 1);
    GS_PACKET_ADD(p, g_GsEnvTestEntry.d[0], GS_REG_TEST_1);
    GS_PACKET_SEND(ch);

    particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
}
