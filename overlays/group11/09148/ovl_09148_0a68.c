/* Effect 09148 (Flare; also Shining Gem): starts the scene once the battle code lets the effect begin. One particle
 * part with its sounds starts at the ground below the first target, at the body for three listed models, and at the
 * ground height of the caster for four others. The damage comes at particle frame 30, while the map is dimmed with a
 * red tint. The underwater version is 09149. */
#include "p8_effects.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void effect_apply_damage_all(P8PObj *);
extern u8 g_target_sound_cmds[];
extern int g_optpos17_target_models[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particle[];
extern P8Fade g_screen_fades[];

extern void particle_mgr_init(void *, void *, void *, int);
extern int effect_target_get_model_id(int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_ground_y(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int flare_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8Fade *fade;
    int id;
    int mode = 7;
    int *tbl;
    u8 *q;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    id = effect_target_get_model_id(0);
    for (tbl = g_optpos17_target_models; *tbl != -1; tbl++) {
        if (*tbl == id) {
            mode = 5;
            break;
        }
    }
    ctx = g_hit_particle;
    particle_mgr_start(mgr, ctx, 0, 0.4f, 0, 30, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, mode);
    if (id == 4215 || id == 4440 || id == 4441 || id == 4442) {
        ctx->trans.v.y = effect_target_get_ground_y(-1);
    }
    ctx->trans.v.y -= 0.5f;
    q = p + 0x140000;
    effect_sound_seq_init(q, g_ovl_res, g_target_sound_cmds);
    ctx->attachment = q;
    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 8, 0, 1.0f, 0.33f);
    fade[0].end[0] = 0.45f;
    effect_screen_fade_gray_start(&fade[1], 16, 69, 0.33f, 1.0f);
    fade[1].start[0] = 0.45f;
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
