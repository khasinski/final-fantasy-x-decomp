#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x0C];
    s32 w0C;
} Cfg824;

extern u8 D_01B96640[];
extern void *D_01B07040;
extern void *D_01B07044;
extern P8PppMgr D_01B04A00;
extern P8PObj D_01B04A40[];
extern u8 D_01B0DCB0[];
extern u8 D_01B00040[];
extern s32 D_01B006C0[];
extern u8 D_01B006A8[];
extern P8MotCmd D_01B006D0[];
extern Cfg824 D_01B00824;
extern u8 effect_apply_damage_all[];
extern P8Motion D_01B04958;
extern P8Fade D_01B04980[];
extern void effect_motion_particles_wait_done_task(P8Task *);

extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_targets_get_center_pos(P8Vec *);
extern s32 effect_target_get_model_id(s32);
extern float effect_target_get_ground_y(s32);
extern void effect_target_get_pos(s32, P8Vec *, s32);
extern float effect_target_get_yaw(s32);
extern int particle_mgr_start(void *, void *, s32, s32, float, s32, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, s32, s32);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 demi_fury_scene_init(void)
{
    P8Vec v0;
    P8Vec v1;
    u8 *p = D_01B96640;
    P8PppMgr *mgr = &D_01B04A00;
    P8PObj *ctx;
    P8Fade *fade;
    s32 id;
    s32 found;
    s32 *tbl;
    float ang;
    s32 i, n;
    s32 delay;
    s32 d;

    D_01B07044 = p + 0x40000;
    D_01B07040 = p;
    mgr->cfg = P8ParticleConfig(D_01B0DCB0, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B07040, 0x40000);

    effect_targets_get_center_pos(&v0);
    id = effect_target_get_model_id(0);
    tbl = D_01B006C0;
    found = 0;
    for (; *tbl != -1; tbl++) {
        if (*tbl == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        v0.v.y = effect_target_get_ground_y(0) - 40.0f;
    } else {
        effect_target_get_pos(0, &v0, 5);
    }

    ang = effect_target_get_yaw(-1);
    ctx = D_01B04A40;
    delay = 0;
    MMI_COPY_VEC_A3(&v1, &v0);
    n = D_01B00824.w0C;
    for (i = 0; i < n; i++) {
        float s;
        u8 *q;
        s32 off;

        s = (op_random_p(0.2f) + 1.0f) * 0.27f;
        particle_mgr_start(mgr, ctx, 0, delay, s, 30, effect_apply_damage_all);
        MMI_COPY_VEC_A3(&ctx->trans, &v1);
        ctx->rot.v.y = ang;
        off = (i << 6) + 0x140000;
        q = p + off;
        effect_sound_seq_init(q, D_01B0DCB0, D_01B006A8);
        ctx->attachment = q;
        ctx++;

        particle_mgr_start(mgr, ctx, 1, delay, s, 0, 0);
        MMI_COPY_VEC_A3(&ctx->trans, &v1);
        ctx->rot.v.y = ang;
        delay += 75;
        ctx++;

        v1.v.x = v0.v.x + op_random(10.0f);
        v1.v.y = v0.v.y - op_random_p(10.0f);
        v1.v.z = v0.v.z + op_random(10.0f);
    }

    d = delay - 75;
    D_01B006D0[0].arg = d;
    effect_motion_seq_init(-1, &D_01B04958, (d > 0) ? &D_01B006D0[0] : &D_01B006D0[1]);

    fade = D_01B04980;
    effect_screen_fade_gray_start(&fade[0], 1.0f, 1.5f, 8, 0);
    effect_screen_fade_gray_start(&fade[1], 1.5f, 1.0f, 16, delay + 5);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
