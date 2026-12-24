/* Effect 09207 (Heavenly Strike): The whole scene. A particle object falls from 150 units above onto the first target
 * in 16 frames. At the impact the damage goes to all targets, with an impact effect, screen shake, white flash,
 * controller vibration and extra particles on the ground if the target does not fly. The init function sets all of
 * this up with delays, and a small task updates the particles until they are finished. */
#include "particle_shake.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

extern u8 g_particle_prop_ops[];
extern u8 g_target_sound_cmds[];
extern u8 g_hit_sound_cmds[];
extern void effect_task_terminate_after_delay(P8Task *);
extern u8 effect_apply_damage_all[];
extern ColorTrack g_hit_flash;
extern ParticleShake g_screen_shake;
extern P8Fade g_screen_fades[];
extern P8SoundFollower g_target_sound_follower;
extern P8PObj g_fall_trail_particles[];
extern float g_fall_end_y;
extern s32 g_vibrate_delay_frames;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_particles[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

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
    u8 *p = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8PObj *ctx;
    P8Vec pos0;
    P8Vec pos1;
    P8Vec *pos1p;
    float rot;
    int i;
    int delay;
    P8Task *t;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    rot = effect_target_get_yaw(0);
    if (effect_target_get_model_id(0) == 0x108C) {
        effect_target_get_pos(0, &pos0, 5);
    } else {
        effect_target_get_pos(0, &pos0, 0);
    }

    ctx = &g_particles[1];
    particle_mgr_start(mgr, ctx, 0.08f, 1, 0, 0, 0);
    copy_vec(&ctx->trans, &pos0);
    ctx->rot.v.y = rot;
    ctx->trans.v.y -= 14.0f;
    g_fall_end_y = ctx->trans.v.y;
    ctx->on_tick = heavenly_strike_fall_cb;
    pos1p = &pos1;
    ctx->trans.v.y -= 150.0f;
    MMI_COPY_VEC_A3(pos1p, &ctx->trans);

    ctx = &g_particles[0];
    particle_mgr_start(mgr, ctx, 0.06f, 0, 16, 0, effect_apply_damage_all);
    copy_vec(&ctx->trans, &pos0);
    ctx->rot.v.y = rot;
    ctx->trans.v.y -= 14.0f;
    {
        u8 *buf = p + 0x140000;
        effect_sound_seq_init(buf, g_effect_oef2_data, g_hit_sound_cmds);
        ctx->attachment = buf;
    }

    if (effect_target_is_flying(0) == 0) {
        ctx = &g_particles[3];
        particle_mgr_start(mgr, ctx, 0.06f, 3, 16, 0, 0);
        copy_vec(&ctx->trans, &pos0);
        ctx->rot.v.y = rot;
        ctx->trans.v.y -= 0.5f;

        ctx = &g_particles[4];
        particle_mgr_start(mgr, ctx, 0.08f, 4, 14, 0, 0);
        copy_vec(&ctx->trans, &pos0);
        ctx->rot.v.y = rot;
        ctx->trans.v.y -= 14.0f;
    }

    pos1.v.y += 75.0f;
    ctx = g_fall_trail_particles;
    delay = 8;
    for (i = 0; i < 3; i++, ctx++) {
        delay += 2;
        pos1.v.y += 18.75f;
        particle_mgr_start(mgr, ctx, 0.08f, 2, delay, 0, 0);
        ctx->rot.v.y = rot;
        copy_vec(&ctx->trans, pos1p);
    }

    g_vibrate_delay_frames = 14;
    effect_screen_shake_start(&g_screen_shake, 12);
    g_screen_shake.curve[0][0] = 1.0f;
    g_screen_shake.curve[0][1] = 1.0f;
    g_screen_shake.curve[0][2] = 0.0f;
    g_screen_shake.curve[1][0] = 4.0f;
    g_screen_shake.curve[1][1] = 4.0f;
    g_screen_shake.curve[1][2] = 0.0f;
    g_screen_shake.delay = 16;
    g_screen_shake.flags |= 3;

    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 16, 55);
    effect_set_map_color_mod(1);

    g_hit_flash.start[2] = 128;
    g_hit_flash.start[1] = 128;
    g_hit_flash.start[0] = 128;
    g_hit_flash.start[3] = 96;
    g_hit_flash.end[0] = 128;
    g_hit_flash.end[1] = 128;
    g_hit_flash.end[2] = 128;
    g_hit_flash.end[3] = 0;
    g_hit_flash.delay = 16;
    g_hit_flash.blend = 72;
    g_hit_flash.fix = 0;
    effect_color_flash_start(&g_hit_flash, 32);

    effect_sound_follower_start(&g_target_sound_follower, g_effect_oef2_data, g_target_sound_cmds, 1);
    g_target_sound_follower.target = 0;
    t = effect_task_alloc(heavenly_strike_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void heavenly_strike_main_task(P8Task *a0)
{
    if (g_vibrate_delay_frames > 0) {
        if (--g_vibrate_delay_frames == 0) {
            effect_vibrate_stream_play(g_effect_oef2_data, 0, 0);
        }
    }
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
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
