#include "p8_particle_setup.h"
#include "ovl_resident.h"
#include "externs.h"
/* Shared 09176/09178/09177/09179 effect init (476 B). */

typedef struct {
    u8 pad00[0x518];
    int w518;
    int w51C;
    int w520;
    u8 pad524[0x0C];
} OvlWork_09176_0948;

typedef struct {
    u8 pad00[0x14];
    void *w14;
    unsigned char b18;
} OvlTaskObj_09176_0948;

extern u8 g_ovl_buf[];
extern u8 g_ovl_dat_0040[];
extern int g_ovl_6320;
extern int g_ovl_6328[4];
extern u8 g_ovl_6350[];
extern void *g_ovl_ptr_63d0;
extern P8PppMgr g_ovl_mgr;
extern void *g_ovl_ptr_6418;

extern void shape_draw_work_reset_packet(void);
extern void drain_beam_particles_task(void);
extern void fn_ovl_1180(void);
extern void effect_set_map_color_mod(int);
extern OvlTaskObj_09176_0948 *effect_task_alloc(void *);
extern void effect_task_enqueue(OvlTaskObj_09176_0948 *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void animated_particle_pool_init(void *, int);

int drain_beam_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    OvlWork_09176_0948 *work;
    OvlTaskObj_09176_0948 *t;
    int i;
    int delay;

    g_ovl_ptr_6418 = p;
    g_ovl_ptr_641c = p + 0x40000;
    g_ovl_ptr_63d0 = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(&g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6418, 0x40000);
    {
        int *info = g_ovl_6328;
        info[3] = MsGetDamageInfo(g_ovl_6320, effect_target_get_chr_id(-1), &info[0], &info[1], &info[2]);
    }

    work = (OvlWork_09176_0948 *)(p + 0x190000);
    delay = 1;
    for (i = 0; i < 1; i++, work++) {
        work->w518 = 0;
        work->w51C = 12;
        work->w520 = delay;
        delay += 30;
        t = effect_task_alloc((void *)fn_ovl_1180);
        t->w14 = work;
        effect_task_enqueue(t);
    }

    effect_screen_fade_gray_start(g_ovl_6350, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(g_ovl_6350 + 0x40, 0.5f, 1.0f, 16, 54);
    effect_set_map_color_mod(1);
    t = effect_task_alloc((void *)shape_draw_work_reset_packet);
    t->b18 = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x180000, 512);
    t = effect_task_alloc((void *)drain_beam_particles_task);
    t->b18 = 2;
    effect_task_enqueue(t);
    return 0;
}
