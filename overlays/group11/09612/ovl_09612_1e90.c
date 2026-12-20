#include "particle_part_scene.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

extern PartScene9612 *D_01B0A568;
extern s32 D_01B0A55C;

extern void func_01B03390(s32, float *, s32);
extern float func_01B03268(s32);
extern void func_01B04600(s32, void *);
extern void func_01B04B80(s32, void *, void *);
extern void func_01B040F8(s32, s32);
extern void func_01B04058(s32, s32);
extern void func_01B06AE8(void *, void *, void *);

void func_01B01E90(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    PartScene9612 *s;
    float *v1_p;

    s = D_01B0A568;
    func_01B03390(-1, v0, 0);
    copy_vec(s->vec1510, v0);
    v1[0] = 0.0f;
    v1[1] = func_01B03268(-1);
    {
        float *p14f0 = s->vec14F0;
        v1[2] = 0.0f;
        v1_p = v1;
        copy_vec(p14f0, v1_p);
    }
    copy_vec(s->vec1500, v0);
    func_01B04600(-1, s->buf14B0);
    func_01B04B80(-1, s->buf14B0, v1_p);
    copy_vec(s->vec14E0, s->vec1500);
    func_01B040F8(-1, 1);
    func_01B04058(-1, 0);

    s->f1800 = v1[1];
    copy_vec(s->vec1520, v0);
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = -5.0f;
    func_01B06AE8(v1_p, s->vec1520, v2);
    s->finished = 0;
    D_01B0A55C = 1;
}
