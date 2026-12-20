#include "scene.h"
#include "vu0.h"
#include "externs.h"

#define COPY_VEC4(dst, src) { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    MMI_COPY_SQ_A3(dst); \
}

#define COPY_VEC4_BOTH(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

extern float D_01B004C0[][4];
extern float D_01B004F0[][4];
extern float D_01B00520[][4];
extern float D_01B00530[][4];

extern void func_01B02A30(int, float *, int);

void func_01B013C0(TargetMotion_09492 *s2)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    float v4[4];
    float v5[4];
    float *p3;
    float *p4;
    float *pv1;

    if (s2->preset != -2) {
        p3 = D_01B004C0[s2->preset];
        p4 = D_01B004F0[s2->preset];
    } else {
        p3 = D_01B00520[s2->alternate];
        p4 = D_01B00530[s2->alternate];
        v3[0] = 0.0f;
        v3[1] = func_01B02908(0);
        v3[2] = 0.0f;
        v3[3] = 0.0f;
        func_01B02A30(0, v4, 0);
        func_01B06188(v3, v4, p3);
        p3 = v4;
        func_01B02A30(0, v5, 0);
        func_01B06188(v3, v5, p4);
        p4 = v5;
    }

    pv1 = v1;
    if (s2->alternateSide != 0 && (s2->next & 1) == 0) {
        COPY_VEC4(pv1, p4);
    } else {
        COPY_VEC4(pv1, p3);
    }

    COPY_VEC4(v0, s2->pivot);
    {
        float one = 1.0f;
        float *a2 = pv1;
        float *a1 = v0;
        v1[3] = one;
        func_01B06080(v3, a1, a2);
        v3[0] = 0.0f;
        {
            float *p760 = s2->approach;
            float *pv2 = v2;
            /* DEBT(ORDER): Form the approach address before the temporary vector. */
            __asm__("" : "+r"(pv2) : "r"(pv2), "r"(p760) : "$2");
            v3[2] = 0.0f;
            v2[0] = p3[0] + (p4[0] - p3[0]) * 0.5f;
            v2[1] = p3[1] + (p4[1] - p3[1]) * 0.5f;
            v2[2] = p3[2] + (p4[2] - p3[2]) * 0.5f;
            v2[3] = one;
            COPY_VEC4_BOTH(p760, pv2);
        }
    }
    COPY_VEC4_BOTH(s2->destination, pv1);

    s2->initialRotation[0] = 0.0f;
    s2->initialRotation[1] = func_01B02908(-1);
    {
        float *p730 = s2->targetRotation;
        s2->initialRotation[2] = 0.0f;
        s2->initialRotation[3] = 0.0f;
        COPY_VEC4_BOTH(p730, v3);
    }

    func_01B02A30(0, pv1, 0);
    func_01B06080(v3, v0, pv1);
    if (s2->targetRotation[1] <= func_01B06358(s2->targetRotation[1], v3[1])) {
        s2->side = 0;
    } else {
        s2->side = 1;
    }
}
