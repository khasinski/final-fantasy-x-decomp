#include "flight.h"
#include "p9_overlay.h"
#include "vu0.h"

void sceVu0SubVector(float dst[4], float a[4], float b[4]);
void effect_task_free(P8Task *task);
void vec3_dir_to_pitch_yaw(EffectVec *rot, EffectVec *from, EffectVec *to);
void shape_draw_object_list(Flight *s, float m[4][4], int a2);
void animated_trail_draw(AnimatedTrail *p, float m[4][4], EffectVec *pos);

void shape_projectile_move_task(P8Task *task);
void shape_projectile_trail_fade_task(P8Task *task);

void shape_projectile_start(Flight *s, float speed)
{
    float m[4][4];
    EffectVec rot;
    P8Task *task;

    s->vel.x = 0.0f;
    s->vel.y = 0.0f;
    s->vel.w = 0.0f;
    s->vel.z = -speed;
    vec3_dir_to_pitch_yaw(&rot, &s->pos, &s->target);
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, rot.x);
    sceVu0RotMatrixY(m, m, rot.y);
    sceVu0ApplyMatrix((float *)&s->vel, m, (float *)&s->vel);
    s->speed = speed;
    task = effect_task_alloc(shape_projectile_move_task);
    task->arg.work = s;
    effect_task_enqueue(task);
}

void shape_projectile_move_task(P8Task *task)
{
    float m[4][4];
    float diff[4];
    Flight *s = task->arg.work;
    EffectVec *target;
    float len;

    if (s->delay > 0) {
        s->delay--;
        return;
    }
    if (s->delay == 0) {
        MMI_COPY_VEC_A3(diff, &s->pos);
    } else {
        sceVu0AddVector(diff, (float *)&s->pos, (float *)&s->vel);
    }
    target = &s->target;
    sceVu0SubVector(diff, diff, (float *)target);
    VU0_LENGTH_XYZ_A3(len, diff);

    if (len > s->speed) {
        if (s->delay == 0) {
            s->delay = -1;
        } else {
            sceVu0AddVector((float *)&s->pos, (float *)&s->pos, (float *)&s->vel);
        }
        if (s->cbMove != 0) {
            s->cbMove(s);
        }
        if (!(s->flags & 2)) {
            sceVu0UnitMatrix(m);
            m[2][2] = 1.0f;
            m[1][1] = 1.0f;
            m[0][0] = 1.0f;
            shape_draw_object_list(s, m, 1);
        }
    } else {
        MMI_COPY_VEC_A3(&s->pos, target);
        if (s->cbHit != 0) {
            s->cbHit(s);
        }
        if (s->flags & 1) {
            task->top->fn = shape_projectile_trail_fade_task;
        } else {
            s->flags |= 0x8000;
            effect_task_free(task);
            return;
        }
    }
    if (s->flags & 1) {
        float sc;
        sceVu0UnitMatrix(m);
        sc = s->trailScale;
        m[2][2] = sc;
        m[1][1] = sc;
        m[0][0] = sc;
        animated_trail_draw(&s->trail, m, &s->pos);
    }
}

void shape_projectile_trail_fade_task(P8Task *task)
{
    float m[4][4];
    Flight *s = task->arg.work;

    if (s->trail.steps > 0) {
        float sc;
        s->trail.steps = (int)(s->trail.steps * 0.5f);
        sceVu0UnitMatrix(m);
        sc = s->trailScale;
        m[2][2] = sc;
        m[1][1] = sc;
        m[0][0] = sc;
        animated_trail_draw(&s->trail, m, &s->target);
    } else {
        s->flags |= 0x8000;
        effect_task_free(task);
    }
}
