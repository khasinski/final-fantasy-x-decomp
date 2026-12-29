/* Effect 09233 (Sonic Wave): Init of the scene, the only code of its own; everything else is the shared particle,
 * motion and sound code of 09053 and others. It starts one particle at the caster after 4 frames and one on every
 * target after 19 frames, turned along the line to the caster. The damage is applied when the target particles start.
 * The caster plays three motions in a row. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8Targets g_targets;
extern P8PObj g_target_particles[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;


int sonic_wave_scene_init(void)
{
    float v0[4];
    float v1[4];
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr;
    P8PObj *ctx;
    u8 *q;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = g_caster_particle;
    particle_mgr_start(mgr, ctx, 0, 2.0f, 4, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 1);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.f[1] -= 3.0f;
    ctx->offset.f[2] -= 5.0f;
    q = p + 0x140000;
    effect_sound_seq_init(q, res, g_caster_sound_cmds);
    ctx->attachment = q;
    effect_target_get_pos(-1, v1, 1);

    ctx = g_target_particles;
    for (i = 0; i < g_targets.count; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 1, 1.5f, 0x13, 0, effect_apply_damage_all);
        effect_target_get_pos(i, ctx->trans.f, 1);
        vec3_dir_to_pitch_yaw(v0, ctx->trans.f, v1);
        {
            float *rotY = &ctx->rot.v.y;
            *rotY = v0[1];
        }
    }

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
