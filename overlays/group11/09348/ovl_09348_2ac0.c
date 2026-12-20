#include "particle_part_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
extern PartScene9348 *D_01B0AB88;
extern u8 D_01B0AA48[];

extern AnimatedParticleSlot *func_01B0A018(void);
extern ShapeAnimation **func_01B06840(void *a0, s32 a1);
extern void func_01B07678(ShapePlayer *, ShapeAnimation *);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

static inline void copy_vec_r(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

void func_01B02AC0(void) {
    float mat0[16];
    float mat1[16];
    float vec0[4];
    float vec1[4];
    float pos[4];
    float *src_pos = D_01B0AB88->vec1560;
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
    func_002DD128(mat0);
    vec1_p = vec1;
    vec0_p = vec0;
    mat1_p = mat1;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 60; j++) {
            p = func_01B0A018();
            if (p == 0) {
                break;
            }
            func_01B07678(&p->animation, *func_01B06840(D_01B0AA48, 3));
            func_002DD318(mat1_p, mat0, func_002B3DB0(3.1415927f));
            vec0[2] = func_002B3DF8(50.0f) + func_002B3DF8(50.0f) + 10.0f;
            func_002DCE08(vec1_p, mat1_p, vec0_p);
            copy_vec(p->pos, pos);
            p->pos[0] += func_002B3DB0(10.0f);
            p->pos[1] += func_002B3DB0(10.0f);
            p->pos[2] += func_002B3DB0(10.0f);
            p->velocity[0] = vec1[0] * 0.07f + func_002B3DB0(1.0f);
            p->velocity[1] = func_002B3DB0(0.3f);
            p->velocity[2] = vec1[2] * 0.07f + func_002B3DB0(1.0f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.05f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.4f) + 1.0f) * 0.02f;
            p->life = 70;
            p->colorDuration = 0;
            p->delay = func_002EFD78() % five;
            p->angularVelocity = func_002B3DB0(0.62831855f);
        }
        copy_vec_r(pos, src_pos);
    }
}
