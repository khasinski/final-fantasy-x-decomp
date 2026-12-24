#include "p8_motion.h"
#include "p8_particle_setup.h"

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void effect_script_particles_poll(P8Task *);
extern u8 effect_apply_damage_all[];
extern P8Motion g_caster_motion_seq;
extern P8Targets g_targets;
extern P8PObj g_target_particles[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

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
