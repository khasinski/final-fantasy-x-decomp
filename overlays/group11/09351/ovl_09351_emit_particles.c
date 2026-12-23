#include "model_particle_scene.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
extern ParticleScene9351 *D_01B0E828;
extern ParticleModel D_01B0D700;
extern struct {
    int unused, count;
} D_01B011F0;
extern void particle_mgr_start(void *, ParticleModel *, int, int, int, int, float);
extern void particle_model_inv_cam_mtx(ParticleModel *);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_zoom_blur_start(Burst *, int);

void hellfire_slab_phase1_update(void) {
    float matrix[4][4], point[4];
    ParticleScene9351 *effect = D_01B0E828;
    Emitter *emitter = &effect->emitter;
    Particle *p;
    float (*transform)[4];
    ParticleModel *model;
    ColorTrack *first, *second;
    Burst *burst;
    int i;
    /* DEBT(REG): Keep accel/tag in $4 across disjoint live ranges. */
    /* DEBT(TYPE): pinned $4 holds float *acceleration then u32 mode tag. */
    register union { float *p; u32 u; } a0_tmp __asm__("$4");

    {
        float *velocity = effect->emitter.velocity;
        a0_tmp.p = effect->emitter.acceleration;
        EMITTER_ADD_VECTOR(velocity, a0_tmp.p);
        EMITTER_ADD_VECTOR(effect->emitter.position, velocity);
    }
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixX(matrix, matrix, -0.122173056f);
    sceVu0MulMatrix(effect->emitter.matrix, effect->emitter.matrix, matrix);
    /* DEBT(ORDER): Keep effect and emitter live across the countdown check. */
    __asm__ volatile("" : "+r"(effect));
    if (--emitter->countdown != 0)
        return;

    transform = effect->emitter.matrix;
    p = emitter->particles;
    for (i = 0; i < 18; i++, p++) {
        sceVu0ApplyMatrix(point, transform, p->offset);
        sceVu0ScaleVectorXYZ(point, point, 0.045f);
        p->position[0] = point[0] * 0.2f;
        p->position[1] = point[1] * 0.2f;
        p->position[2] = point[2] * 0.2f;
        p->velocity[0] = point[0] * 0.05f;
        p->velocity[1] = -2.0f + op_random(0.5f);
        p->velocity[2] = point[2] * 0.05f;
        p->acceleration[0] = point[0] * 0.001f;
        p->acceleration[1] = 0.3f;
        p->acceleration[2] = point[2] * 0.001f;
        p->acceleration[3] = 0.0f;
        p->spin[0] = op_random(0.08726647f);
        p->spin[1] = op_random(0.08726647f);
        p->spin[2] = op_random(0.08726647f);
    }

    model = &D_01B0D700;
    particle_mgr_start(D_01B0D6B8, model, 0, 0, 0, 0, 0.2f);
    {
        /* DEBT(REG): Keep callback/phase in $3, position in $2, tag in $4. */
        /* DEBT(TYPE): pinned $3 holds update callback pointer then s32 phase. */
        register union { ParticleModelUpdate fn; s32 i; } v1_tmp __asm__("$3");
        register float *position __asm__("$2");
        v1_tmp.fn = particle_model_inv_cam_mtx;
        a0_tmp.u = 2;
        model->mode = (u8)a0_tmp.u;
        model->update = v1_tmp.fn;
        /* DEBT(ORDER): Keep model->update store before model->position address setup. */
        __asm__("");
        position = model->position;
        MMI_COPY_VEC_A3(position, effect->origin);
        v1_tmp.i = 2;
        emitter->phase = v1_tmp.i;
    }

    first = &effect->colors[0];
    first->start[0] = first->start[1] = first->start[2] = 0;
    first->start[3] = 0;
    first->end[0] = first->end[1] = first->end[2] = 255;
    first->end[3] = 128;
    first->blend = 72;
    first->fix = 0;
    first->delay = 29;
    effect_color_flash_start(first, 10);
    first->hold = 4;
    second = &effect->colors[1];
    second->start[0] = second->start[1] = second->start[2] = 255;
    second->start[3] = 128;
    second->end[0] = second->end[1] = second->end[2] = 0;
    second->end[3] = 0;
    second->blend = 72;
    second->fix = 0;
    second->delay = 43;
    effect_color_flash_start(second, 60);

    for (i = 0; i < D_01B011F0.count; i++) {
        effect_target_set_damage_motion(i, 6);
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
    effect_zoom_blur_start(burst, 40);
}
