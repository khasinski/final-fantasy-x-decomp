/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B01030..0x01B01374)
 * .text: 2 functions (836 bytes)
 */
#include "scene.h"
#include "shared/battle/effect_api.h"
#include "shared/draw/packet/gs_primitive.h"
#include "camera_particles.h"

extern MindBlastWork *g_scene_work;
extern u8 *g_screen_capture_buf;
extern u64 g_GsEnvInitPacket[];

int sceGsSetDefLoadImage(void *loadImg, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(void *loadImg, void *src);

/* Upload the captured screen buffer to VRAM page 0x1A00 and flush texture cache for shatter pieces. */
void mind_blast_upload_capture_cb(P8PObj *obj)
{
    u8 loadImg[0x60];
    DmaChannel *gifChan;
    Qword *p;

    mind_blast_calc_camera_front_pose(obj->basis.matrix, obj->trans.f);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(loadImg, 0x1A00, 8, SCE_GS_PSMCT16S, 0, 0, 512, 416);
    FlushCache(0);
    sceGsExecLoadImage(loadImg, g_screen_capture_buf);
    sceGsSyncPath(0, 0);
    gifChan = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 1);
    p->d[0] = 0;
    p->d[1] = GS_REG_TEXFLUSH;
    GS_PACKET_SEND(gifChan);
}

/* Draw a fading full-screen additive white quad after Mind Blast shatters the screen. */
void mind_blast_white_fade_task(P8Task *task)
{
    MindBlastWork *work = g_scene_work;
    DmaChannel *gifChan;
    Qword *p;
    int alpha;

    if (work->whiteFadeDelay <= 0) {
        if (work->whiteFadeFrames <= 0) {
            effect_task_free(task);
            return;
        }
        work->whiteFadeFrames -= 1;
    } else {
        work->whiteFadeDelay -= 1;
    }

    gifChan = sceDmaGetChan(2);
    p = GS_PACKET;
    p->q = 0;
    p->w[0] = 0x70000000 | 13;
    p++;
    GS_PRIMITIVE_TAG(p, SCE_GIF_SET_TAG(3, 1, 0, 0, 0, 1), GIF_REG_AD);
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0), GS_REG_ZBUF_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80), GS_REG_ALPHA_1);
    GS_PRIMITIVE_TAG(p,
        SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_BLEND, 0, 5),
        GIF_REGS4(GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_XYZ2, GIF_REG_XYZ2) | (GIF_REG_XYZ2 << 16));
    {
        int white = 0xFF;
        alpha = (work->whiteFadeFrames * white) / 60;
        GS_PRIMITIVE_COLOR(p, white, white, white, alpha);
    }
    p->w[0] = GS_SCREEN_X(0);   p->w[1] = GS_SCREEN_Y(0);   p->w[2] = 0x300000; p->w[3] = 0; p++;
    p->w[0] = GS_SCREEN_X(512); p->w[1] = GS_SCREEN_Y(0);   p->w[2] = 0x300000; p->w[3] = 0; p++;
    p->w[0] = GS_SCREEN_X(0);   p->w[1] = GS_SCREEN_Y(416); p->w[2] = 0x300000; p->w[3] = 0; p++;
    p->w[0] = GS_SCREEN_X(512); p->w[1] = GS_SCREEN_Y(416); p->w[2] = 0x300000; p->w[3] = 0; p++;
    GS_PRIMITIVE_TAG(p, SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1), GIF_REG_AD);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_TEST], GS_REG_TEST_1);
    p->d[0] = g_GsEnvInitPacket[GS_ENV_ZBUF];
    p->d[1] = GS_REG_ZBUF_1;
    GS_PACKET_SEND(gifChan);
}
