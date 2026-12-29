/* Effect 09128 (Blizzara, Antarctic Wind, Multi-Blizzara): sets up the scene. A ground target and a flying target get
 * different particle effects, and each has one model that is drawn with a turning reflection map by vu0_env_tri_draw.
 * Frame 20 deals the damage. The picture darkens to half and brightens again after 40 frames. The underwater version
 * is 09129. */
#include "ffx/oef2.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_api.h"

extern u8 g_heap_base[];
extern u8 *g_env_tri_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_ground_hit_particle;
extern P8PObj g_flying_hit_particle;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_ground_hit_slot_callbacks[];
extern ScriptSlotCallback g_flying_hit_slot_callbacks[];
extern u8 g_hit_sound_cmds[];
extern P8Fade g_screen_fades[];
extern void effect_env_tri_draw_shape1(struct ScriptWork *, int);
extern void effect_env_tri_draw_shape8(struct ScriptWork *, int);
extern void effect_env_tri_particles_task(P8Task *);

extern void vu0_env_tri_set_rot(float, float);

int blizzara_scene_init(void)
{
    u8 *s3 = g_heap_base;
    P8PppMgr *particles;
    P8PObj *particle;
    u8 *s0;

    g_particle_heap_buf = s3;
    g_ppp_packet_buf = s3 + 0x40000;
    g_env_tri_packet_buf = s3 + 0xC0000;
    particles = &g_particle_mgr;
    particles->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    if (effect_target_is_flying(0) == 0) {
        ScriptSlotCallback *tbl;
        particle = &g_ground_hit_particle;
        particle_mgr_start(particles, particle, 0, 0.2f, 0, 0x14, effect_apply_damage_all);
        effect_target_get_pos(0, &particle->trans, 7);
        *(particle->trans.f + 1) -= 0.5f;
        tbl = g_ground_hit_slot_callbacks;
        tbl[10] = effect_env_tri_draw_shape1;
        particle->slotCallbacks = tbl;
    } else {
        ScriptSlotCallback *tbl;
        particle = &g_flying_hit_particle;
        particle_mgr_start(particles, particle, 1, 0.2f, 0, 0x14, effect_apply_damage_all);
        effect_target_get_pos(0, &particle->trans, 5);
        tbl = g_flying_hit_slot_callbacks;
        tbl[13] = effect_env_tri_draw_shape8;
        particle->slotCallbacks = tbl;
    }

    particle->rot.v.y = effect_target_get_yaw(-1);
    s0 = s3 + 0x140000;
    effect_sound_seq_init(s0, &g_res_data, g_hit_sound_cmds);
    particle->attachment = s0;
    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 0x10, 0x28);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
