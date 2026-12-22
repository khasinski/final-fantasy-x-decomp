#include "model_particle_scene.h"
#include "vu0.h"

extern PARTICLE_SCENE *EFFECT;
extern u8 RESOURCES[];
extern ParticleObjectConfig OBJECTS;
extern void sceVu0UnitMatrix(void *);
extern void sceVu0RotMatrixX(void *, void *, float);
extern void sceVu0MulMatrix(void *, void *, void *);
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0ScaleVectorXYZ(void *, void *, float);
extern float op_random(float);
extern s32 INIT_MODEL(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);
extern void MODEL_UPDATE(ParticleModel *);
extern void INIT_COLOR(ColorTrack *, int);
extern void SET_OBJECT(int, int);
extern void INIT_BURST(Burst *, int);

void EMIT_PARTICLES(void) {
    float matrix[4][4], point[4];
    PARTICLE_SCENE *effect = EFFECT;
    Emitter *emitter = &effect->emitter;
    Particle *p;
    float *dst, *src;
    float *refs[2];
    Burst *burst;

    {
        float *velocity = effect->emitter.velocity;
        /* DEBT(REG): Keep accel in $4 for the EMITTER_ADD_VECTOR operands. */
        register float *accel __asm__("$4") = effect->emitter.acceleration;
        float *position;
        EMITTER_ADD_VECTOR(velocity, accel);
        position = effect->emitter.position;
        EMITTER_ADD_VECTOR(position, velocity);
    }
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixX(matrix, matrix, ROTATION);
    sceVu0MulMatrix(effect->emitter.matrix, effect->emitter.matrix, matrix);
    /* DEBT(ORDER): Keep effect live across this point. */
    __asm__ volatile("" : "+r"(effect));
    if (--emitter->countdown == 0) {
    /* DEBT(TYPE): pinned $2 holds mode constant (u32) then refs[0] (float *). */
    register union { u32 u; float *p; } c_2_0 __asm__("$2");
        float position_scale;
        int i;
        /* DEBT(REG): Keep first in $19 for the assignment from &effect->colors[0]. */
        /* DEBT(REG): Keep second in $20 for the assignment from &effect->colors[1]. */
        register ColorTrack *first __asm__("$19"), *second __asm__("$20");
        /* DEBT(REG): Keep model in $18 for the assignment to dst. */
        register ParticleModel *model __asm__("$18");
        float (*transform)[4];
        dst = effect->model.position;
        transform = effect->emitter.matrix;
        model = &effect->model;
        src = effect->origin;
        first = &effect->colors[0];
        second = &effect->colors[1];
        burst = &effect->burst;
        position_scale = 0.2f;
        /* DEBT(ORDER): Require burst, transform, model, second at this point to constrain instruction scheduling. */
        __asm__("");
        refs[0] = dst;
        refs[1] = src;
        p = emitter->particles;
        effect = (PARTICLE_SCENE *)point;
        for (i = 0; i < 18; i++, p++) {
            /* Keep the transform arguments live independently at the loop entry. */
            /* DEBT(ORDER): Require point_buffer at this point to constrain instruction scheduling. */
            __asm__("");
            /* DEBT(ORDER): Require transform at this point to constrain instruction scheduling. */
            __asm__("");
            /* DEBT(ORDER): Require p at this point to constrain instruction scheduling. */
            __asm__("");
            sceVu0ApplyMatrix((float *)effect, transform, p->offset);
            sceVu0ScaleVectorXYZ((float *)effect, (float *)effect, 0.045f);
            p->position[0] = point[0] * position_scale;
            p->position[1] = point[1] * position_scale;
            p->position[2] = point[2] * position_scale;
            p->velocity[0] = point[0] * HORIZONTAL_SPEED;
            p->velocity[1] = VERTICAL_SPEED + op_random(VERTICAL_JITTER);
            p->velocity[2] = point[2] * HORIZONTAL_SPEED;
            p->acceleration[0] = point[0] * 0.001f;
            p->acceleration[1] = 0.3f;
            p->acceleration[2] = point[2] * 0.001f;
            p->acceleration[3] = 0.0f;
            p->spin[0] = op_random(0.08726647f);
            p->spin[1] = op_random(0.08726647f);
            p->spin[2] = op_random(0.08726647f);
        }

        INIT_MODEL(RESOURCES, model, MODEL_ID, 0, 0, 0, 0.2f);
        {
            ParticleModelUpdate callback = MODEL_UPDATE;
            int phase;
            {
                c_2_0.u = 2;
                /* DEBT(ORDER): Require c_2_0 at this point to constrain instruction scheduling. */
                model->mode = c_2_0.u;
            }
            model->update = callback;
            c_2_0.p = refs[0];
            MMI_COPY_VEC_A3(c_2_0.p, refs[1]);
            phase = 2;
            emitter->phase = phase;
        }

        first->start[0] = first->start[1] = first->start[2] = 0;
        first->start[3] = 0;
        first->end[0] = first->end[1] = first->end[2] = 255;
        first->end[3] = 128;
        first->blend = 72;
        first->fix = 0;
        first->delay = 29;
        INIT_COLOR(first, 10);
        first->hold = 4;
        second->start[0] = second->start[1] = second->start[2] = 255;
        second->start[3] = 128;
        second->end[0] = second->end[1] = second->end[2] = 0;
        second->end[3] = 0;
        second->blend = 72;
        second->fix = 0;
        second->delay = 43;
        INIT_COLOR(second, 60);

        {
            int object_index;
            for (object_index = 0; object_index < OBJECTS.count; object_index++) {
                SET_OBJECT(object_index, 6);
            }
        }
        burst->color[0] = 128;
        burst->color[1] = 128;
        burst->color[2] = 128;
        burst->color[3] = 64;
        burst->mode = 4;
        burst->phase = 0;
        burst->timer = 0;
        burst->start = 0;
        burst->end = 0;
        burst->scale = 0.05f;
        INIT_BURST(burst, 40);
    }
}
