#include "ffx/dma_channel.h"
#include "color_track.h"
#include "p8_types.h"
#include "ovl_qword.h"
#include "externs.h"
/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B01378..0x01B01798)
 * Load base: 0x01B00000, .text: 0x01B01378..0x01B01798 (1 function)
 */

typedef unsigned long u64;

typedef struct Ovl09396Ctx_1378 {
    u8 pad00[0x104];
    void *p104;
    u8 pad108[0x1E];
    u8 b126;
    u8 pad127[0x09];
} Ovl09396Ctx_1378;

typedef struct RetCtx {
    u8 pad00[0x64];
    float f64;
} RetCtx;

typedef struct SubAC0 {
    u8 pad00[0xF0];
    u8 bF0;
    u8 bF1;
    u8 bF2;
    u8 bF3;
    u8 padF4[0x04];
    int wF8;
    float fFC;
    int w100;
    u8 pad104[0x0C];
    int w110;
    int w114;
    int w118;
    u8 pad11C[0x08];
    u16 h124;
} SubAC0;

typedef struct Work09396 {
    u8 pad000[0x130];
    Ovl09396Ctx_1378 ctx1;      /* 0x130 */
    Ovl09396Ctx_1378 ctx2;      /* 0x260 */
    Ovl09396Ctx_1378 ctx3;      /* 0x390 */
    Ovl09396Ctx_1378 ctx4;      /* 0x4C0 */
    Ovl09396Ctx_1378 ctx5;      /* 0x5F0 */
    u8 pad720[0x280];
    ColorTrack sub9A0;    /* 0x9A0 */
    u8 padA40[0x80];
    SubAC0 subAC0;    /* 0xAC0 */
    u8 padBE8[0x1C];
    int wC04;         /* 0xC04 */
    int wC08;         /* 0xC08 */
} Work09396;

extern Work09396 *g_scene_work;
extern void *g_screen_capture_buf;

extern void mind_blast_upload_capture_cb(void);
extern void mind_blast_white_fade_task(P8Task *);

int sceGsSyncPath(int, int);
struct SgDBuffDc;
struct SgDBuffDc *Sg_GetDBuffDC(int *);
int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
void FlushCache(int);
int sceGsExecStoreImage(void *, void *);
void particle_mgr_free(void *, void *);
float effect_camera_get_depth_scale(void);
RetCtx *particle_mgr_start(void *, void *, int, int, float, int, void *);
void effect_color_flash_start(void *, int);
void effect_zoom_blur_start(void *, int);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

void mind_blast_shatter_screen_start(void)
{
    u8 buf[0x70];
    int disp[4];
    int d;
    DmaChannel *ch;
    Qword *p;
    Work09396 *w;
    u8 *mgr;
    Ovl09396Ctx_1378 *ctx;
    float sc;
    float sc2;
    RetCtx *r;
    ColorTrack *s9;
    SubAC0 *sa;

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
        p->d[1] = 0x4CULL;
        p++;

        tbp = (d & 1) ? 0xD00 : 0;
        p->d[0] = 0x0003000DULL;
        p->d[1] = 0x47ULL;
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
    p->d[1] = 0x3FULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[4];
    p->d[1] = 0x4CULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    sceGsSetDefStoreImage(buf, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(buf, g_screen_capture_buf);
    {
        int keep_v0 = sceGsSyncPath(0, 0);
        w = g_scene_work;
        mgr = g_particle_mgr;
        particle_mgr_free(mgr, &w->ctx5);
    }

    sc = effect_camera_get_depth_scale() * 0.000157f;
    ctx = &w->ctx4;
    r = particle_mgr_start(mgr, ctx, 4, 0, sc, 0, 0);
    sc2 = sc * 0.9285714f;
    ctx->b126 = 2;
    ctx->p104 = mind_blast_upload_capture_cb;
    r->f64 = sc2;

    ctx = &w->ctx3;
    r = particle_mgr_start(mgr, ctx, 3, 0, sc, 0, 0);
    ctx->b126 = 2;
    r->f64 = sc2;
    ctx->p104 = mind_blast_follow_camera_cb;

    ctx = &w->ctx2;
    r = particle_mgr_start(mgr, ctx, 2, 0, sc, 0, 0);
    ctx->b126 = 2;
    ctx->p104 = mind_blast_follow_camera_cb;
    r->f64 = sc2;

    ctx = &w->ctx1;
    r = particle_mgr_start(mgr, ctx, 1, 0, sc, 0, 0);
    ctx->b126 = 2;
    r->f64 = sc2;
    ctx->p104 = mind_blast_follow_camera_cb;

    s9 = &w->sub9A0;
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

    sa = &w->subAC0;
    sa->bF0 = 0x80;
    sa->bF1 = 0x80;
    sa->bF2 = 0x80;
    sa->bF3 = 0x30;
    sa->w114 = 0x100;
    sa->w118 = 0xD0;
    sa->fFC = 0.05f;
    sa->h124 = 0;
    sa->w110 = 0;
    sa->wF8 = 0;
    sa->w100 = 0;
    effect_zoom_blur_start(sa, 0x32);

    w->wC04 = 0xC;
    w->wC08 = 0x1E;
    effect_task_enqueue(effect_task_alloc(mind_blast_white_fade_task));
}
