/* Effect 09147 (Demi, underwater; also Nega Burst, Black Hole, Shadow Gem and Mega-Graviton): starts the scene once
 * the battle code lets the effect begin. Two particle parts with one sound list start at the centre of all targets.
 * The damage comes at particle frame 30 and the map is brightened to 1.5 for a while. The version for dry land,
 * 09146, puts the parts above the targets. */
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern P8Fade g_screen_fades[];

int demi_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    float pos[4];

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_get_center_pos(pos);
    ctx = g_particles;
    particle_mgr_start(mgr, ctx, 0, 0.27f, 0, 30, effect_apply_damage_all);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = pos[1];
    ctx->trans.v.z = pos[2];
    p += 0x140000;
    effect_sound_seq_init(p, res, g_sound_cmds);
    ctx->attachment = p;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0.27f, 0, 0, 0);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = pos[1];
    ctx->trans.v.z = pos[2];
    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 1.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 1.5f, 1.0f, 16, 80);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
