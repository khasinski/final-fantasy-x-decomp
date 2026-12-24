#include "vu0.h"
#include "wakizashi.h"

extern void wakizashi_blade_ribbon_task(P8Task *);
extern u8 g_particle_mgr[];

extern void wakizashi_ribbon_init(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_start(void *, void *, int, int, float, int, int);

void wakizashi_slash_start(void)
{
    WakizashiScene *scene = g_scene;
    P8PObj *slash = &scene->slash;
    float ang;

    particle_mgr_start(g_particle_mgr, slash, 3, 4, 0.025f, 0, 0);
    MMI_COPY_VEC_A3(&slash->trans, &scene->casterPosition);
    slash->rot.v.x = -0.174532935f;
    ang = scene->casterYaw + 3.45575213f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    slash->rot.v.y = ang;
    slash->rot.v.z = -0.628318548f;
    slash->trans.v.y -= 22.0f;
    slash->offset.v.x = 5.0f;
    slash->offset.v.z = 5.0f;
    wakizashi_ribbon_init(&scene->bladeRibbon);
    effect_task_enqueue(effect_task_alloc(wakizashi_blade_ribbon_task));
}
