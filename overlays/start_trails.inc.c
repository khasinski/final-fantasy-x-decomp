#include "vu0.h"

typedef struct {
    u8 prefix[ANGLES];
    float angles[4], position[4], origin[4], pad30[4], velocity[4], target[4];
} TrailWork;

extern TrailWork *WORK;
extern u8 MANAGER[];
extern void START_EFFECT(void *, void *, int, int, int, void *, float);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);
extern void func_002DCE08(void *, void *, void *);
extern void APPLY_ROTATION(int, void *, float *);
extern void SET_SCALE(int, int, float, float, float);
extern void **RESOURCE(void *, int);
extern void INIT_TRAIL(void *, void *);
extern void UPDATE_TRAILS(void);
extern void *CREATE_TASK(void (*)(void));
extern void QUEUE_TASK(void *);

void START_TRAILS(void)
{
    float matrix[4][4], offset[4];
    TrailWork *state = WORK;
    u8 *work = (u8 *)state;
    u8 *effect = work + 0x5F0;
    u8 *trail;
    void *resource, *task;
    int i;

    START_EFFECT(MANAGER, effect, 5, 0, 0, 0, 4.2f);
    {
        /* DEBT(REG): Keep dest in $3 for the MMI_COPY_LQ_A3 operands. */
        register u8 *dest __asm__("$3") = work + 0x6C0;
        MMI_COPY_LQ_A3(dest, state->origin);
        MMI_COPY_SQ_A3(dest);
    }
    *(float *)(effect + 0xC4) = *(float *)(work + TASK + 8);
    func_002DD128(matrix);
    func_002DD318(matrix, matrix, *(float *)(work + TASK + 8));
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 3700.0f;
    offset[3] = 1.0f;
    func_002DCE08(offset, matrix, offset);
    *(float *)(effect + 0xD0) += offset[0];
    *(float *)(effect + 0xD8) += offset[2];
    state->target[1] = offset[0] / 110.0f;
    state->target[3] = offset[2] / 110.0f;
    {
        float *pitch = &state->angles[0];
        float *roll;
        float angle = state->angles[0] + -1.5707964f;
        /* DEBT(ORDER): keep the pitch address for the rotation call. */
        /* DEBT(ORDER): Keep pitch live across this point. */
        __asm__("" : "+r"(pitch));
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
        APPLY_ROTATION(-1, work + MODEL, pitch);
    }
    state->velocity[1] = 0.0f;
    offset[0] = 50.0f;
    offset[1] = 0.0f;
    offset[2] = -1200.0f;
    offset[3] = 1.0f;
    func_002DCE08(state->velocity, matrix, offset);
    VU0_LQC2_INPUTS(1, state->origin, state->position, state->velocity);
    VU0_LQC2(2, 0, state->velocity);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, state->position);
    state->target[0] = state->position[0];
    state->target[2] = state->position[2];
    offset[0] = 10.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    func_002DCE08(offset, matrix, offset);
    state->target[0] += offset[0];
    state->target[2] += offset[2];
    state->velocity[0] /= 100.0f;
    state->velocity[2] /= 100.0f;
    SET_SCALE(-1, 1, 0.5f, 0.5f, 0.5f);
    resource = *RESOURCE(MANAGER, 8);
    trail = work + TRAILS;
    for (i = 0; i < 4; i++) {
        INIT_TRAIL(trail, resource);
        *(int *)(trail + 0x828) = 150;
        *(float *)(trail + 0x820) = 4.0f;
        trail[0x813] = 24;
        trail += 0x8B0;
    }
    *(int *)(work + TASK + 20) = 1;
    if (*(void **)(work + TASK) == 0) {
        task = CREATE_TASK(UPDATE_TRAILS);
        QUEUE_TASK(task);
        *(void **)(work + TASK) = task;
    }
}
