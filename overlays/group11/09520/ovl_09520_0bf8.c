#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 pos;
    float fE0;
    float fE4;
    float fE8;
    u8 padEC[0x44];
} Ovl09520Ctx;

typedef struct {
    s32 w00;
    s32 w04;
} Cfg808;

extern u8 D_01B00040[];
extern const P8MotCmd D_01B007C0[];
extern Cfg808 D_01B00808;
extern void effect_task_terminate_after_delay(P8Task *);
extern s32 D_01B04AA0;
extern P8Motion D_01B04AA8;
extern P8Fade D_01B04AD0[];
extern u8 *D_01B04B50;
extern s32 D_01B04B54;
extern P8PppMgr D_01B04B58;
extern Ovl09520Ctx D_01B04BA0[];
extern u8 *D_01B05060;
extern u8 *D_01B05064;
extern u8 D_01B0A2D0[];
extern u8 D_01B8F400[];

extern void Ch_ClutCreate(void *);
extern void op_chara_hsv_make(void *, void *);

extern void effect_targets_init_field(int);
extern void *effect_target_get_handle(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, Vec4 *, int);
extern void effect_target_bindeff_off(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_set_map_color_mod(int);
extern void effect_se_play(void *, int, int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern int particle_mgr_start(void *, void *, float, int, int, int, void *);
extern int particle_mgr_update(void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

extern void sin_death_hsv_fade_task(P8Task *);
void sin_death_main_task(P8Task *a0);

int sin_death_scene_init(void)
{
    u8 *p = D_01B8F400;
    u8 *res;
    P8PppMgr *mgr;
    Ovl09520Ctx *ctx;
    Vec4 pos;
    float f20;
    void *chr;

    D_01B05060 = p;
    D_01B05064 = p + 0x40000;
    D_01B04B50 = p + 0x140000;
    D_01B00808.w00 = 20;
    D_01B00808.w04 = 0;
    effect_targets_init_field(D_01B04AA0);

    res = D_01B0A2D0;
    mgr = &D_01B04B58;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05060, 0x40000);
    effect_target_get_pos(-1, &pos, 0);
    f20 = effect_target_get_yaw(-1);

    ctx = &D_01B04BA0[2];
    particle_mgr_start(mgr, ctx, 0.4f, 2, 0, 0, 0);
    MMI_COPY_VEC_A3(&ctx->pos, &pos);
    ctx->fC4 = f20;
    ctx->fE8 = -14.0f;

    ctx = &D_01B04BA0[0];
    particle_mgr_start(mgr, ctx, 0.4f, 0, 30, 0, 0);
    MMI_COPY_VEC_A3(&ctx->pos, &pos);
    ctx->fC4 = f20;

    ctx = &D_01B04BA0[3];
    particle_mgr_start(mgr, ctx, 1.5f, 3, 150, 0, 0);
    MMI_COPY_VEC_A3(&ctx->pos, &pos);
    ctx->fC4 = f20;
    ctx->pos.y += 40.0f;

    ctx = &D_01B04BA0[1];
    particle_mgr_start(mgr, ctx, 0.6f, 1, 300, 0, 0);
    MMI_COPY_VEC_A3(&ctx->pos, &pos);
    ctx->fC4 = f20;

    chr = effect_target_get_handle(-1);
    Ch_ClutCreate(chr);
    op_chara_hsv_make(chr, D_01B04B50);

    D_01B04B54 = 120;
    effect_screen_fade_gray_start(&D_01B04AD0[0], 1.0f, 0.5f, 60, 0);
    effect_screen_fade_gray_start(&D_01B04AD0[1], 0.5f, 1.0f, 30, 450);
    effect_set_map_color_mod(1);
    effect_target_bindeff_off(-1);
    effect_se_play(res, 0, 64, 256);
    effect_motion_seq_init(-1, &D_01B04AA8, D_01B007C0);
    effect_task_enqueue(effect_task_alloc(sin_death_hsv_fade_task));
    effect_task_enqueue(effect_task_alloc(sin_death_main_task));
    return 0;
}

void sin_death_main_task(P8Task *a0)
{
    int r = effect_motion_seq_update(&D_01B04AA8);
    if (particle_mgr_update(&D_01B04B58, D_01B05064) == 1 && r == 1) {
        Ch_ClutDispose(effect_target_get_handle(-1));
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
