#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

extern PARTICLE_SCENE *EFFECT;
extern P8PppMgr RESOURCES[];

extern ShapeAnimation **GET_ANIMATION(P8PppMgr *a0, s32 a1);
extern float GET_HEIGHT(s32 a0);
extern void GET_JOINT(s32 a0, s32 a1, s32 a2, float *a3);
extern void func_002DD128(float (*m)[4]);
extern void ROTATE_MATRIX(float (*m)[4], float *v);
extern void func_002DD270(float (*dst)[4], float (*src)[4], float a0);
extern void func_002DD318(float (*dst)[4], float (*src)[4], float a0);
extern void func_002DCE38(float (*dst)[4], float (*a1)[4], float (*a2)[4]);
extern void func_002DCE08(float *dst, float (*m)[4], float *src);
extern AnimatedParticleSlot *ALLOC_SLOT(void);
extern void PLAY_SHAPE(ShapePlayer *, ShapeAnimation *);
extern float func_002B3DB0(float a0);

void EMIT_JOINT(void)
{
    float matrix[4][4];
    float joint11[4];
    float joint37[4];
    float delta[4];
    float offset[4];
    float points[2][4];
    PARTICLE_SCENE *scene = EFFECT;
    Emitter *emitter = &scene->emitter;
    ShapeAnimation *animation;
    float heightLimit;
    float (*point)[4];
    s32 i;

    GET_JOINT(-1, 0x11, 0, joint11);
    GET_JOINT(-1, 0x37, 0, joint37);

    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vsub.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%2)"
                     :
                     : "r"(joint11), "r"(joint37), "r"(delta)
                     : "memory");

    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%2)"
                     :
                     : "r"(joint37), "r"(delta), "r"(emitter->position)
                     : "memory");

    emitter->position[1] -= 3.0f;
    func_002DD128(emitter->matrix);
    ROTATE_MATRIX(emitter->matrix, emitter->rotation);
    emitter->matrix[3][2] = -100.0f;
    wrap_angle(&emitter->orbitAngle, 0.0017453293f);

    func_002DD128(matrix);
    func_002DD270(matrix, matrix, emitter->orbitAngle);
    func_002DCE38(emitter->matrix, emitter->matrix, matrix);
    emitter->matrix[3][2] = 0.0f;

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = -40.0f;
    offset[3] = 1.0f;
    func_002DCE08(offset, emitter->matrix, offset);

    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(emitter->position), "r"(offset)
                     : "memory");

    animation = *GET_ANIMATION(RESOURCES, ANIMATION_ID);
    heightLimit = GET_HEIGHT(-1) - 1.0f;
    GET_JOINT(-1, 0x92, 0, points[0]);
    GET_JOINT(-1, 0xA3, 0, points[1]);

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;
    point = points;
    for (i = 0; i < JOINT_COUNT; point++, i++) {
        AnimatedParticleSlot *p = ALLOC_SLOT();
        if (p == 0) {
            break;
        }
        PLAY_SHAPE(&p->animation, animation);
        func_002DD128(matrix);
        func_002DD318(matrix, matrix, func_002B3DB0(3.1415927f));
        offset[2] = func_002B3DB0(10.0f);
        func_002DCE08(delta, matrix, offset);
        COPY_VEC(p->pos, *point);
        p->pos[0] += delta[0];
        p->pos[1] += func_002B3DB0(1.0f);
        p->pos[2] += delta[2];
        p->velocity[0] = func_002B3DB0(0.2f);
        p->velocity[1] = func_002B3DB0(0.1f) + -0.3f;
        p->velocity[2] = func_002B3DB0(0.2f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0001f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
        p->life = 0x20;
        p->colorDuration = 0x10;
        p->colorFrame = -0x10;
        p->startColor.rgba[3] = 0x40;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
        if (p->pos[1] > heightLimit) {
            p->pos[1] = heightLimit - 1.0f;
        }
    }

    emitter->countdown--;
    if (emitter->countdown == 0) {
        s32 duration = 30;
        emitter->phase = 1;
        emitter->countdown = duration;
        delta[0] = (scene->origin[0] - emitter->position[0]) / 29.0f;
#ifdef LOWERED_ORIGIN
        delta[1] = (scene->origin[1] - 20.0f - emitter->position[1]) / 29.0f;
#else
        delta[1] = (scene->origin[1] - emitter->position[1]) / 29.0f;
#endif
        delta[2] = (scene->origin[2] - emitter->position[2]) / 29.0f;
        emitter->velocity[0] = delta[0] + delta[0];
        emitter->velocity[1] = delta[1] + delta[1];
        emitter->velocity[2] = delta[2] + delta[2];
        emitter->velocity[3] = 0.0f;
        emitter->acceleration[0] = (delta[0] * -2.0f) / 29.0f;
        emitter->acceleration[1] = (delta[1] * -2.0f) / 29.0f;
        {
#ifdef LOWERED_ORIGIN
            /* DEBT(REG): Keep the Z step in $f0 while adjusting vertical motion. */
            register float dz __asm__("$f0") = delta[2];
#else
            float dz = delta[2];
#endif
            emitter->acceleration[2] = (dz * -2.0f) / 29.0f;
        }
        emitter->acceleration[3] = 0.0f;
#ifdef LOWERED_ORIGIN
        emitter->velocity[1] += -5.5172415f;
        emitter->acceleration[1] += 0.39408869f;
#endif
    }
}
