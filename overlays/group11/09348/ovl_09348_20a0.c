#include "particle_part_scene.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

static inline void copy_vec_v1(void *dst, void *src) {
    void *d = dst;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(d), "r"(src)
                     : "$7", "memory");
}

extern PartScene9348 *D_01B0AB88;
extern s32 D_01B0AB7C;
extern s32 D_01B0AB5C;

void fn_01b03990(s32, float *, s32);
float fn_01b03868(s32);
void fn_01b04c00(s32, void *);
void fn_01b05180(s32, void *, void *);
void fn_01b046f8(s32, s32);
void fn_01b04658(s32, s32);
void fn_01b070e8(void *, void *, void *);

void ovl_09348_20a0(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    PartScene9348 *s1 = D_01B0AB88;

    fn_01b03990(0, v0, 0);
    copy_vec(s1->vec1570, v0);
    v1[0] = 0.0f;
    v1[1] = fn_01b03868(0);
    {
        void *p = s1->vec1530;
        v1[2] = 0.0f;
        copy_vec(p, v1);
    }
    copy_vec(s1->vec1540, v0);
    fn_01b04c00(0, s1->buf14B0);
    fn_01b05180(0, s1->buf14B0, v1);
    copy_vec(s1->vec14E0, s1->vec1540);
    copy_vec_v1(s1->vec1550, v1);
    copy_vec(s1->vec1560, v0);
    s1->vec1560[1] += 47.0f;
    {
        u8 *b14f0;
        b14f0 = s1->buf14F0;
        fn_01b04c00(-1, b14f0);
        fn_01b05180(-1, b14f0, v1);
    }
    copy_vec(s1->vec1520, s1->vec1560);
    fn_01b046f8(-1, 1);
    fn_01b04658(-1, 0);
    s1->f1840 = v1[1];
    copy_vec(s1->vec1580, s1->vec1540);
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = -5.0f;
    fn_01b070e8(v1, s1->vec1580, v2);
    s1->finished = 0;
    D_01B0AB5C = 1;
    D_01B0AB7C = 1;
}
