#include "vu0.h"
#include "haze.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"

extern void seeded_trail_draw_haze(SeededTrail *, float (*)[4], float *);

void karma_trail_update_task(P8Task *task)
{
    float mtx[4][4];
    float pos[4];
    HazeScene *base;
    HazeParticle *elem;
    SeededTrail *sub;
    float t;

    base = g_scene_work;
    elem = &base->particles[task->arg.value];
    if (elem->remaining > 0) {
        elem->remaining--;
        if (elem->remaining > 0) {
            t = (float)elem->remaining / 30.0f;
        } else {
            t = 0.0f;
        }
    } else {
        t = 0.0f;
    }

    sub = &elem->trail;
    pos[0] = bezier_eval_cubic(elem->control[3].f[0], elem->control[2].f[0], elem->control[1].f[0], elem->control[0].f[0], t);
    pos[1] = bezier_eval_cubic(elem->control[3].f[1], elem->control[2].f[1], elem->control[1].f[1], elem->control[0].f[1], t);
    pos[2] = bezier_eval_cubic(elem->control[3].f[2], elem->control[2].f[2], elem->control[1].f[2], elem->control[0].f[2], t);
    pos[3] = 1.0f;

    sceVu0UnitMatrix(mtx);
    mtx[0][0] = mtx[1][1] = mtx[2][2] = 0.12f;

    if (elem->remaining <= 0) {
        if (elem->remaining == 0) {
            P8PObj *particle = &elem->impact;
            particle_mgr_start(&g_particle_mgr, particle, 2, 0.15f, 0, 0, 0);
            MMI_COPY_VEC_A3(&particle->trans.q, &elem->control[3].q);
            /* As a float array: through the union of P8Vec the store would hold up the counter below. */
            ((float *)&particle->rot)[1] = base->yaw;
            elem->remaining--;
        }
        if (sub->steps > 0) {
            sub->steps--;
        } else {
            effect_task_free(task);
            return;
        }
    }

    seeded_trail_draw_haze(sub, mtx, pos);
}
