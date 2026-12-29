#include "common.h"
#include "shared/battle/effect_api.h"
#include "shared/draw/packet/gs_primitive.h"

typedef struct BlurObj {
    u8 pad00[0x10];
    Qword q[13];        /* 0x10..0xDF */
    u8 padE0[0x10];
    u8 r;               /* 0xF0 */
    u8 g;               /* 0xF1 */
    u8 b;               /* 0xF2 */
    u8 a;               /* 0xF3 */
    u8 padF4[0x4];
    float zoomStart;    /* 0xF8 */
    float zoomMid;      /* 0xFC */
    float zoomEnd;      /* 0x100 */
    s32 duration;       /* 0x104 */
    s32 remaining;      /* 0x108 */
    s32 fadeSteps;      /* 0x10C */
    s32 delay;          /* 0x110 */
    s32 centerX;        /* 0x114 */
    s32 centerY;        /* 0x118 */
    u8 pad11C[0xA];
    u16 flags;          /* 0x126 */
} BlurObj;

extern Qword g_GsEnvTestEntry;

void effect_project_target_to_screen(BlurObj *obj);

void effect_zoom_blur_task(P8Task *task);

/* Initialize a radial zoom-blur pass and enqueue its per-frame task. */
void effect_zoom_blur_start(void *arg, s32 duration)
{
    BlurObj *blur = arg;
    P8Task *task;

    blur->flags = 0;
    blur->remaining = duration;
    blur->duration = duration;
    blur->fadeSteps = 8;
    task = effect_task_alloc(effect_zoom_blur_task);
    task->arg.work = blur;
    effect_task_enqueue(task);
}

/* Draw one radial zoom-blur feedback sprite over the current display buffer. */
void effect_zoom_blur_task(P8Task *task)
{
    BlurObj *blur = task->arg.work;
    u32 dbuff[4];
    float cx;
    float cy;
    float scale;
    float u0, v0, u1, v1;
    Qword *p;
    u64 tex0;
    u64 alpha;
    s32 tbp;

    if (blur->delay > 0) {
        blur->delay--;
        return;
    }

    Sg_GetDBuffDC((int *)dbuff);
    p = &blur->q[6];
    tbp = 0;
    if (dbuff[0] & 1) {
        tbp = 0xD00;
    }
    alpha = SCE_GS_SET_ALPHA(0, 1, 2, 1, blur->a);
    tex0 = SCE_GS_SET_TEX0(tbp, 8, 1, 9, 9, 1, 0, 0, 0, 0, 0, 0);
    blur->q[0].q = 0;
    blur->q[0].d[0] = SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1);
    blur->q[0].d[1] = GIF_REG_AD;
    blur->q[1].d[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
    blur->q[1].d[1] = GS_REG_TEST_1;
    blur->q[2].d[0] = alpha;
    blur->q[2].d[1] = GS_REG_ALPHA_1;
    blur->q[3].d[0] = SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415);
    blur->q[3].d[1] = GS_REG_CLAMP_1;
    blur->q[4].d[0] = tex0;
    blur->q[4].d[1] = GS_REG_TEX0_1;
    blur->q[5].d[0] = SCE_GS_SET_TEXA(0x80, 1, 0x80);
    blur->q[5].d[1] = GS_REG_TEXA;
    effect_project_target_to_screen(blur);

    cx = (float)blur->centerX;
    cy = (float)blur->centerY;
    scale = bezier_eval_quad(blur->zoomStart, blur->zoomMid, blur->zoomEnd,
                             (float)(blur->duration - blur->remaining) / (float)blur->duration);

    GS_PRIMITIVE_TAG(p,
        SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 6),
        GIF_REGS4(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_ST) |
            (GIF_REGS2(GIF_REG_XYZ2, GIF_REG_AD) << 16));

    v0 = (cy * (1.0f / 208.0f)) * scale * 0.8125f;
    u0 = (cx * (1.0f / 256.0f)) * scale;
    GS_PRIMITIVE_TEXCOORD(p, u0, v0);
    GS_PRIMITIVE_COLOR(p, blur->r, blur->g, blur->b, 128);
    GS_PRIMITIVE_POINT(p, GS_SCREEN_X(0), GS_SCREEN_Y(0));

    v1 = (1.0f - ((416.0f - cy) * (1.0f / 208.0f)) * scale) * 0.8125f;
    u1 = 1.0f - ((512.0f - cx) * (1.0f / 256.0f)) * scale;
    GS_PRIMITIVE_TEXCOORD(p, u1, v1);

    p->w[0] = GS_SCREEN_X(512);
    p->w[1] = GS_SCREEN_Y(416);
    p->w[2] = 0;
    p->w[3] = 0;

    blur->q[12].d[0] = g_GsEnvTestEntry.d[0];
    blur->q[12].d[1] = GS_REG_TEST_1;
    op_packet_add_ot_after_ppp(blur, 14, 4, 0);

    if (blur->remaining <= 0) {
        blur->a >>= 1;
        if (blur->fadeSteps <= 0) {
            blur->flags |= 0x8000;
            effect_task_free(task);
        } else {
            blur->fadeSteps--;
        }
    } else {
        blur->remaining--;
    }
}
