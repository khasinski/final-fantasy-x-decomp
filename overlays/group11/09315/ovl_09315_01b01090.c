#include "vu0.h"
#include "haze_scene.h"

extern float bezier_eval_cubic(float, float, float, float, float);
extern void sceVu0UnitMatrix(float (*)[4]);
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
            P8PObj *s0 = &elem->impact;
            particle_mgr_start(&g_particle_mgr, s0, 2, 0.15f, 0, 0, 0);
            {
                /* DEBT(REG): Keep the impact translation address in a0 for the quadword store. */
                register u_long128 *dst __asm__("$4") = &s0->trans.q;
                u_long128 *src = &elem->control[3].q;
                /* DEBT(ORDER): Form both addresses before copying the endpoint. */
                MMI_COPY_VEC_A3(dst, src);
            }
            {
                /* DEBT(REG): Hold the expired countdown in v1 across the yaw store. */
                register int cnt __asm__("$3") = elem->remaining - 1;
                s0->rot.v.y = base->yaw;
                elem->remaining = cnt;
            }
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
