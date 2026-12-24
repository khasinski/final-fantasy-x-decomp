/* Effect 09241: makes a character of the event map reappear. This start function hides the caster, plays one particle
 * part at its feet and shows the caster again on frame 150 of the particles. The characters come from the actors
 * bound by the event script, not from battle. It deals no damage, and no command record names this effect. */
#include "p8_particle_setup.h"

extern u8 g_particle_prop_ops[];
extern P8Targets g_targets;
extern void effect_poll_particles_and_terminate(P8Task *);
extern u8 reappear_show_caster_cb[];
extern s32 g_effect_id;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

void effect_targets_init_field(s32 a0);
void particle_mgr_init(P8PppMgr *sys, void *a1, void *a2, u32 a3);
void particle_mgr_start(P8PppMgr *sys, P8PObj *obj, s32 a2, s32 a3, float f0, s32 t0, void *t1);
void effect_target_get_pos(s32 a0, float *pos, s32 a2);
float effect_target_get_yaw(s32 a0);
void effect_target_set_visible(s32 a0, s32 a1);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

s32 reappear_scene_init(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    P8PObj *ctx;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_targets.chr = 0x14;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_caster_particle;
    particle_mgr_start(mgr, ctx, 0, 0, 0.04f, 0x96, reappear_show_caster_cb);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.f[1] -= 0.5f;
    effect_target_set_visible(-1, 0);

    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
