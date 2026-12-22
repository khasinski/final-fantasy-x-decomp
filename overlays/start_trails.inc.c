#include "model_trail.h"
#include "vu0.h"

extern SCENE_TYPE *WORK;
extern u8 MANAGER[];
extern void START_EFFECT(void *, void *, int, int, int, void *, float);
extern void sceVu0UnitMatrix(void *);
extern void sceVu0RotMatrixY(void *, void *, float);
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void APPLY_ROTATION(int, void *, float *);
extern void SET_SCALE(int, int, float, float, float);
extern void **RESOURCE(void *, int);
extern void INIT_TRAIL(ModelTrail *, TrailRes *);
extern void UPDATE_TRAILS(void);
extern void *CREATE_TASK(void (*)(void));
extern void QUEUE_TASK(void *);

void START_TRAILS(void)
{
    float matrix[4][4], offset[4];
    SCENE_TYPE *state = WORK;
    FadeActor *effect = &state->actors[5];
    ModelTrail *trail;
    void *resource, *task;
    int i;

    START_EFFECT(MANAGER, effect, 5, 0, 0, 0, 4.2f);
    {
        /* DEBT(REG): Keep dest in $3 for the MMI_COPY_VEC_A3 operands. */
        register u8 *dest __asm__("$3") = (u8 *)state->actors[5].position;
        MMI_COPY_VEC_A3(dest, state->origin);
    }
    effect->rotation[1] = state->set.yaw;
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixY(matrix, matrix, state->set.yaw);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 3700.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(offset, matrix, offset);
    effect->position[0] += offset[0];
    effect->position[2] += offset[2];
    state->target[1] = offset[0] / 110.0f;
    state->target[3] = offset[2] / 110.0f;
    {
        float *pitch = &state->angles[0];
        float *roll;
        float angle = state->angles[0] + -1.5707964f;
        if (angle > 3.1415927f)
            angle -= 6.2831855f;
        else if (angle < -3.1415927f)
            angle += 6.2831855f;
        *pitch = angle;
        angle = state->angles[2] + 3.1415927f;
        roll = &state->angles[2];
        if (angle > 3.1415927f)
            angle -= 6.2831855f;
        else if (angle < -3.1415927f)
            angle += 6.2831855f;
        *roll = angle;
        APPLY_ROTATION(-1, state->model, pitch);
    }
    state->velocity[1] = 0.0f;
    offset[0] = 50.0f;
    offset[1] = 0.0f;
    offset[2] = -1200.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(state->velocity, matrix, offset);
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%2)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%1)"
                     :
                     : "r"(state->origin), "r"(state->position), "r"(state->velocity)
                     : "memory");
    state->target[0] = state->position[0];
    state->target[2] = state->position[2];
    offset[0] = 10.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(offset, matrix, offset);
    state->target[0] += offset[0];
    state->target[2] += offset[2];
    state->velocity[0] /= 100.0f;
    state->velocity[2] /= 100.0f;
    SET_SCALE(-1, 1, 0.5f, 0.5f, 0.5f);
    resource = *RESOURCE(MANAGER, 8);
    trail = state->set.trails;
    for (i = 0; i < 4; i++) {
        INIT_TRAIL(trail, resource);
        trail->steps = 150;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 24;
        trail++;
    }
    state->set.enabled = 1;
    if (state->set.updateTask == 0) {
        task = CREATE_TASK(UPDATE_TRAILS);
        QUEUE_TASK(task);
        state->set.updateTask = task;
    }
}
