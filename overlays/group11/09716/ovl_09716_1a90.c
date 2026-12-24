#include "p8_types.h"

typedef struct {
    u8 pad000[0x5B4];
    int w5B4;
    int w5B8;
    int w5BC;
    int w5C0;
    int w5C4;
} Obj1A90;

extern Obj1A90 *g_scene_work;
extern void boss_hsv_death_uv_shell_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void boss_hsv_death_uv_shell_start(void)
{
    Obj1A90 *v0 = g_scene_work;
    v0->w5B4 = 0;
    v0->w5B8 = 60;
    v0->w5BC = 60;
    v0->w5C0 = 500;
    v0->w5C4 = 500;
    effect_task_enqueue(effect_task_alloc(boss_hsv_death_uv_shell_task));
}
