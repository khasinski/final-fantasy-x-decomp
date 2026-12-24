/* Effect 09128 (Blizzara, Antarctic Wind, Multi-Blizzara): sets up the scene. A ground target and a flying target get
 * different particle effects, and each has one model that is drawn with a turning reflection map by vu0_env_tri_draw.
 * Frame 20 deals the damage. The picture darkens to half and brightens again after 40 frames. The underwater version
 * is 09129. */
#include "ffx/oef2.h"
#include "p8_effects.h"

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
extern void effect_apply_damage_all(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int effect_target_is_flying(int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vu0_env_tri_set_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int blizzara_scene_init(void)
{
    u8 *s3 = g_heap_base;
    P8PppMgr *s2;
    P8PObj *s1;
    u8 *s0;

    g_particle_heap_buf = s3;
    g_ppp_packet_buf = s3 + 0x40000;
    g_env_tri_packet_buf = s3 + 0xC0000;
    s2 = &g_particle_mgr;
    s2->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(s2, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    if (effect_target_is_flying(0) == 0) {
        ScriptSlotCallback *tbl;
        s1 = &g_ground_hit_particle;
        particle_mgr_start(s2, s1, 0, 0.2f, 0, 0x14, effect_apply_damage_all);
        effect_target_get_pos(0, &s1->trans, 7);
        *(s1->trans.f + 1) -= 0.5f;
        tbl = g_ground_hit_slot_callbacks;
        tbl[10] = effect_env_tri_draw_shape1;
        s1->slotCallbacks = tbl;
    } else {
        ScriptSlotCallback *tbl;
        s1 = &g_flying_hit_particle;
        particle_mgr_start(s2, s1, 1, 0.2f, 0, 0x14, effect_apply_damage_all);
        effect_target_get_pos(0, &s1->trans, 5);
        tbl = g_flying_hit_slot_callbacks;
        tbl[13] = effect_env_tri_draw_shape8;
        s1->slotCallbacks = tbl;
    }

    s1->rot.v.y = effect_target_get_yaw(-1);
    s0 = s3 + 0x140000;
    effect_sound_seq_init(s0, &g_res_data, g_hit_sound_cmds);
    s1->attachment = s0;
    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_screen_fades, 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0x10, 0x28, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
