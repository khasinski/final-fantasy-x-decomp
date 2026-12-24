/* Effect 09226 (Sonic Boom): Init of the scene, the only code of its own; everything else is the shared particle,
 * motion and sound code of 09053 and others. It places one particle by the centre of all targets, turned along the
 * line between the caster and that centre, and starts one motion of the caster. The damage to all targets is applied
 * when the particle starts, after 20 frames. */
#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09226 effect initializer (424 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_center_particle[];

extern void particle_mgr_init(void *, void *, void *, int);
extern P8PObj *particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_targets_get_center_pos(void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int sonic_boom_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8PObj *obj;
    float rot[4];
    float pos[4];

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = g_target_center_particle;
    obj = particle_mgr_start(mgr, ctx, 0, 20, 0.12f, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 1);
    effect_targets_get_center_pos(&ctx->trans.v.x);
    p += 0x140000;
    effect_sound_seq_init(p, res, g_sound_cmds);
    ctx->attachment = p;
    effect_target_get_pos(-1, pos, 3);
    vec3_dir_to_pitch_yaw(rot, pos, &ctx->trans.v.x);
    ctx->rot.v.y = rot[1];
    ctx->offset.v.z = 45.0f;
    ctx->trans.v.y = pos[1] - 6.0f;
    obj->scale.v.z *= 0.7f;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
