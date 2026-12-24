#include "p8_types.h"

typedef struct {
    u8 pad00[0x210];
    u8 b210;
    u8 b211;
    u8 b212;
    u8 b213;
    u8 pad214[0x8];
    float f21C;
    float f220;
    u8 pad224[0x4];
    s32 w228;
} Obj20C0;

typedef struct {
    u8 pad00[0x20C0];
    Obj20C0 obj;
    u8 pad22EC[0xC];
    s32 w22F8;
    s32 w22FC;
} Work9555_09555;

extern u8 g_particle_mgr[];
extern Work9555_09555 *g_scene_work;

extern void **particle_mgr_get_shape_anim(void *, s32);
extern void magus_summon_get_staff_tip_pos(float *);
extern void animated_trail_init(void *, void *, float *);
extern void magus_summon_staff_trail_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void magus_summon_start_staff_trail(void)
{
    Work9555_09555 *w = g_scene_work;
    Obj20C0 *o = &w->obj;
    void *p;
    float vec[4];

    p = *particle_mgr_get_shape_anim(g_particle_mgr, 10);
    magus_summon_get_staff_tip_pos(vec);
    animated_trail_init(o, p, vec);

    o->w228 = 0x140;
    o->f220 = 0.15f;
    o->f21C = 2.0f;
    o->b213 = 0x40;
    o->b212 = 0x40;
    o->b211 = 0x40;
    o->b210 = 0x40;
    w->w22F8 = 0x28;
    w->w22FC = 0x4B;

    effect_task_enqueue(effect_task_alloc(magus_summon_staff_trail_task));
}
