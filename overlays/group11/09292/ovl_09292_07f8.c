#include "p8_motion.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 *g_ovl_ptr_5150;
extern u8 *g_ovl_ptr_5154;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_items[3];
extern P8PObj g_ovl_item3;
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_a5f0[];
extern u8 g_ovl_dat_0388[];
extern P8Motion g_ovl_dat_4c28;
extern const P8MotCmd g_ovl_dat_03b0[];
extern void effect_script_particles_poll(P8Task *);

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_follower_start(void *, void *, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int transform_scene_init(void) {
    u8 *base = g_ovl_buf;
    int delay;
    int i;
    int *p2;
    P8PppMgr *mgr = &g_ovl_mgr;

    g_ovl_ptr_5154 = base + 0x40000;
    g_ovl_ptr_5150 = base;
    mgr->cfg = P8ParticleConfig(g_ovl_dat_a5f0, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5150, 0x40000);

    delay = 10;
    {
        P8PObj *it0 = g_ovl_items;
        /* DEBT(CAST): Advance the translation pointer so EE GCC uses a -12 displacement for yaw. */
        u8 *pd0 = (u8 *)&it0->trans;
        for (i = 0; i < 3; i++) {
            particle_mgr_start(mgr, &it0[i], 0, delay, 0, 0, 0.4f);
            effect_target_get_pos(-1, pd0, 0);
            *(float *)(pd0 - 12) = effect_target_get_yaw(-1);
            if (i == 0) {
                delay += 30;
            } else {
                delay += 15;
            }
            pd0 += sizeof(P8PObj);
        }
    }

    particle_mgr_start(mgr, &g_ovl_item3, 1, 95, 0, 0, 0.5f);
    effect_target_get_pos(-1, g_ovl_item3.trans.f, 0);
    g_ovl_item3.rot.v.y = effect_target_get_yaw(-1);

    p2 = (int *)(base + 0x140000);
    effect_sound_follower_start(p2, g_ovl_dat_a5f0, g_ovl_dat_0388, 1);
    p2[21] = -1;

    effect_motion_seq_init(-1, &g_ovl_dat_4c28, g_ovl_dat_03b0);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
