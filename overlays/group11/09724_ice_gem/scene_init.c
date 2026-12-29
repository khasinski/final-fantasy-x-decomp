/* Effect 09724 (Icefall, Winter Storm, Krysta, Ice Gem): Init of the scene. It starts one particle with sound per
 * hit, 45 frames apart, on the target of that hit; the particle deals the damage itself. A target on the ground gets
 * a second particle on the ground, a flying one a different particle. The scene turns dark and bluish until the last
 * hit. The main task updates the particles every frame and then ends the effect. */
#include "shared/particle/particle_config.h"
#include "shared/sound/hit_sound.h"

#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "families/elemental_magic/triangle_state.h"
extern u8 g_ovl_buf[];
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_ground_ice_slot_callbacks[];
extern ScriptSlotCallback g_flying_hit_slot_callbacks[];
extern P8SeqCmd g_hit_sound_cmds[];
extern P8Targets g_targets;
extern void particle_apply_damage(P8PObj *);
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particles[];
extern void *g_particle_heap_buf;

extern void icefall_main_task(P8Task *);
extern void effect_env_tri_draw_shape1_rot094(struct ScriptWork *, int);
extern void effect_env_tri_draw_shape8_rot0(struct ScriptWork *, int);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_ground_y(int);
extern int effect_target_is_flying(int);
extern int effect_targets_pick_weighted_hits(s8 *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int icefall_scene_init(void)
{
    float pos[4];
    signed char ids[16];
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;
    int delay;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_env_tri_packet_buf = p + 0x120000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(&g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_pick_weighted_hits(ids);
    ctx = g_hit_particles;
    effect_target_get_yaw(-1);

    g_ground_ice_slot_callbacks[30] = effect_env_tri_draw_shape1_rot094;
    g_flying_hit_slot_callbacks[30] = effect_env_tri_draw_shape8_rot0;

    delay = 0;
    for (i = 0; i < g_targets.total; i++, delay += 45) {
        int id = ids[i];
        float ang = op_random(3.1415927410125732f);
        float scale = op_random_p(0.2f) + 1.0f;

        effect_target_get_pos(id, pos, 5);
        if (effect_target_is_flying(id) == 0) {
            P8HitSound *hit;

            particle_mgr_start(mgr, ctx, 1, scale * 0.4f, delay, 18, particle_apply_damage);
            copy_vec(ctx->trans.f, pos);
            ctx->rot.v.y = ang;
            ctx->param.chr = effect_target_get_chr_id(id);
            hit = (P8HitSound *)(p + 0x200000) + i;
            effect_sound_seq_init(&hit->sound, &g_ovl_res, g_hit_sound_cmds);
            ctx->attachment = &hit->sound;

            ctx++;
            particle_mgr_start(mgr, ctx, 0, scale * 0.3f, delay + 20, 0, 0);
            copy_vec(ctx->trans.f, pos);
            ctx->trans.f[1] = effect_target_get_ground_y(id) - 0.5f;
            ctx->rot.v.y = ang;
            ctx->slotCallbacks = g_ground_ice_slot_callbacks;
            ctx++;
        } else {
            P8HitSound *hit;

            particle_mgr_start(mgr, ctx, 2, scale * 0.3f, delay, 18, particle_apply_damage);
            copy_vec(ctx->trans.f, pos);
            ctx->rot.v.y = ang;
            ctx->param.chr = effect_target_get_chr_id(id);
            hit = (P8HitSound *)(p + 0x200000) + i;
            effect_sound_seq_init(&hit->sound, &g_ovl_res, g_hit_sound_cmds);
            ctx->attachment = &hit->sound;
            ctx->slotCallbacks = g_flying_hit_slot_callbacks;
            ctx++;
        }
    }

    g_env_tri_rot_y = 0.0f;
    fade = g_screen_fades;
    effect_screen_fade_gray_start(fade, 1.0f, 0.33f, 8, 0);
    fade->end[2] = 0.45f;
    fade++;
    effect_screen_fade_gray_start(fade, 0.33f, 1.0f, 16, delay + 40);
    fade->start[2] = 0.45f;

    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(icefall_main_task));
    return 0;
}
