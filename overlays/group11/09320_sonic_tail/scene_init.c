/* Effect 09320 (Sonic Tail, Space-Time Vorpal): an attack on several targets at once. A particle stays on bone 0x77
 * of the caster from frame 22, and at frame 46 a second one starts at every target, turned by the direction from the
 * caster, and applies the damage to all targets. Meanwhile 64 horizontal strips of the screen picture per frame, with
 * random place, height and stretch, are drawn over the screen, tinted and faded in and out. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"
#include "strip_fade.h"

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern P8Motion g_caster_motion_seq;
extern P8PObj g_target_particles[];
extern StripFadeState g_strip_fade;
extern int g_finish_allowed;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void sonic_tail_attach_bone77_cb(P8PObj *);
extern void sonic_tail_strip_fade_task(P8Task *);

int sonic_tail_scene_init(void)
{
    float vec[4];
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr;
    P8PObj *ctx;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_caster_particle;
    particle_mgr_start(mgr, ctx, 1, 0.15f, 0x16, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->on_tick = sonic_tail_attach_bone77_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->attachment = p;

    ctx = g_target_particles;
    for (i = 0; i < g_targets.count; i++, ctx++) {
        float *rotY = &ctx->rot.v.y;
        particle_mgr_start(mgr, ctx, 0, 0.1f, 0x2E, 0, effect_apply_damage_all);
        effect_target_get_pos(i, ctx->trans.f, 1);
        vec3_dir_to_pitch_yaw(vec, ctx->trans.f, g_caster_particle.trans.f);
        *rotY = vec[1];
    }

    g_strip_fade.delay = 0x16;
    g_strip_fade.timer = 0x18;
    g_strip_fade.state = 0;
    g_finish_allowed = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(sonic_tail_strip_fade_task));
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_done_task));
    return 0;
}
