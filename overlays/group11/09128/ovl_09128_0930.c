#include "ffx/oef2.h"
#include "p8_effects.h"
/* 09128 unique init function (568 B). */

extern u8 g_heap_base[];
extern u8 *g_ptr_5060;
extern u8 *g_ptr_5440;
extern u8 *g_ptr_5444;
extern P8PppMgr g_work_5068;
extern P8PObj g_obj_50b0;
extern P8PObj g_obj_51e0;
extern Oef2Hdr g_res_data;
extern u8 g_hdr_40[];
extern ScriptSlotCallback g_tbl_428[];
extern ScriptSlotCallback g_tbl_470[];
extern u8 g_tbl_4c0[];
extern P8Fade g_fade_4fe0[];
extern void effect_env_tri_draw_shape1(struct ScriptWork *, int);
extern void effect_env_tri_draw_shape8(struct ScriptWork *, int);
extern void effect_env_tri_particles_task(P8Task *);
extern void effect_apply_damage_all(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int effect_target_is_flying(int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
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

    g_ptr_5440 = s3;
    g_ptr_5444 = s3 + 0x40000;
    g_ptr_5060 = s3 + 0xC0000;
    s2 = &g_work_5068;
    s2->cfg = op_oef2_a_get(&g_res_data, 8, 0);
    particle_mgr_init(s2, g_hdr_40, g_ptr_5440, 0x40000);

    if (effect_target_is_flying(0) == 0) {
        ScriptSlotCallback *tbl;
        s1 = &g_obj_50b0;
        particle_mgr_start(s2, s1, 0, 0, 0x14, effect_apply_damage_all, 0.2f);
        effect_target_get_pos(0, &s1->trans, 7);
        *(s1->trans.f + 1) -= 0.5f;
        tbl = g_tbl_428;
        tbl[10] = effect_env_tri_draw_shape1;
        s1->slotCallbacks = tbl;
    } else {
        ScriptSlotCallback *tbl;
        s1 = &g_obj_51e0;
        particle_mgr_start(s2, s1, 1, 0, 0x14, effect_apply_damage_all, 0.2f);
        effect_target_get_pos(0, &s1->trans, 5);
        tbl = g_tbl_470;
        tbl[13] = effect_env_tri_draw_shape8;
        s1->slotCallbacks = tbl;
    }

    s1->rot.v.y = effect_target_get_yaw(-1);
    s0 = s3 + 0x140000;
    effect_sound_seq_init(s0, &g_res_data, g_tbl_4c0);
    s1->attachment = s0;
    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_fade_4fe0, 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_fade_4fe0[1], 0x10, 0x28, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
