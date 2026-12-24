#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "scene.h"
#include "ovl_qword.h"
#include "externs.h"
/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B01378..0x01B01798)
 * Load base: 0x01B00000, .text: 0x01B01378..0x01B01798 (1 function)
 */

typedef unsigned long u64;

extern MindBlastWork *g_scene_work;
extern void *g_screen_capture_buf;

extern void mind_blast_upload_capture_cb(P8PObj *);
extern void mind_blast_white_fade_task(P8Task *);

int sceGsSyncPath(int, int);
struct SgDBuffDc;
struct SgDBuffDc *Sg_GetDBuffDC(int *);
int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
void FlushCache(int);
int sceGsExecStoreImage(void *, void *);
void particle_mgr_free(void *, P8PObj *);
float effect_camera_get_depth_scale(void);
P8PObj *particle_mgr_start(void *, P8PObj *, int, int, float, int, void *);
void effect_color_flash_start(ColorTrack *, int);
void effect_zoom_blur_start(ScreenProjection *, int);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

void mind_blast_shatter_screen_start(void)
{
    u8 buf[0x70];
    int disp[4];
    int d;
    DmaChannel *ch;
    Qword *p;
    MindBlastWork *w;
    u8 *mgr;
    P8PObj *ctx;
    float sc;
    float sc2;
    P8PObj *r;
    ColorTrack *s9;
    ScreenProjection *sa;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x7000000C;
    p++;

    Sg_GetDBuffDC(disp);
    {
        int d = disp[0];
        int tbp;

        p->q = 0;
        p->d[0] = 0xB08B400000008001ULL;
        p->d[1] = 0x0EEE535136EEULL;
        p++;

        p->d[0] = 0x0A0800D0ULL;
        p->d[1] = GS_REG_FRAME_1;
        p++;

        tbp = (d & 1) ? 0xD00 : 0;
        p->d[0] = 0x0003000DULL;
        p->d[1] = GS_REG_TEST_1;
        p++;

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

    p->w[0] = 0x80;
    p->w[1] = 0x80;
    p->w[2] = 0x80;
    p->w[3] = 0x80;
    p++;

    p->w[0] = 0x6FF8;
    p->w[1] = 0x72F8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = 0x2000;
    p->w[1] = 0x1A00;
    p++;

    p->w[0] = 0x8FF8;
    p->w[1] = 0x8CF8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->d[0] = 0;
    p->d[1] = GS_REG_TEXFLUSH;
    p++;

    p->d[0] = g_GsEnvInitPacket[4];
    p->d[1] = GS_REG_FRAME_1;
    p++;

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = GS_REG_TEST_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    sceGsSetDefStoreImage(buf, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(buf, g_screen_capture_buf);
    {
        int keep_v0 = sceGsSyncPath(0, 0);
        w = g_scene_work;
        mgr = g_particle_mgr;
        particle_mgr_free(mgr, &w->shatter[5]);
    }

    sc = effect_camera_get_depth_scale() * 0.000157f;
    ctx = &w->shatter[4];
    r = particle_mgr_start(mgr, ctx, 4, 0, sc, 0, 0);
    sc2 = sc * 0.9285714f;
    ctx->mode = 2;
    ctx->on_tick = mind_blast_upload_capture_cb;
    r->scale.v.y = sc2;

    ctx = &w->shatter[3];
    r = particle_mgr_start(mgr, ctx, 3, 0, sc, 0, 0);
    ctx->mode = 2;
    r->scale.v.y = sc2;
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;

    ctx = &w->shatter[2];
    r = particle_mgr_start(mgr, ctx, 2, 0, sc, 0, 0);
    ctx->mode = 2;
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;
    {
        float *sy = &r->scale.v.y;
        *sy = sc2;
    }

    ctx = &w->shatter[1];
    r = particle_mgr_start(mgr, ctx, 1, 0, sc, 0, 0);
    ctx->mode = 2;
    r->scale.v.y = sc2;
    ctx->on_tick = (P8PObjFn)mind_blast_follow_camera_cb;

    s9 = &w->flash;
    s9->start[2] = 0xFF;
    s9->start[1] = 0xFF;
    s9->start[0] = 0xFF;
    s9->start[3] = 0x80;
    s9->end[0] = 0xFF;
    s9->end[1] = 0xFF;
    s9->end[2] = 0xFF;
    s9->end[3] = 0;
    s9->delay = 0;
    s9->blend = 0x48;
    s9->fix = 0;
    effect_color_flash_start(s9, 12);

    sa = &w->zoomBlur;
    sa->rgba[0] = 0x80;
    sa->rgba[1] = 0x80;
    sa->rgba[2] = 0x80;
    sa->rgba[3] = 0x30;
    sa->screenX = 0x100;
    sa->screenY = 0xD0;
    sa->params[1] = 0.05f;
    sa->mode = 0;
    sa->w110 = 0;
    sa->params[0] = 0.0f;
    sa->params[2] = 0.0f;
    effect_zoom_blur_start(sa, 0x32);

    w->whiteFadeDelay = 0xC;
    w->whiteFadeFrames = 0x1E;
    effect_task_enqueue(effect_task_alloc(mind_blast_white_fade_task));
}
