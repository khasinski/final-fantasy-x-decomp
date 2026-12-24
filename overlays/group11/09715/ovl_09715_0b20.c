/* 09715/09757 camera-locked sprite update, spawn, and cleanup (420 B span / 416 B code, 3 funcs). */

#include "effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x60];
    float f60;
    float f64;
    float f68;
    float f6C;
    u8 pad70[0x10];
    Vec4 mat80[4];
    u8 padC0[0x10];
    Vec4 posD0;
    u8 padE0[0x24];
    void *fn104;
    u8 pad108[0x1E];
    u8 b126;
} Ovl09715Ctx;

extern Ovl09715Ctx g_screen_overlay_particle;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);
extern void Sg_FadeInW(int);
extern int particle_mgr_start(void *, void *, int, int, float, int, int);
extern void screen_overlay_draw_white_flash_cb(void *arg0, void *arg1);
extern void particle_mgr_free_all(void *);

void screen_overlay_sync_cam_cb(Ovl09715Ctx *ctx)
{
    Vec4 mat0[4];
    Vec4 mat1[4];
    Vec4 v;
    float s;

    effect_copy_screen_camera_mtx(mat0, mat1);
    sceVu0InversMatrix(ctx->mat80, mat1);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 5.0f;
    v.w = 1.0f;
    sceVu0ApplyMatrix(&ctx->posD0, ctx->mat80, &v);
    ctx->posD0.w = 1.0f;
    s = effect_camera_get_depth_scale() * 0.003f;
    ctx->f6C = s;
    ctx->f68 = s;
    ctx->f64 = s;
    ctx->f60 = s;
}

void screen_overlay_start_flash_cb(void)
{
    Ovl09715Ctx *ctx;

    Sg_FadeInW(1);
    ctx = &g_screen_overlay_particle;
    particle_mgr_start(g_ovl_mgr, ctx, 0, 30, 0.003f, 0, 0);
    ctx->fn104 = (void *)screen_overlay_sync_cam_cb;
    ctx->b126 = 2;
    g_white_flash_draw_hook_id = op_func_after_ot3d_set(screen_overlay_draw_white_flash_cb, 0, 0, 0);
}

void screen_overlay_wait_end_cb(EffectScript *scr)
{
    if (g_end_requested == 1) {
        particle_mgr_free_all(g_ovl_mgr);
        op_func_after_ot3d_free(g_white_flash_draw_hook_id);
        g_white_flash_draw_hook_id = -1;
        scr->state = EFFECT_SCRIPT_RUNNING;
    }
}
