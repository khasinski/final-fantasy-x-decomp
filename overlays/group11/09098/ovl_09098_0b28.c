/* Effect 09098 (Entrust): starts particle part 0 at the caster and, 20 frames later, part 1 at the target, both 12
 * units above the character's position. The sound belongs to the first part. The effect ends when both parts are
 * finished. */
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int entrust_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x60000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x60000);
    ctx = g_particles;
    particle_mgr_start(mgr, ctx, 0, 0, 0.05f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->trans.v.y -= 12.0f;
    p += 0x160000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->attachment = p;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 20, 0.05f, 0, 0);
    effect_target_get_pos(0, &ctx->trans.v.x, 0);
    ctx->trans.v.y -= 12.0f;
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
