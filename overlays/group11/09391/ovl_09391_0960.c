#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "externs.h"
/* Shared 09391/09535 effect init (564 B). */

typedef struct {
    u8 pad00[0x518];
    int w518;
    int w51C;
    int w520;
    u8 pad524[0x0C];
} OvlWork_09391_0960;

typedef struct {
    u8 pad00[0x14];
    void *w14;
    unsigned char b18;
} OvlTaskObj_09391_0960;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern P8MotCmd g_ovl_dat_04e0[];
extern P8Motion g_ovl_6438;
extern u8 g_ovl_6460[];
extern void *g_ovl_ptr_64e0;
extern P8PppMgr g_ovl_mgr;
extern void *g_ovl_ptr_6528;

extern u8 *MsGetTargetRandomList2(int, int *);
extern void shape_draw_work_reset_packet(void);
extern void effect_motion_particles_anim_wait_task(void);
extern int effect_targets_find_chr_index(int);
extern void drain_beam_flight_task(void);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern OvlTaskObj_09391_0960 *effect_task_alloc(void *);
extern void effect_task_enqueue(OvlTaskObj_09391_0960 *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void animated_particle_pool_init(void *, int);

int drain_fury_scene_init(void)
{
    int count;
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    u8 *list;
    OvlWork_09391_0960 *work;
    OvlTaskObj_09391_0960 *t;
    int i;
    int delay;

    g_ovl_ptr_6528 = p;
    g_ovl_ptr_652c = p + 0x40000;
    g_ovl_ptr_64e0 = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6528, 0x40000);

    list = MsGetTargetRandomList2(g_ovl_6430, &count);
    work = (OvlWork_09391_0960 *)(p + 0x190000);
    delay = 1;
    for (i = 0; i < count; i++, work++) {
        work->w518 = effect_targets_find_chr_index(list[i]);
        work->w51C = 12;
        work->w520 = delay;
        delay += 25;
        t = effect_task_alloc((void *)drain_beam_flight_task);
        t->w14 = work;
        effect_task_enqueue(t);
    }

    {
        int d = delay - 25;
        g_ovl_dat_04e0[0].arg = d;
        effect_motion_seq_init(-1, &g_ovl_6438, (d > 0) ? &g_ovl_dat_04e0[0] : &g_ovl_dat_04e0[1]);
    }
    effect_screen_fade_gray_start(g_ovl_6460, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(g_ovl_6460 + 0x40, 0.5f, 1.0f, 16, delay + 20);
    effect_set_map_color_mod(1);
    t = effect_task_alloc((void *)shape_draw_work_reset_packet);
    t->b18 = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x180000, 512);
    t = effect_task_alloc((void *)effect_motion_particles_anim_wait_task);
    t->b18 = 2;
    effect_task_enqueue(t);
    return 0;
}
