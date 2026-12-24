#include "particle_shake.h"
#include "p8_types.h"

extern float g_screen_offset_x;
extern float g_screen_offset_y;

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *t);
void effect_task_free(P8Task *t);
float bezier_eval_quad(float a0, float a1, float a2, float a3);
float op_random(float a0);

void effect_screen_shake_task(P8Task *t);

void effect_screen_shake_start(ParticleShake *a0, s32 a1)
{
    float step = 1.0f / (float)a1;
    P8Task *t;

    a0->onFinish = 0;
    a0->phase = 0.0f;
    a0->delay = 0;
    a0->flags = 0;
    a0->remaining = a1;
    a0->increment = step;
    t = effect_task_alloc(effect_screen_shake_task);
    t->arg.work = a0;
    t->group = 1;
    effect_task_enqueue(t);
}

double fabs(double x);

void effect_screen_shake_task(P8Task *t)
{
    ParticleShake *s0 = t->arg.work;
    float f20;
    float f21;

    if (s0->delay > 0) {
        s0->delay--;
        return;
    }

    if (s0->remaining > 0 && --s0->remaining > 0) {
        s0->phase += s0->increment;
        f20 = bezier_eval_quad(s0->curve[0][0], s0->curve[0][1], s0->curve[0][2], s0->phase);
        f21 = bezier_eval_quad(s0->curve[1][0], s0->curve[1][1], s0->curve[1][2], s0->phase);
        if (s0->flags & 1) {
            f20 = op_random(f20);
        }
        if (s0->flags & 2) {
            f21 = op_random(f21);
        }
    } else {
        f21 = 0.0f;
        f20 = f21;
        if (s0->onFinish != 0) {
            s0->onFinish(s0);
        }
        if (!(s0->flags & 4)) {
            s0->flags |= 0x8000;
            effect_task_free(t);
        }
    }

    if (s0->remaining & 1) {
        f20 = -f20;
        f21 = -f21;
    }

    if (fabs(g_screen_offset_x) < fabs(f20)) {
        g_screen_offset_x = f20;
    }
    if (fabs(g_screen_offset_y) < fabs(f21)) {
        g_screen_offset_y = f21;
    }
}
