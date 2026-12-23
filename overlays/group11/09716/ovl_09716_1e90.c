#include "p8_types.h"

typedef struct {
    u8 pad000[0x5C8];
    int w5C8;
} Obj1E90;

extern Obj1E90 *g_scene_work;
extern void boss_hsv_death_hsv_shift_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void boss_hsv_death_hsv_shift_start(void)
{
    P8Task *t;
    g_scene_work->w5C8 = 80;
    t = effect_task_alloc(boss_hsv_death_hsv_shift_task);
    t->group = 1;
    effect_task_enqueue(t);
}
