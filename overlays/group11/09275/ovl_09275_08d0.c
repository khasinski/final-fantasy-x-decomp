/* Effect 09275 (Soft): start function of the item effect. It plays one particle part with its sounds at the first
 * target and applies the result of the item on frame 20. The particles stand at another point of the body for a party
 * member than for a monster. The effect ends when they are finished. */
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_target_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particle;

extern void particle_mgr_init(void *, void *, void *, int);
extern int effect_target_is_party(int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int soft_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    u8 *p2;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    if (effect_target_is_party(0) == 1) {
        ctx = &g_target_particle;
        particle_mgr_start(mgr, ctx, 0, 0, 20, effect_apply_damage_all, 0.06f);
        effect_target_get_pos(0, &ctx->trans.v.x, 1);
        ctx->trans.v.y -= 2.0f;
    } else {
        ctx = &g_target_particle;
        particle_mgr_start(mgr, ctx, 0, 0, 20, effect_apply_damage_all, 0.06f);
        effect_target_get_pos(0, &ctx->trans.v.x, 4);
    }
    ctx->rot.v.x = -0.2617994f;
    ctx->rot.v.y = effect_target_get_yaw(0);
    p2 = p + 0x140000;
    effect_sound_seq_init(p2, g_ovl_res, g_target_sound_cmds);
    ctx->attachment = p2;
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
