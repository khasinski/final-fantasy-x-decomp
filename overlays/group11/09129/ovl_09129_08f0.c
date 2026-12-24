/* Effect 09129 (Blizzara and Antarctic Wind, underwater): sets up the scene. One particle effect appears at the point
 * where the first target is aimed at, and one of its models is drawn with a turning reflection map by
 * vu0_env_tri_draw. Frame 20 deals the damage. The picture darkens to half and brightens again after 40 frames. The
 * land version is 09128. */
#include "ffx/oef2.h"
#include "p8_effects.h"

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
extern void effect_apply_damage_all(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vu0_env_tri_set_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int blizzara_uw_scene_init(void)
{
    u8 *s2 = g_heap_base;
    P8PppMgr *s1;
    P8PObj *s0;

    {
        u8 *p1 = s2 + 0x40000;
        u8 *p2 = s2 + 0xC0000;
        g_particle_heap_buf = s2;
        g_ppp_packet_buf = p1;
        g_env_tri_packet_buf = p2;
    }
    s1 = &g_particle_mgr;
    s1->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(s1, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    s0 = &g_hit_particle;
    particle_mgr_start(s1, s0, 0, 0, 0x14, effect_apply_damage_all, 0.2f);
    effect_target_get_pos(0, &s0->trans, 5);
    s0->rot.v.y = effect_target_get_yaw(-1);

    s2 = s2 + 0x140000;
    effect_sound_seq_init(s2, &g_res_data, g_hit_sound_cmds);
    {
        ScriptSlotCallback *tbl = g_hit_slot_callbacks;
        s0->attachment = s2;
        tbl[15] = blizzara_uw_draw_ice_cb;
        s0->slotCallbacks = tbl;
        vu0_env_tri_set_rot(0.0f, 0.0f);
    }
    effect_screen_fade_gray_start(g_screen_fades, 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0x10, 0x28, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
