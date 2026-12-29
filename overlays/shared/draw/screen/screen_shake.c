#include "shared/particle/particle_shake.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"

extern float g_screen_offset_x;
extern float g_screen_offset_y;


void effect_screen_shake_task(P8Task *t);

/* Start a screen-shake track for `duration` frames and enqueue its update task. */
void effect_screen_shake_start(void *arg, s32 duration)
{
    ParticleShake *shake = arg;
    float step = 1.0f / (float)duration;
    P8Task *task;

    shake->onFinish = 0;
    shake->phase = 0.0f;
    shake->delay = 0;
    shake->flags = 0;
    shake->remaining = duration;
    shake->increment = step;
    task = effect_task_alloc(effect_screen_shake_task);
    task->arg.work = shake;
    task->group = 1;
    effect_task_enqueue(task);
}

double fabs(double x);

/* Evaluate quadratic screen-shake curves and update global screen offset maxima. */
void effect_screen_shake_task(P8Task *task)
{
    ParticleShake *shake = task->arg.work;
    float offsetX;
    float offsetY;

    if (shake->delay > 0) {
        shake->delay--;
        return;
    }

    if (shake->remaining > 0 && --shake->remaining > 0) {
        shake->phase += shake->increment;
        offsetX = bezier_eval_quad(shake->curve[0][0], shake->curve[0][1], shake->curve[0][2], shake->phase);
        offsetY = bezier_eval_quad(shake->curve[1][0], shake->curve[1][1], shake->curve[1][2], shake->phase);
        if (shake->flags & 1) {
            offsetX = op_random(offsetX);
        }
        if (shake->flags & 2) {
            offsetY = op_random(offsetY);
        }
    } else {
        offsetY = 0.0f;
        offsetX = offsetY;
        if (shake->onFinish != 0) {
            shake->onFinish(shake);
        }
        if (!(shake->flags & 4)) {
            shake->flags |= 0x8000;
            effect_task_free(task);
        }
    }

    if (shake->remaining & 1) {
        offsetX = -offsetX;
        offsetY = -offsetY;
    }

    if (fabs(g_screen_offset_x) < fabs(offsetX)) {
        g_screen_offset_x = offsetX;
    }
    if (fabs(g_screen_offset_y) < fabs(offsetY)) {
        g_screen_offset_y = offsetY;
    }
}
