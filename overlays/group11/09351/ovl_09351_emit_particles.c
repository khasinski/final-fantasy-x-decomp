#include "model_particle_scene.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
extern ParticleScene9351 *g_scene_work;
extern ParticleModel g_slab_burst_model;
extern struct {
    int unused, count;
} g_targets;
extern s32 particle_mgr_start(void *, ParticleModel *, int, int, int, int, float);
extern void particle_model_inv_cam_mtx(ParticleModel *);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_zoom_blur_start(Burst *, int);

void hellfire_slab_phase1_update(void) {
    float matrix[4][4], point[4];
    ParticleScene9351 *effect = g_scene_work;
    Emitter *emitter = &effect->emitter;
    Particle *p;
    float (*transform)[4];
    ParticleModel *model;
    ColorTrack *first, *second;
    Burst *burst;
    int i;
    /* DEBT(REG): Keep accel in $4 for EMITTER_ADD_VECTOR operands. */
    register float *accel __asm__("$4");

    {
        float *velocity = effect->emitter.velocity;
        accel = effect->emitter.acceleration;
        EMITTER_ADD_VECTOR(velocity, accel);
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

    model = &g_slab_burst_model;
    particle_mgr_start(g_particle_mgr, model, 0, 0, 0, 0, 0.2f);
    model->update = particle_model_inv_cam_mtx;
    model->mode = 2;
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

    for (i = 0; i < g_targets.count; i++) {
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
