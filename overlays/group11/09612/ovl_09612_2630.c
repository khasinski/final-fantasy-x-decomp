#include "particle_part_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
extern PartScene9612 *g_scene_work;
extern u8 g_particle_mgr_cfg2[];

extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *a0, s32 a1);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

static inline void copy_vec_r(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void ifrit_summon_spawn_burst_embers(void) {
    float mat0[16];
    float mat1[16];
    float vec0[4];
    float vec1[4];
    float pos[4];
    float *src_pos = g_scene_work->position;
    s32 i;
    s32 j;
    float *vec1_p;
    float *vec0_p;
    float *mat1_p;
    s32 five;
    AnimatedParticleSlot *p;

    vec0[0] = 0.0f;
    vec0[1] = 0.0f;
    vec0[2] = 0.0f;
    vec0[3] = 1.0f;

    copy_vec(pos, src_pos);
    five = 5;
    pos[1] -= 42.0f;
    sceVu0UnitMatrix(mat0);
    vec1_p = vec1;
    vec0_p = vec0;
    mat1_p = mat1;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 60; j++) {
            p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr_cfg2, 3));
            sceVu0RotMatrixY(mat1_p, mat0, op_random(3.1415927f));
            vec0[2] = op_random_p(50.0f) + op_random_p(50.0f) + 10.0f;
            sceVu0ApplyMatrix(vec1_p, mat1_p, vec0_p);
            copy_vec(p->pos, pos);
            p->pos[0] += op_random(10.0f);
            p->pos[1] += op_random(10.0f);
            p->pos[2] += op_random(10.0f);
            p->velocity[0] = vec1[0] * 0.07f + op_random(1.0f);
            p->velocity[1] = op_random(0.3f);
            p->velocity[2] = vec1[2] * 0.07f + op_random(1.0f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.05f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.4f) + 1.0f) * 0.02f;
            p->life = 70;
            p->colorDuration = 0;
            p->delay = rand() % five;
            p->angularVelocity = op_random(0.62831855f);
        }
        copy_vec_r(pos, src_pos);
    }
}
