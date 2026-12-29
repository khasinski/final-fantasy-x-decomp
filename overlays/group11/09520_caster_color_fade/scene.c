/* Effect 09520: init and main task of a scene without a battle command. It works on the caster only: four particles
 * start at its position after 0, 30, 150 and 300 frames, the map gets darker, and during the first 120 frames
 * hsv_fade.c shifts hue, saturation and brightness of its textures. The caster plays two motions. No damage is
 * applied. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"

extern u8 g_particle_prop_ops[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern void effect_task_terminate_after_delay(P8Task *);
extern s32 g_effect_id;
extern P8Motion g_caster_motion_seq;
extern P8Fade g_screen_fades[];
extern u8 *g_caster_hsv_palette;
extern s32 g_hsv_fade_frames_left;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particles[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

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
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern int particle_mgr_update(void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

extern void sin_death_hsv_fade_task(P8Task *);
void sin_death_main_task(P8Task *task);

int sin_death_scene_init(void)
{
    u8 *p = g_work_mem;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    Vec4 pos;
    float yaw;
    void *chr;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_caster_hsv_palette = p + 0x140000;
    g_targets.chr = 20;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    res = g_effect_oef2_data;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_target_get_pos(-1, &pos, 0);
    yaw = effect_target_get_yaw(-1);

    ctx = &g_caster_particles[2];
    particle_mgr_start(mgr, ctx, 2, 0.4f, 0, 0, 0);
    MMI_COPY_VEC_A3(&ctx->trans, &pos);
    ctx->rot.v.y = yaw;
    ctx->offset.v.z = -14.0f;

    ctx = &g_caster_particles[0];
    particle_mgr_start(mgr, ctx, 0, 0.4f, 30, 0, 0);
    MMI_COPY_VEC_A3(&ctx->trans, &pos);
    ctx->rot.v.y = yaw;

    ctx = &g_caster_particles[3];
    particle_mgr_start(mgr, ctx, 3, 1.5f, 150, 0, 0);
    MMI_COPY_VEC_A3(&ctx->trans, &pos);
    ctx->rot.v.y = yaw;
    ctx->trans.v.y += 40.0f;

    ctx = &g_caster_particles[1];
    particle_mgr_start(mgr, ctx, 1, 0.6f, 300, 0, 0);
    MMI_COPY_VEC_A3(&ctx->trans, &pos);
    ctx->rot.v.y = yaw;

    chr = effect_target_get_handle(-1);
    Ch_ClutCreate(chr);
    op_chara_hsv_make(chr, g_caster_hsv_palette);

    g_hsv_fade_frames_left = 120;
    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.5f, 60, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 30, 450);
    effect_set_map_color_mod(1);
    effect_target_bindeff_off(-1);
    effect_se_play(res, 0, 64, 256);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(sin_death_hsv_fade_task));
    effect_task_enqueue(effect_task_alloc(sin_death_main_task));
    return 0;
}

void sin_death_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && r == 1) {
        Ch_ClutDispose(effect_target_get_handle(-1));
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
