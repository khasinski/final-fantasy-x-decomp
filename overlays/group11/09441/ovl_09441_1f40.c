#include "scene.h"

#include "ovl_resident.h"

static inline void add_angle(float *dst, float delta) {
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void func_01B01F40(P8Task *task) {
    float mat[4][4];
    float v0[4];
    float v1[4];
    SceneWork_09441 *base;
    TargetMotion_09441 *p;
    s32 i;

    if (func_0011ABB8() != 0) {
        return;
    }

    base = D_01B093A8;
    p = base->motion;
    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    i = 0;
    if (D_01B007C0.count > 0) {
        float *center = base->center;
        do {
            float r;

        if (p->delay > 0) {
            p->delay -= 1;
        } else {
            if (p->frames > 0) {
                float ratio = (float)(p->frames) / 500.0f;
                r = p->endRadius * (1.0f - ratio) + p->startRadius * ratio;
                p->frames -= 1;

                p->velocity[1] += p->acceleration[1];
                p->position[1] += p->velocity[1];
                p->angularVelocity += p->angularAcceleration;
                if (p->angularVelocity < -0.12566371f) {
                    p->angularVelocity = -0.12566371f;
                }
                add_angle(&p->angle, p->angularVelocity);
            } else {
                r = p->endRadius;
            }

            add_angle(&p->rotation[0], func_002B3DF8(0.015707964f) + 0.015707964f);
            add_angle(&p->rotation[1], -(func_002B3DB0(0.015707964f) + 0.09424778f));

            v0[2] = -r;
            func_002DD128(mat);
            func_002DD318(mat, mat, p->angle);
            func_002DCE08(v1, mat, v0);
            func_01B04B18(i, p->matrix, p->rotation);
            func_002DD998(p->matrix[0], p->matrix[0], p->scale[0]);
            func_002DD998(p->matrix[1], p->matrix[1], p->scale[1]);
            func_002DD998(p->matrix[2], p->matrix[2], p->scale[2]);

            {
                float *dst = p->matrix[3];
                __asm__ volatile("lqc2     $vf1, 0(%1)\n\t"
                                 "lqc2     $vf2, 0(%2)\n\t"
                                 "vadd.xyz $vf1, $vf1, $vf2\n\t"
                                 "sqc2     $vf1, 0(%0)"
                                 :
                                 : "r"(dst), "r"(center), "r"(v1)
                                 : "memory");
            }
            p->matrix[3][1] = p->position[1];
        }
            p++;
            i++;
        } while (i < D_01B007C0.count);
    }
}
