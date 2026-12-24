#include "scene.h"
#include "externs.h"
#include "gs_primitive.h"
/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B01378..0x01B01798)
 * Load base: 0x01B00000, .text: 0x01B01378..0x01B01798 (1 function)
 */

extern MindBlastWork *g_scene_work;
extern void *g_screen_capture_buf;

extern void mind_blast_upload_capture_cb(P8PObj *);
extern void mind_blast_white_fade_task(P8Task *);

struct SgDBuffDc;
int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
int sceGsExecStoreImage(void *, void *);
P8PObj *particle_mgr_start(void *, P8PObj *, int, int, float, int, void *);

/* Capture the front framebuffer to RAM, spawn shatter screen-piece particles, flash, and zoom blur. */
void mind_blast_shatter_screen_start(void)
{
    u8 storeImg[0x70];
    int dbuff[4];
    int unused;
    DmaChannel *gifChan;
    Qword *p;
    MindBlastWork *work;
    u8 *mgr;
    P8PObj *ctx;
    float pieceScale;
    float pieceScaleY;
    P8PObj *started;
    ColorTrack *flash;
    ScreenProjection *zoom;

    sceGsSyncPath(0, 0);
    gifChan = sceDmaGetChan(2);

    p = GS_PACKET;
    p->q = 0;
    p->w[0] = 0x70000000 | 12;
    p++;

    Sg_GetDBuffDC(dbuff);
    {
        int field = dbuff[0];
        int tbp;

        GS_PRIMITIVE_TAG(p,
            SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_UV, 0, 11),
            0x0EEE535136EEULL);

        GS_PACKET_ADD(p, SCE_GS_SET_FRAME(0xD0, 8, SCE_GS_PSMCT16S, 0), GS_REG_FRAME_1);

        tbp = (field & 1) ? 0xD00 : 0;
        GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);

        {
            u64 tex0 = (u64)(long)(0x24020000 | tbp);
            tex0 |= 0x240000000ULL;
            p->d[0] = tex0;
        }
    }
    p++;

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

    sceGsSetDefStoreImage(storeImg, 0x1A00, 8, SCE_GS_PSMCT16S, 0, 0, 512, 416);
    FlushCache(0);
    sceGsExecStoreImage(storeImg, g_screen_capture_buf);
    {
        int keep_v0 = sceGsSyncPath(0, 0);
        work = g_scene_work;
        mgr = g_particle_mgr;
        particle_mgr_free(mgr, &work->shatter[5]);
    }

    pieceScale = effect_camera_get_depth_scale() * 0.000157f;
    ctx = &work->shatter[4];
    started = particle_mgr_start(mgr, ctx, 4, 0, pieceScale, 0, 0);
    pieceScaleY = pieceScale * 0.9285714f;
    ctx->mode = 2;
    ctx->on_tick = mind_blast_upload_capture_cb;
    started->scale.v.y = pieceScaleY;

    ctx = &work->shatter[3];
    started = particle_mgr_start(mgr, ctx, 3, 0, pieceScale, 0, 0);
    ctx->mode = 2;
    started->scale.v.y = pieceScaleY;
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;

    ctx = &work->shatter[2];
    started = particle_mgr_start(mgr, ctx, 2, 0, pieceScale, 0, 0);
    ctx->mode = 2;
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;
    {
        float *sy = &started->scale.v.y;
        *sy = pieceScaleY;
    }

    ctx = &work->shatter[1];
    started = particle_mgr_start(mgr, ctx, 1, 0, pieceScale, 0, 0);
    ctx->mode = 2;
    started->scale.v.y = pieceScaleY;
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;

    flash = &work->flash;
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 12);

    zoom = &work->zoomBlur;
    zoom->rgba[0] = 0x80;
    zoom->rgba[1] = 0x80;
    zoom->rgba[2] = 0x80;
    zoom->rgba[3] = 0x30;
    zoom->screenX = 0x100;
    zoom->screenY = 0xD0;
    zoom->params[1] = 0.05f;
    zoom->mode = 0;
    zoom->w110 = 0;
    zoom->params[0] = 0.0f;
    zoom->params[2] = 0.0f;
    effect_zoom_blur_start(zoom, 0x32);

    work->whiteFadeDelay = 0xC;
    work->whiteFadeFrames = 0x1E;
    effect_task_enqueue(effect_task_alloc(mind_blast_white_fade_task));
}
