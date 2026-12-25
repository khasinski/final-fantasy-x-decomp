/* Effect 09145 (Bio, underwater; also Poison Fang and Biora): starts the scene once the battle code lets the effect
 * begin. One particle part with its sounds starts at the first target, and the damage comes at particle frame 30. The
 * target is shaded green for a while and the map is dimmed with a green tint. bio_uw_main_task ends the effect when
 * the particles and the shading are finished. The version for dry land is 09144. */
#include "p8_effects.h"
#include "p8_particle_setup.h"

typedef struct {
    float r0, g0, b0;
    float r1, g1, b1;
    int t0, d0, t1, d1, id, d2;
    unsigned short flags;
} OvlColorFade_09145_0828;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_target_sound_cmds[];
extern void effect_apply_damage_all(P8PObj *);
extern P8Fade g_screen_fades[];
extern OvlColorFade_09145_0828 g_target_shade_pulse;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_target_shade_pulse_start(void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void bio_uw_main_task(P8Task *);

int bio_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;
    P8Task *t;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_hit_particle;
    particle_mgr_start(mgr, ctx, 0, 0.12f, 0, 30, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 5);
    p += 0x140000;
    effect_sound_seq_init(p, res, g_target_sound_cmds);
    ctx->attachment = p;
    g_target_shade_pulse.r0 = 0.5f;
    g_target_shade_pulse.g0 = 1.3f;
    g_target_shade_pulse.b0 = 0.5f;
    g_target_shade_pulse.t0 = 32;
    g_target_shade_pulse.d0 = 12;
    g_target_shade_pulse.t1 = 16;
    g_target_shade_pulse.d1 = 58;
    g_target_shade_pulse.id = 0;
    effect_target_shade_pulse_start(&g_target_shade_pulse);
    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 8, 0, 1.0f, 0.5f);
    fade[0].end[1] = 0.7f;
    effect_screen_fade_gray_start(&fade[1], 16, 74, 0.5f, 1.0f);
    fade[1].start[1] = 0.7f;
    effect_set_map_color_mod(1);
    t = effect_task_alloc(bio_uw_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
