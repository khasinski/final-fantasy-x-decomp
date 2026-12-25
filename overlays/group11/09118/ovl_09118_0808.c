/* Effect 09118 (Blizzard): sets up the scene. It starts one particle effect with sound for every hit on every target,
 * each 15 frames after the one before, at the point where the target is aimed at. Frame 18 of each particle effect
 * deals the damage to its target. A task then updates the particles and ends the effect when all are gone. */
#include "p8_particle_setup.h"

extern u8 g_work_mem[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern P8Targets g_targets;
extern P8Dmg g_target_damage[];
extern P8PObj g_hit_particles[];
extern void particle_apply_damage(P8PObj *);
extern u8 g_hit_sound_cmds[];
extern void effect_poll_particles_and_terminate(P8Task *);

extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, float, s32, s32, void *);
extern void effect_target_get_pos(s32, void *, s32);
extern s32 effect_target_get_chr_id(s32);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 blizzard_scene_init(void)
{
    u8 *buf = g_work_mem;
    u8 *p5;
    P8PObj *ctx;
    s32 i, j;
    s32 delay = 0;

    P8PppMgr *m;

    g_ppp_packet_buf = buf + 0x40000;
    g_particle_heap_buf = buf;
    m = &g_particle_mgr;
    m->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(m, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = g_hit_particles;
    p5 = buf + 0x140000;
    for (i = 0; i < g_targets.count; i++) {
        P8Dmg *e = &g_target_damage[i];
        for (j = 0; j < e->amount; j++) {
            particle_mgr_start(m, ctx, 0, 0.2f, delay, 18, particle_apply_damage);
            delay += 15;
            effect_target_get_pos(i, ctx->trans.f, 5);
            ctx->param.chr = effect_target_get_chr_id(i);
            effect_sound_seq_init(p5, g_effect_oef2_data, g_hit_sound_cmds);
            ctx->attachment = p5;
            ctx++;
            p5 += 64;
        }
    }

    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
