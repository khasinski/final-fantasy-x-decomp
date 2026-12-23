#include "ffx/oef2.h"
#include "p8_hit_effect.h"
#include "ovl_resident.h"
/* 09663 unique init function (596 B). */

extern u8 g_heap_base[];
extern u8 *g_ptr_4fb0;
extern u8 *g_ptr_6300;
extern u8 *g_ptr_6304;
extern P8PppMgr g_work_4fb8;
extern P8PObj g_obj_5000[16];
extern Oef2Hdr g_res_data;
extern u8 g_hdr_40[];
extern ScriptSlotCallback g_tbl_428[];
extern P8SeqCmd g_tbl_480[];
extern P8Targets g_tbl_4d0;
extern P8Fade g_fade_4f30[2];
extern void blizzara_uw_draw_ice_cb(struct ScriptWork *, int);
extern void effect_env_tri_particles_task(P8Task *);
extern void particle_apply_damage(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int effect_targets_pick_weighted_hits(s8 *);
extern float effect_target_get_yaw(int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern void vu0_env_tri_set_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int snow_flurry_uw_scene_init(void)
{
    s8 order[16];
    u8 *heap = g_heap_base;
    P8PppMgr *mgr;
    P8PObj *obj;
    int i;
    int delay = 0;
    float heading;

    g_ptr_6300 = heap;
    g_ptr_6304 = heap + 0x40000;
    g_ptr_4fb0 = heap + 0x140000;
    mgr = &g_work_4fb8;
    mgr->cfg = op_oef2_a_get(&g_res_data, 8, 0);
    particle_mgr_init(mgr, g_hdr_40, g_ptr_6300, 0x40000);
    effect_targets_pick_weighted_hits(order);
    obj = g_obj_5000;
    heading = effect_target_get_yaw(-1);
    g_tbl_428[15] = blizzara_uw_draw_ice_cb;

    for (i = 0; i < g_tbl_4d0.total; i++) {
        int slot = order[i];
        float scale = op_random_p(0.2f) * 0.2f + 0.2f;
        P8HitSound *hit;

        particle_mgr_start(mgr, obj, 0, delay, 0x14, particle_apply_damage, scale);
        delay += 0x14;
        effect_target_get_pos(slot, obj->trans.f, 5);
        obj->rot.v.y = heading;
        obj->param.chr = effect_target_get_chr_id(slot);
        hit = (P8HitSound *)(heap + 0x1C0000) + i;
        effect_sound_seq_init(&hit->sound, &g_res_data, g_tbl_480);
        obj->attachment = &hit->sound;
        obj->slotCallbacks = g_tbl_428;
        obj++;
    }

    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_fade_4f30, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_fade_4f30[1], 0.5f, 1.0f, 0x10, delay + 0x14);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
