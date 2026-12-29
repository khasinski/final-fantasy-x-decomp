#include "shared/particle/model_particle_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "vu0.h"

extern PARTICLE_SCENE *EFFECT;
extern P8PppMgr RESOURCES[];

extern ShapeAnimation **GET_ANIMATION(P8PppMgr *, s32);
extern float GET_HEIGHT(s32);
extern void sceVu0CopyMatrix(float (*)[4], float (*)[4]);
extern void SCALE_MATRIX(float (*)[4], float);
extern AnimatedParticleSlot *ALLOC_SLOT(void);
extern void PLAY_SHAPE(ShapePlayer *, ShapeAnimation *);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern float op_random(float);
extern float op_random_p(float);
extern void END_TASK(P8Task *);

void EMIT_SLOTS(P8Task *task) {
    float matrix[4][4];
    /* Emit every 16 ticks, then every other tick for the final six frames. */
    s32 mask = task->arg.half[1] < 90 ? 0xF : 1;
    s32 tick = (u16)task->arg.half[0] + 1;

    task->arg.half[0] = tick;
    if ((mask & tick) == 0) {
        PARTICLE_SCENE *scene = EFFECT;
        ShapeAnimation *animation = *GET_ANIMATION(RESOURCES, ANIMATION_ID);
        Particle *source = scene->emitter.particles;
        float heightLimit = GET_HEIGHT(-1) - 1.0f;
        s32 i, j;

        sceVu0CopyMatrix(matrix, scene->emitter.matrix);
        MMI_COPY_VEC_A3(matrix[3], scene->emitter.position);
        SCALE_MATRIX(matrix, 0.045f);

        for (i = 0; i < 18; source++, i++) {
            /* One slot per source. The loop is in the original: the binary counts j and tests it (hellfire_bezier_beams_task emits four). */
            for (j = 0; j < 1; j++) {
                AnimatedParticleSlot *p = ALLOC_SLOT();
                if (p == 0) {
                    break;
                }
                PLAY_SHAPE(&p->animation, animation);
                sceVu0ApplyMatrix(p->pos, matrix, source->offset);
                p->pos[0] += op_random(10.0f);
                p->pos[1] += op_random(4.0f) - 5.0f;
                p->pos[2] += op_random(10.0f);
                p->velocity[0] = op_random(0.2f);
                p->velocity[1] = op_random(0.1f) + -0.3f;
                p->velocity[2] = op_random(0.2f);
                p->angle = op_random(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->acceleration[1] = 0.0001f;
                p->baseScale = (op_random_p(0.5f) + 1.0f) * 0.35f;
                p->life = 0x20;
                p->colorDuration = 0x10;
                p->colorFrame = -0x10;
                p->startColor.rgba[3] = 0x40;
                p->endColor.rgba[3] = 0;
                p->delay = 0;
                if (heightLimit < p->pos[1]) {
                    p->pos[1] = heightLimit - 1.0f;
                }
            }
        }
    }

    task->arg.half[1] += 1;
    if (task->arg.half[1] >= 96) {
        END_TASK(task);
    }
}
