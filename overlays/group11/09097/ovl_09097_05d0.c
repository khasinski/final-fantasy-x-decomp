#include "p8_motion.h"
#include "p8_effects.h"
/* 09097 effect init (472 B). */

typedef struct {
    float f00;
    float f04;
    float f08;
    u8 pad0C[0x0C];
    int w18;
    int w1C;
    int w20;
    int w24;
    int w28;
} OvlParam_09097_05d0;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern int g_ovl_tab_0040[];
extern int g_ovl_dat_0060[];
extern int g_ovl_dat_0088[];
extern const P8MotCmd g_ovl_dat_00b0[];
extern int g_ovl_210;
extern P8Motion g_ovl_53f8;
extern OvlParam_09097_05d0 g_ovl_5418;
extern P8SoundFollower g_ovl_5450;
extern void *g_ovl_54b0;
extern int g_ovl_54b4;
extern int g_ovl_54b8;
extern int g_ovl_54bc;
extern int g_ovl_54c0;

extern void shape_draw_work_reset_packet(P8Task *);
extern void provoke_main_task(P8Task *);
extern void voice_start_task(P8Task *);
extern void effect_timed_opt1_particle_burst_task(P8Task *);
extern int effect_get_caster_chr_id(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void *animated_particle_pool_init(void *, int);
extern void effect_target_shade_pulse_start(OvlParam_09097_05d0 *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, int *, int);

int provoke_scene_init(void)
{
    u8 *p = g_ovl_buf;
    int a0;
    int flag;
    int idx;
    int val;
    int *dat;
    P8Task *t;

    a0 = g_ovl_210;
    g_ovl_54b0 = p;
    flag = a0 >> 10;
    flag &= 1;
    g_ovl_54c0 = flag;
    idx = effect_get_caster_chr_id(a0);
    g_ovl_54b4 = 0;
    val = g_ovl_tab_0040[idx];
    g_ovl_54b8 = val;
    if (flag == 1) {
        OvlParam_09097_05d0 *q = &g_ovl_5418;
        q->f00 = 1.5f;
        q->f04 = 0.5f;
        q->f08 = 0.5f;
        q->w18 = 0x20;
        q->w1C = val;
        q->w20 = 0x10;
        q->w24 = 0x28;
        q->w28 = 0;
        effect_target_shade_pulse_start(q);
        dat = g_ovl_dat_0060;
    } else {
        dat = g_ovl_dat_0088;
    }
    dat[1] = g_ovl_54b8;
    effect_sound_follower_start(&g_ovl_5450, g_ovl_res, dat, 1);
    g_ovl_5450.target = 0;
    effect_motion_seq_init(-1, &g_ovl_53f8, g_ovl_dat_00b0);
    g_ovl_54bc = 0;
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    if (idx == 0) {
        t = effect_task_alloc(voice_start_task);
        t->group = 1;
        effect_task_enqueue(t);
    }
    animated_particle_pool_init(p + 0x20000, 0x80);
    switch (flag) {
    case 1:
        effect_task_enqueue(effect_task_alloc(effect_timed_opt1_particle_burst_task));
        break;
    }
    t = effect_task_alloc(provoke_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
