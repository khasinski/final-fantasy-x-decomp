#include "ffx/oef2.h"
#include "p8_effects.h"
/* 09137 unique init function (448 B). */

extern u8 g_heap_base[];
extern u8 *g_ptr_4ff0;
extern u8 *g_ptr_5170;
extern u8 *g_ptr_5174;
extern P8PppMgr g_work_4ff8;
extern P8PObj g_obj_5040;
extern Oef2Hdr g_res_data;
extern u8 g_hdr_40[];
extern ScriptSlotCallback g_tbl_478[];
extern u8 g_tbl_540[];
extern P8Fade g_fade_4f70[];
extern void effect_env_tri_particles_task_slow(P8Task *);
extern void blizzaga_uw_draw_ice_cb(struct ScriptWork *, int);
extern void effect_apply_damage_all(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vu0_env_tri_set_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int blizzaga_uw_scene_init(void)
{
    u8 *s0 = g_heap_base;
    P8PppMgr *s2;
    P8PObj *s1;

    g_ptr_5170 = s0;
    g_ptr_5174 = s0 + 0x40000;
    g_ptr_4ff0 = s0 + 0xC0000;
    s2 = &g_work_4ff8;
    s2->cfg = op_oef2_a_get(&g_res_data, 8, 0);
    particle_mgr_init(s2, g_hdr_40, g_ptr_5170, 0x40000);

    s1 = &g_obj_5040;
    particle_mgr_start(s2, s1, 0, 0, 0x12, effect_apply_damage_all, 0.3f);
    effect_target_get_pos(0, &s1->trans, 5);

    s0 = s0 + 0x140000;
    effect_sound_seq_init(s0, &g_res_data, g_tbl_540);
    {
        ScriptSlotCallback *tbl = g_tbl_478;
        s1->attachment = s0;
        tbl[30] = blizzaga_uw_draw_ice_cb;
        s1->slotCallbacks = tbl;
        vu0_env_tri_set_rot(0.0f, 0.0f);
    }
    effect_screen_fade_gray_start(g_fade_4f70, 8, 0, 1.0f, 0.33f);
    g_fade_4f70[0].end[2] = 0.45f;
    effect_screen_fade_gray_start(&g_fade_4f70[1], 0x10, 0x46, 0.33f, 1.0f);
    g_fade_4f70[1].start[2] = 0.45f;
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task_slow));
    return 0;
}
