/* Effect 09538 (Blizzard Fury): sets up the scene. The hits are dealt out to the targets at random and follow each
 * other every 15 frames. Each hit starts one particle effect of random size with its sound at the target and applies
 * the damage 18 frames later. The caster gets its motion here too. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"
#include "shared/sound/hit_sound.h"
#include "shared/battle/resident_api.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void particle_apply_damage(P8PObj *);
extern P8SeqCmd g_hit_sound_cmds[];
extern P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_ovl_info;
extern P8Motion g_caster_motion_seq;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particles[];

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int effect_targets_pick_weighted_hits(signed char *);
extern float effect_target_get_yaw(int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int blizzard_fury_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    signed char order[16];
    int i;
    int delay = 0;
    P8PObj *ctx;
    int d;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_pick_weighted_hits(order);
    ctx = g_hit_particles;
    effect_target_get_yaw(-1);
    for (i = 0; i < g_ovl_info.total; i++) {
        int idx = order[i];
        P8HitSound *hit;
        float scale = op_random_p(0.2f) * 0.2f + 0.2f;
        particle_mgr_start(mgr, ctx, 0, scale, delay, 18, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(idx, &ctx->trans.v.x, 5);
        ctx->param.chr = effect_target_get_chr_id(idx);
        hit = (P8HitSound *)(p + 0x140000) + i;
        effect_sound_seq_init(&hit->sound, g_ovl_res, g_hit_sound_cmds);
        ctx->attachment = &hit->sound;
        ctx++;
    }
    d = delay - 15;
    g_caster_motion_cmds[0].arg = d;
    effect_motion_seq_init(-1, &g_caster_motion_seq, d > 0 ? &g_caster_motion_cmds[0] : &g_caster_motion_cmds[1]);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
