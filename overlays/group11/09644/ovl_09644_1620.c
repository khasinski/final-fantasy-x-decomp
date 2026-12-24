#include "vector_ops.h"
#include "yojimbo_scene.h"

extern P8PObj *particle_obj_pool_alloc(void);

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    YojimboWork *w = g_scene;
    P8PObj *e;

    if (--w->petalsFrames > 0) {
        return;
    }
    w->petalsFrames = 100;

    e = particle_obj_pool_alloc();
    if (e != 0) {
        particle_mgr_start(&g_particle_mgr, e, 1, 0, 0, 0, 0.01f);
        copy_vec(&e->trans, &w->origin);
        e->rot.f[1] = w->yaw;

        e = particle_obj_pool_alloc();
        if (e != 0) {
            particle_mgr_start(&g_particle_mgr, e, 0, 0, 0, 0, 0.02f);
            copy_vec(&e->trans, &w->origin);
            e->rot.f[1] = w->yaw;
        }
    }
}
