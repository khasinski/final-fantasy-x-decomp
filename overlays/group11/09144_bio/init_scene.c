/* Effect 09144 (Bio; also Poison Fang and Biora): starts the scene once the battle code lets the effect begin. The
 * particles start at the ground below the first target, or at its body if it flies, and the damage comes at particle
 * frame 30. The target is shaded green for a while and the map is dimmed with a green tint. bio_main_task ends the
 * effect when the particles, the map fade and the shading are finished. The underwater version is 09145. */
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"
#include "shared/target/target_shade_pulse.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_target_sound_cmds[];
extern P8Fade g_screen_fades[];
extern TargetShadePulse g_target_shade_pulse;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void bio_main_task(P8Task *);

int bio_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8Fade *fade;
    P8Task *t;
    u8 *q;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    if (effect_target_is_flying(0) == 0) {
        ctx = &g_hit_particles[0];
        particle_mgr_start(mgr, ctx, 0, 0.12f, 0, 30, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v.x, 7);
        ctx->trans.v.y -= 0.5f;
    } else {
        ctx = &g_hit_particles[1];
        particle_mgr_start(mgr, ctx, 1, 0.12f, 0, 30, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v.x, 5);
    }
    q = p + 0x140000;
    effect_sound_seq_init(q, g_ovl_res, g_target_sound_cmds);
    ctx->attachment = q;
    g_target_shade_pulse.shadeR = 0.5f;
    g_target_shade_pulse.shadeG = 1.3f;
    g_target_shade_pulse.shadeB = 0.5f;
    g_target_shade_pulse.shadeFadeFrames = 32;
    g_target_shade_pulse.shadeFadeDelay = 12;
    g_target_shade_pulse.endFadeFrames = 16;
    g_target_shade_pulse.endFadeDelay = 58;
    g_target_shade_pulse.targetIndex = 0;
    effect_target_shade_pulse_start(&g_target_shade_pulse);
    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 1.0f, 0.5f, 8, 0);
    fade[0].end[1] = 0.7f;
    effect_screen_fade_gray_start(&fade[1], 0.5f, 1.0f, 16, 74);
    fade[1].start[1] = 0.7f;
    effect_set_map_color_mod(1);
    t = effect_task_alloc(bio_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
