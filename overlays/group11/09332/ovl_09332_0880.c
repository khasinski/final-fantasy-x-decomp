#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "externs.h"
/* 09332 effect initializer (280 B). */


extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_0400[];
extern const P8MotCmd g_ovl_dat_0430[];
extern const P8MotCmd g_ovl_dat_0440[];
extern P8Motion g_ovl_snd[];
extern int g_ovl_w446c;
extern int g_ovl_w4470;
extern P8PppMgr g_ovl_mgr;
extern void *g_ovl_ptr_4720;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void crane_main_task(P8Task *);

int crane_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8Motion *motion;

    g_ovl_ptr_4720 = p;
    g_ovl_ptr_4724 = p + 0x40000;
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4720, 0x40000);
    g_ovl_w4460 = 410;
    g_ovl_w4464 = 440;
    g_ovl_w4468 = 440;
    g_ovl_w446c = 0;
    g_ovl_w4470 = 0;
    effect_sound_seq_init(g_ovl_dat_4420, res, g_ovl_dat_0400);
    motion = g_ovl_snd;
    effect_motion_seq_init(0, &motion[0], g_ovl_dat_0430);
    effect_motion_seq_init(-1, &motion[1], g_ovl_dat_0440);
    effect_task_enqueue(effect_task_alloc(crane_main_task));
    return 0;
}
