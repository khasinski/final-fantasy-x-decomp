/* Shared 09518-family task spawner (64 B). */

typedef struct { char pad[0x8C]; int w8C; int w90; int w94; } Ovl09518Obj;
#include "../../types/Ovl09145Task.h"

extern Ovl09145Task *effect_task_alloc(void *);
extern void effect_task_enqueue(Ovl09145Task *);
extern void effect_color_flash_task(void);

void effect_color_flash_start(Ovl09518Obj *obj, int val)
{
    Ovl09145Task *t;

    obj->w94 = 0;
    obj->w90 = val;
    obj->w8C = val;
    t = effect_task_alloc((void *)effect_color_flash_task);
    t->arg = obj;
    effect_task_enqueue(t);
}
