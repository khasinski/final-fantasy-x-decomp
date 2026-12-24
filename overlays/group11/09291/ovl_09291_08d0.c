/* Effect 09291 (Hundred Thorns, Staccato): Six hit particles strike every target at random points around it, 8 to 11
 * frames apart; each one only plays the hit motion. They start 92 frames after the start of the effect, or 84 for
 * targets farther than 100 units from the caster. The damage of all targets is applied once, when all particles are
 * over. Also used by 09703 (Thrashing). */
#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x40];
} Sub40_09291_08d0;

extern u8 g_work_mem[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern P8Targets g_targets;
extern P8PObj g_hit_particles[][6];
extern u8 particle_apply_hit_motion_only[];
extern Sub40_09291_08d0 g_hit_sound_seqs[][6];
extern u8 g_hit_sound_cmds[];
extern s32 g_damage_applied;
extern P8SoundFollower g_caster_sound_follower;
extern u8 g_caster_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern void effect_motion_particles_damage_on_end_task(P8Task *);

extern double sqrt(double);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_target_get_pos(s32, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, float, s32, void *);
extern s32 effect_target_get_chr_id(s32);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 hundred_thorns_scene_init(void)
{
    float v0[4];
    float v1[4];
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr = &g_particle_mgr;
    s32 i, j;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(-1, v0, 0);
    for (i = 0; i < g_targets.count; i++) {
        s32 delay = 92;

        effect_target_get_pos(i, v1, 0);
        v1[0] -= v0[0];
        v1[2] -= v0[2];
        if ((float)sqrt((double)(v1[0] * v1[0] + v1[2] * v1[2])) > 100.0f) {
            delay = 84;
        }
        for (j = 0; j < 6; j++) {
            P8PObj *ctx = &g_hit_particles[i][j];
            Sub40_09291_08d0 *sub;

            particle_mgr_start(mgr, ctx, 0, delay, 0.3f, 0, particle_apply_hit_motion_only);
            effect_target_get_pos(i, ctx->trans.f, 1);
            ctx->rot.v.x += 0.34906587f;
            ctx->trans.f[0] += op_random(5.0f);
            ctx->trans.f[1] += op_random(5.0f);
            ctx->trans.f[2] += op_random(5.0f);
            ctx->param.chr = effect_target_get_chr_id(i);
            sub = &g_hit_sound_seqs[i][j];
            effect_sound_seq_init(sub, g_effect_oef2_data, g_hit_sound_cmds);
            ctx->attachment = sub;
            delay += 8 + (rand() % 4);
        }
    }

    g_damage_applied = 0;
    effect_sound_follower_start(&g_caster_sound_follower, g_effect_oef2_data, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_damage_on_end_task));
    return 0;
}
