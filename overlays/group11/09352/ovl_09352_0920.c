/* Effect 09352: makes the caster disappear. It plays motion 0x98 of the caster, starts one particle part with sound
 * at its position after 27 frames and hides it after 45 frames. The task that counts down, hides the caster and ends
 * the effect is shared with 09210, whose init differs only in timing and size. No command record names this effect. */
#include "p8_motion.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern int g_caster_hide_timer;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particle[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_hide_caster_task(P8Task *);

int hide_caster_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = g_caster_particle;
    particle_mgr_start(mgr, ctx, 0, 27, 0.15f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->trans.v.y -= 0.5f;
    ctx->rot.v.y = effect_target_get_yaw(-1);
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->attachment = p;
    g_caster_hide_timer = 45;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_hide_caster_task));
    return 0;
}
