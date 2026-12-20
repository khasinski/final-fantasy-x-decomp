#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x720];
    float v720[4];
    float v730[4];
    u8 pad740[0x10];
    float v750[4];
    float v760[4];
    u8 pad770[0x30];
    float v7A0[4];
    u8 pad7B0[0x1A0];
    float f950;
    s32 w950;
    s32 w954;
    s32 w958;
    u8 pad95C[0x10];
    s32 w96C;
    s32 w970;
    s32 w974;
    u8 pad978[0x8];
    u8 b980[1];
} State9435_1790;

#define COPY_VEC4(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

#define COPY_VEC4_B(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

#define ADD7(x) ({ float _r = (x); float _s = 7.0f; __asm__("" : "+f"(_s) : "f"(_r)); _r = _r + _s; _r; })
#define SP_OFF(off) ({ register u8 *_sp __asm__("$29"); __asm__("" : "=r"(_sp)); (float *)(_sp + (off)); })

extern void func_01B010F8(float *, float *, float *, float);
extern void func_01B01518(State9435_1790 *);
extern void func_01B02BD8(int, float *, int);
extern float func_01B02F48(int);
extern void func_01B03F98(float *);
extern void func_01B06330(float *, float *, float *);
extern float func_01B06410(float *, float *);

void func_01B01790(State9435_1790 *s1)
{
    float vec0[4];
    float vec1[4];
    float vec2[4];
    float vec3[4];
    float vec4[4];
    float vec5[4];
    float vec6[4];
    float vec7[4];
    float vec8[4];
    /* DEBT(FAKE): saved register pinning and scheduling barriers for exact match */
    register int s2 __asm__("$18");
    int flag;
    float *pvec1;
    register float *pvec4 __asm__("$20");

    if (s1->w96C != -1) {
        func_01B01518(s1);
        return;
    }

    if (s1->w954 >= s1->w958) {
        s2 = s1->b980[s1->w954 - 1];
    } else {
        s2 = s1->b980[s1->w954];
    }

    COPY_VEC4(vec0, s1->v7A0);
    pvec1 = vec1;
    func_01B02BD8(s2, pvec1, 0);
    pvec4 = vec4;
    func_01B06228(pvec4, vec0, pvec1);
    vec4[0] = 0.0f;
    vec4[2] = 0.0f;

    if (s1->w954 + 1 < s1->w958) {
        int next = s1->b980[s1->w954 + 1];
        if (s2 != next) {
            double diff;
            func_01B02BD8(next, vec3, 0);
            func_01B06228(vec5, vec0, vec3);
            vec5[1] = func_01B06500(vec4[1], vec5[1]);
            diff = (double)(vec5[1] - vec4[1]);
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff < 0.3490658700466156) {
                if (vec4[1] <= vec5[1]) {
                    s1->w950 = 0;
                } else {
                    s1->w950 = 1;
                }
            } else {
                if (vec4[1] <= vec5[1]) {
                    s1->w950 = 1;
                } else {
                    s1->w950 = 0;
                }
            }
        } else if (s1->w954 == 0) {
            int r = func_001ACEA0() & 1;
            if (r == 0) {
                s1->w950 = 1;
            } else {
                s1->w950 = 0;
            }
        }
    } else if (s1->w954 == 0) {
        if ((func_001ACEA0() & 1) == 0) {
            s1->w950 = 1;
        } else {
            s1->w950 = 0;
        }
    }

    {
        float *pvec2_0 = vec2;
        register float *pvec2 __asm__("$23") = pvec2_0;
        float *pvec6;
        register float *pvec7 __asm__("$21");
        COPY_VEC4_B(pvec2, pvec1);
        {
            float d = ADD7(func_01B02F48(s2));
            if (s1->w950 != 0) {
                d = -d;
            }
            vec6[0] = d;
            {
                float one = 1.0f;
                __asm__ volatile("" : "+r"(pvec2), "+f"(one));
                pvec6 = vec6;
                vec6[1] = 0.0f;
                {
                    float *a0 = pvec4;
                    __asm__ volatile("" : "+r"(a0) : "r"(pvec6));
                    vec6[3] = one;
                    {
                        float *a1 = pvec2;
                        vec6[2] = 0.0f;
                        __asm__("" : "+r"(pvec6) :  : "memory");
                        func_01B06330(a0, a1, pvec6);
                    }
                }
            }
        }

        __asm__("");
        flag = 0;
        __asm__("");
        pvec7 = vec7;
        func_01B03F98(pvec7);
        {
            int w974 = s1->w974;
            int _c1 = 1;
            __asm__("" : "+r"(_c1) : "r"(w974));
            if (w974 == _c1 && func_01B06410(pvec7, pvec2_0) > s1->f950) {
                float f20;
                COPY_VEC4(pvec2_0, pvec1);
                {
                    float d = ADD7(func_01B02F48(s2));
                    if (s1->w950 == 0) {
                        d = -d;
                    }
                    vec6[0] = d;
                    __asm__("");
                    f20 = 1.0f;
                    {
                        float *a0 = pvec4;
                        float *a1;
                        float *a2;
                        __asm__ volatile("" : "+r"(a0));
                        *(volatile float *)&vec6[1] = 0.0f;
                        a1 = pvec2;
                        *(volatile float *)&vec6[2] = 0.0f;
                        a2 = SP_OFF(0x60);
                        vec6[3] = f20;
                        func_01B06330(a0, a1, a2);
                    }
                }
                if (func_01B06410(pvec7, pvec2) > s1->f950) {
                    float dist;
                    COPY_VEC4(pvec2_0, pvec1);
                    {
                        register int a0_s2 __asm__("$4") = s2;
                        vec6[0] = 0.0f;
                        vec6[1] = 0.0f;
                        {
                            float r = func_01B02F48(a0_s2);
                            float s7 = 7.0f;
                            float *a0 = SP_OFF(0x40);
                            vec6[3] = f20;
                            __asm__("" : "+f"(s7) : "r"(a0));
                            vec6[2] = r + s7;
                            func_01B06330(a0, pvec2_0, pvec6);
                        }
                    }
                    {
                        float *a0 = SP_OFF(0x70);
                        float r;
                        float rad;
                        __asm__("");
                        r = func_01B06410(a0, pvec2_0);
                        rad = s1->f950;
                        dist = r;
                        if (dist > rad) {
                            func_01B010F8(vec8, vec0, pvec2_0, rad);
                            vec2[0] = vec8[0];
                            vec2[2] = vec8[2];
                            vec6[0] = 0.0f;
                            vec6[1] = 0.0f;
                            vec6[2] = 10.0f;
                            vec6[3] = f20;
                            func_01B06330(pvec4, pvec2_0, pvec6);
                        } else {
                            float ten = 10.0f;
                            float tmp = rad - ten;
                            if (dist > tmp) {
                                vec6[0] = 0.0f;
                                vec6[1] = 0.0f;
                                vec6[2] = ten;
                                vec6[3] = f20;
                                func_01B06330(pvec4, pvec2_0, pvec6);
                            }
                        }
                        flag = 1;
                    }
                } else {
                    if (s1->w950 == 0) {
                        s1->w950 = 1;
                    } else {
                        s1->w950 = 0;
                    }
                }
            }
        }

        COPY_VEC4_B(s1->v760, pvec2);
        if (flag == 0) {
            float f20;
            {
                float *a0 = pvec4;
                float *a2 = pvec2_0;
                f20 = 1.0f;
                func_01B06228(a0, vec0, a2);
            }
            {
                float *p750;
                p750 = s1->v750;
                {
                    float m32 = -32.0f;
                    {
                        float *a2 = vec6;
                        vec6[3] = f20;
                        {
                            float *a0 = pvec4;
                            vec6[2] = m32;
                            {
                                float *a1 = pvec2_0;
                                vec4[0] = 0.0f;
                                vec4[2] = 0.0f;
                                vec6[0] = 0.0f;
                                vec6[1] = 0.0f;
                                func_01B06330(a0, a1, a2);
                            }
                        }
                    }
                }
                COPY_VEC4_B(p750, pvec2_0);
                if (s1->w974 == 1) {
                    float r = func_01B06410(pvec7, pvec2_0);
                    float h100 = s1->f950;
                    float dist;
                    dist = r;
                    {
                        float *a0;
                        float *a1;
                        float *a2;
                        if (dist > h100) {
                            func_01B010F8(vec8, vec0, pvec2_0, h100);
                            {
                                float f2 = vec8[0];
                                float f1;
                                float ten;
                                a0 = SP_OFF(0x40);
                                f1 = vec8[2];
                                __asm__("" :  : "f"(f1));
                                a1 = p750;
                                ten = 10.0f;
                                __asm__("" : "+f"(ten), "+r"(a1) :  : "memory");
                                a2 = pvec6;
                                __asm__("" : "+r"(a2));
                                s1->v750[0] = f2;
                                s1->v750[2] = f1;
                                vec6[2] = ten;
                                vec6[3] = f20;
                                goto do_6188; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                        } else {
                            {
                                float ten = 10.0f;
                                float tmp = h100 - ten;
                                a0 = SP_OFF(0x40);
                                if (dist > tmp) {
                                vec6[2] = ten;
                                vec6[3] = f20;
                                __asm__("");
                                a1 = p750;
                                a2 = pvec6;
                            do_6188:
                                vec6[0] = 0.0f;
                                vec6[1] = 0.0f;
                                func_01B06330(a0, a1, a2);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            COPY_VEC4_B(s1->v750, pvec2_0);
        }
    }

    s1->v720[0] = 0.0f;
    s1->v720[1] = func_01B02AB0(-1);
    {
        float *p730 = s1->v730;
        s1->v720[3] = 0.0f;
        s1->v720[2] = 0.0f;
        COPY_VEC4_B(p730, pvec4);
    }
}
