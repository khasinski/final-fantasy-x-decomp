#include "shared/particle/model_particle_scene.h"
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
extern void *INIT_MODEL(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);
extern void MODEL_UPDATE(ParticleModel *);
extern void INIT_COLOR(ColorTrack *, int);
extern void SET_OBJECT(int, int);
extern void INIT_BURST(Burst *, int);

void EMIT_PARTICLES(void) {
    float matrix[4][4], point[4];
    PARTICLE_SCENE *effect = EFFECT;
    Emitter *emitter = &effect->emitter;

    VU0_ADD_XYZ(effect->emitter.velocity, effect->emitter.velocity, effect->emitter.acceleration);
    VU0_ADD_XYZ(effect->emitter.position, effect->emitter.position, effect->emitter.velocity);
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixX(matrix, matrix, ROTATION);
    sceVu0MulMatrix(effect->emitter.matrix, effect->emitter.matrix, matrix);
    if (--emitter->countdown == 0) {
        ParticleModel *model;
        ColorTrack *first, *second;
        Burst *burst;
        Particle *p = emitter->particles;
        int i;

        for (i = 0; i < 18; i++, p++) {
            sceVu0ApplyMatrix(point, emitter->matrix, p->offset);
            sceVu0ScaleVectorXYZ(point, point, 0.045f);
            p->position[0] = point[0] * 0.2f;
            p->position[1] = point[1] * 0.2f;
            p->position[2] = point[2] * 0.2f;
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

        model = &effect->model;
        INIT_MODEL(RESOURCES, model, MODEL_ID, 0.2f, 0, 0, 0);
        model->mode = 2;
        model->update = MODEL_UPDATE;
        MMI_COPY_VEC_A3(model->position, effect->origin);
        emitter->phase = 2;

        first = &effect->colors[0];
        first->start[0] = first->start[1] = first->start[2] = 0;
        first->start[3] = 0;
        first->end[0] = first->end[1] = first->end[2] = 255;
        first->end[3] = 128;
        first->blend = 72;
        first->fix = 0;
        first->delay = 29;
        INIT_COLOR(first, 10);
        first->hold = 4;
        second = &effect->colors[1];
        second->start[0] = second->start[1] = second->start[2] = 255;
        second->start[3] = 128;
        second->end[0] = second->end[1] = second->end[2] = 0;
        second->end[3] = 0;
        second->blend = 72;
        second->fix = 0;
        second->delay = 43;
        INIT_COLOR(second, 60);

        for (i = 0; i < OBJECTS.count; i++) {
            SET_OBJECT(i, 6);
        }
        burst = &effect->burst;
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
