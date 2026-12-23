#include "particle_shake.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

extern u8 D_01B00040[];
extern u8 D_01B00568[];
extern u8 D_01B00580[];
extern void effect_task_terminate_after_delay(P8Task *);
extern u8 effect_apply_damage_all[];
extern ColorTrack D_01B05780;
extern ParticleShake D_01B05820;
extern P8Fade D_01B05850[];
extern P8SoundFollower D_01B058D0;
extern P8PObj D_01B05930[];
extern float D_01B05CC0;
extern s32 D_01B05CC4;
extern P8PppMgr D_01B05CC8;
extern P8PObj D_01B05D10[];
extern u8 *D_01B06300;
extern u8 *D_01B06304;
extern u8 D_01B0C030[];
extern u8 D_01BC9940[];

extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern int effect_target_get_model_id(int);
extern int effect_target_is_flying(int);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_vibrate_stream_play(void *, int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern int particle_mgr_start(void *, void *, float, int, int, int, void *);
extern int particle_mgr_update(void *, void *);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

void heavenly_strike_main_task(P8Task *a0);
void heavenly_strike_fall_cb(P8PObj *a0);

static inline void copy_vec(P8Vec *dst, P8Vec *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int heavenly_strike_scene_init(void)
{
    u8 *p = D_01BC9940;
    P8PppMgr *mgr = &D_01B05CC8;
    P8PObj *ctx;
    P8Vec pos0;
    P8Vec pos1;
    P8Vec *pos1p;
    float rot;
    int i;
    int delay;
    P8Task *t;

    D_01B06304 = p + 0x40000;
    D_01B06300 = p;
    mgr->cfg = P8ParticleConfig(D_01B0C030, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B06300, 0x40000);
    rot = effect_target_get_yaw(0);
    if (effect_target_get_model_id(0) == 0x108C) {
        effect_target_get_pos(0, &pos0, 5);
    } else {
        effect_target_get_pos(0, &pos0, 0);
    }

    ctx = &D_01B05D10[1];
    particle_mgr_start(mgr, ctx, 0.08f, 1, 0, 0, 0);
    copy_vec(&ctx->trans, &pos0);
    ctx->rot.v.y = rot;
    ctx->trans.v.y -= 14.0f;
    D_01B05CC0 = ctx->trans.v.y;
    ctx->on_tick = heavenly_strike_fall_cb;
    pos1p = &pos1;
    ctx->trans.v.y -= 150.0f;
    MMI_COPY_VEC_A3(pos1p, &ctx->trans);

    ctx = &D_01B05D10[0];
    particle_mgr_start(mgr, ctx, 0.06f, 0, 16, 0, effect_apply_damage_all);
    copy_vec(&ctx->trans, &pos0);
    ctx->rot.v.y = rot;
    ctx->trans.v.y -= 14.0f;
    {
        u8 *buf = p + 0x140000;
        effect_sound_seq_init(buf, D_01B0C030, D_01B00580);
        ctx->attachment = buf;
    }

    if (effect_target_is_flying(0) == 0) {
        ctx = &D_01B05D10[3];
        particle_mgr_start(mgr, ctx, 0.06f, 3, 16, 0, 0);
        copy_vec(&ctx->trans, &pos0);
        ctx->rot.v.y = rot;
        ctx->trans.v.y -= 0.5f;

        ctx = &D_01B05D10[4];
        particle_mgr_start(mgr, ctx, 0.08f, 4, 14, 0, 0);
        copy_vec(&ctx->trans, &pos0);
        ctx->rot.v.y = rot;
        ctx->trans.v.y -= 14.0f;
    }

    pos1.v.y += 75.0f;
    ctx = D_01B05930;
    delay = 8;
    for (i = 0; i < 3; i++, ctx++) {
        delay += 2;
        pos1.v.y += 18.75f;
        particle_mgr_start(mgr, ctx, 0.08f, 2, delay, 0, 0);
        ctx->rot.v.y = rot;
        copy_vec(&ctx->trans, pos1p);
    }

    D_01B05CC4 = 14;
    effect_screen_shake_start(&D_01B05820, 12);
    D_01B05820.curve[0][0] = 1.0f;
    D_01B05820.curve[0][1] = 1.0f;
    D_01B05820.curve[0][2] = 0.0f;
    D_01B05820.curve[1][0] = 4.0f;
    D_01B05820.curve[1][1] = 4.0f;
    D_01B05820.curve[1][2] = 0.0f;
    D_01B05820.delay = 16;
    D_01B05820.flags |= 3;

    effect_screen_fade_gray_start(&D_01B05850[0], 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&D_01B05850[1], 0.5f, 1.0f, 16, 55);
    effect_set_map_color_mod(1);

    D_01B05780.start[2] = 128;
    D_01B05780.start[1] = 128;
    D_01B05780.start[0] = 128;
    D_01B05780.start[3] = 96;
    D_01B05780.end[0] = 128;
    D_01B05780.end[1] = 128;
    D_01B05780.end[2] = 128;
    D_01B05780.end[3] = 0;
    D_01B05780.delay = 16;
    D_01B05780.blend = 72;
    D_01B05780.fix = 0;
    effect_color_flash_start(&D_01B05780, 32);

    effect_sound_follower_start(&D_01B058D0, D_01B0C030, D_01B00568, 1);
    D_01B058D0.target = 0;
    t = effect_task_alloc(heavenly_strike_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void heavenly_strike_main_task(P8Task *a0)
{
    if (D_01B05CC4 > 0) {
        if (--D_01B05CC4 == 0) {
            effect_vibrate_stream_play(D_01B0C030, 0, 0);
        }
    }
    if (particle_mgr_update(&D_01B05CC8, D_01B06304) == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void heavenly_strike_fall_cb(P8PObj *a0)
{
    if (a0->frame < 16) {
        a0->trans.v.y += 9.375f;
    } else if (a0->frame < 18) {
        float d = (float)a0->frame / 18.0f;
        a0->trans.v.y += d + d;
    } else {
        a0->on_tick = 0;
    }
}
