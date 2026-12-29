/* Effect 09129 (Blizzara and Antarctic Wind, underwater): sets up the scene. One particle effect appears at the point
 * where the first target is aimed at, and one of its models is drawn with a turning reflection map by
 * vu0_env_tri_draw. Frame 20 deals the damage. The picture darkens to half and brightens again after 40 frames. The
 * land version is 09128. */
#include "ffx/oef2.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_api.h"

extern u8 g_heap_base[];
extern u8 *g_env_tri_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_hit_particle;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_hit_slot_callbacks[];
extern u8 g_hit_sound_cmds[];
extern P8Fade g_screen_fades[];
extern void effect_env_tri_particles_task(P8Task *);
extern void blizzara_uw_draw_ice_cb(struct ScriptWork *, int);

extern void vu0_env_tri_set_rot(float, float);

int blizzara_uw_scene_init(void)
{
    u8 *s2 = g_heap_base;
    P8PppMgr *particles;
    P8PObj *particle;

    {
        u8 *p1 = s2 + 0x40000;
        u8 *p2 = s2 + 0xC0000;
        g_particle_heap_buf = s2;
        g_ppp_packet_buf = p1;
        g_env_tri_packet_buf = p2;
    }
    particles = &g_particle_mgr;
    particles->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    particle = &g_hit_particle;
    particle_mgr_start(particles, particle, 0, 0.2f, 0, 0x14, effect_apply_damage_all);
    effect_target_get_pos(0, &particle->trans, 5);
    particle->rot.v.y = effect_target_get_yaw(-1);

    s2 = s2 + 0x140000;
    effect_sound_seq_init(s2, &g_res_data, g_hit_sound_cmds);
    {
        ScriptSlotCallback *tbl = g_hit_slot_callbacks;
        particle->attachment = s2;
        tbl[15] = blizzara_uw_draw_ice_cb;
        particle->slotCallbacks = tbl;
        vu0_env_tri_set_rot(0.0f, 0.0f);
    }
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 0x10, 0x28);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
