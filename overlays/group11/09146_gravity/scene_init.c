/* Effect 09146 (Demi; also Nega Burst, Black Hole, Shadow Gem and Mega-Graviton): starts the scene once the battle
 * code lets the effect begin. Two particle parts start above the centre of all targets, 40 units over the ground, but
 * at the body of the first target for three listed models. The damage comes at particle frame 30 and the map is
 * brightened to 1.5 for a while. Two caster models have their own sound list. The underwater version is 09147. */
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_sound_cmds[];
extern u8 g_sound_cmds_alt_caster[];
extern int g_optpos17_target_models[];
extern int g_alt_sound_caster_models[];
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

int demi_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8Fade *fade;
    u8 *q;
    u8 *dat;
    int *tp;
    int id;
    int found;
    float pos[4];
    float y;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_get_center_pos(pos);
    id = effect_target_get_model_id(0);
    found = 0;
    for (tp = g_optpos17_target_models; *tp != -1; tp++) {
        if (*tp == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        y = effect_target_get_ground_y(0) - 40.0f;
    } else {
        effect_target_get_pos(0, pos, 5);
        y = pos[1];
    }
    id = effect_target_get_model_id(-1);
    tp = g_alt_sound_caster_models;
    found = 0;
    for (; *tp != -1; tp++) {
        if (*tp == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        dat = g_sound_cmds;
    } else {
        dat = g_sound_cmds_alt_caster;
    }
    ctx = g_particles;
    particle_mgr_start(mgr, ctx, 0, 0.27f, 0, 30, effect_apply_damage_all);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = y;
    ctx->trans.v.z = pos[2];
    q = p + 0x140000;
    effect_sound_seq_init(q, g_ovl_res, dat);
    ctx->attachment = q;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0.27f, 0, 0, 0);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = y;
    ctx->trans.v.z = pos[2];
    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 1.0f, 1.5f, 8, 0);
    effect_screen_fade_gray_start(&fade[1], 1.5f, 1.0f, 16, 80);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
