/* Effect 09634 (Negation): sets up the whole scene. One particle part follows bone 151 of the caster from the start.
 * A second one starts after 70 frames, 120 units away from the caster on the line along which it faces, and applies
 * the hit result to all targets on its frame 130. The effect ends when all particles are done. */
#include "shared/particle/particle_config.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void effect_apply_damage_all(void);
extern u8 g_damage_particle_sound_cmds[];
extern u8 g_caster_bone_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);
extern void boss_attach_bone151_cb(P8PObj *);

/* Brings an angle back between -pi and pi. */
static __inline__ float wrap_angle(float a)
{
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

int boss_negation_alt_scene_init(void) {
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    u8 *q;
    u8 *q2;
    float ang;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ang = effect_target_get_yaw(-1);
    ang = wrap_angle(ang + 1.5707964f);
    ctx = g_caster_particles;
    particle_mgr_start(mgr, ctx, 0, 0.2f, 70, 130, effect_apply_damage_all);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = ang;
    ctx->offset.v.x = 120.0f;
    ctx->trans.v.y -= 30.0f;
    q = p + 0x140000;
    effect_sound_seq_init(q, g_ovl_res, g_damage_particle_sound_cmds);
    ctx->attachment = q;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0.8f, 0, 0, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->on_tick = boss_attach_bone151_cb;
    q2 = p + 0x140040;
    effect_sound_seq_init(q2, g_ovl_res, g_caster_bone_sound_cmds);
    ctx->attachment = q2;
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
