#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    s32 w18;                /* 0x18 (24) */
    s32 w1C;                /* 0x1C (28) */
    u8 pad20[0x04];
    s32 w24;                /* 0x24 (36) */
    s32 w28;                /* 0x28 (40) */
    s32 w2C;                /* 0x2C (44) */
    u8 sub30[0x660];        /* 0x30 (48) */
    u8 sub690[0x20];        /* 0x690 (1680) */
    float v6B0[4];          /* 0x6B0 (1712) */
    u8 sub6C0[0x20];        /* 0x6C0 (1728) */
    float v6E0[4];          /* 0x6E0 (1760) */
    u8 pad6F0[0x60];
    u8 sub750[0x20];        /* 0x750 (1872) */
    s32 w770;               /* 0x770 (1904) */
    s32 w774;               /* 0x774 (1908) */
    s32 w778;               /* 0x778 (1912) */
    u8 pad77C[0x04];
    u8 sub780[0x2A0];       /* 0x780 (1920) */
    u8 subA20[0x200];       /* 0xA20 (2592) */
    u8 subC20[0x34];        /* 0xC20 (3104) */
    u8 bC54;                /* 0xC54 (3156) */
    u8 padC55[0x1F];
    u8 bC74;                /* 0xC74 (3188) */
} ObjA6C8;

extern u8 total_annihilation_bolt_task[];    /* 0x01B1A340 */
extern u8 g_sym_0af0[];     /* 0x01B00AF0 */
extern u8 g_sym_0b08[];     /* 0x01B00B08 */
extern u8 g_sym_08e0[];     /* 0x01B008E0 */
extern u8 g_sym_0b28[];     /* 0x01B00B28 */
extern void *g_ptr_2e0d4;   /* 0x01B2E0D4 */
extern u8 g_sym_2e0a8[];    /* 0x01B2E0A8 */
extern u8 g_sym_0650[];     /* 0x01B00650 */

extern void EgoTask_init(void *m);
extern void EgoTaskTag_push_back(void *m);
extern void func_01B261F0(void *m);
extern void func_01B27870(void *m);
extern void func_01B28CC0(void *m);
extern void func_01B2BC98(void *m);
extern void EgoThCst_init(void *m);

void total_annihilation_bolt_start(ObjA6C8 *s0, float *s7, void *a2, s32 s2, s32 t0, s32 t1, s32 t2, s32 t3, float f12)
{
    union {
        void *m[10];
        s32 i[10];
    } u0;
    void **p1;

    u0.m[0] = s0;
    u0.m[1] = total_annihilation_bolt_task;
    u0.m[2] = s0;
    EgoTask_init(u0.m);

    u0.m[0] = g_sym_0af0;
    u0.m[1] = s0;
    EgoTaskTag_push_back(u0.m);

    u0.m[0] = s0->sub690;
    u0.m[1] = g_sym_0b08;
    func_01B261F0(u0.m);

    sceVu0CopyVector(s0->v6B0, s7);
    s0->v6B0[3] = 1.0f;

    u0.m[0] = s0->sub750;
    u0.m[1] = g_sym_0b08;
    func_01B27870(u0.m);

    s0->w770 = 0;
    s0->w774 = s2 * t0;
    s0->w778 = 0;

    u0.m[0] = s0->sub6C0;
    u0.m[1] = g_sym_0b08;
    func_01B261F0(u0.m);

    {
        float f = f12 * 0.7f;
        void *s8e0 = g_sym_08e0;
        *(volatile float *)&s0->v6E0[2] = 1.0f;
        p1 = u0.m + 4;
        *(void *volatile *)&u0.m[4] = s0->sub780;
        s0->v6E0[1] = 1.0f;
        s0->v6E0[0] = 1.0f;
        s0->v6E0[3] = f;
        p1[1] = g_sym_0b08;
        p1[2] = s8e0;
        u0.m[7] = s0->sub690;
        u0.m[8] = s0->sub750;
        u0.m[9] = s0->sub6C0;
        func_01B28CC0(p1);
    }

    u0.m[0] = s0->subA20;
    u0.m[1] = g_sym_0b28;
    u0.m[2] = s0->sub780;
    u0.m[3] = g_ptr_2e0d4;
    u0.m[4] = g_sym_2e0a8;
    u0.m[5] = (void *)2;
    func_01B2BC98(u0.m);

    KeThResHd_Init(s0->sub30, 1, 32);

    u0.m[0] = s0->subC20;
    u0.m[1] = g_sym_0b28;
    u0.m[2] = a2;
    u0.m[3] = s0->sub690;
    u0.m[4] = s0->sub30;
    u0.m[5] = g_sym_0650;
    u0.m[6] = s0->sub780;
    EgoThCst_init(u0.m);

    s0->bC54 |= 0x2C;
    s0->bC74 |= 1;
    s0->w2C = t3;
    s0->w1C = t2;
    s0->w28 = t1;
    s0->w24 = t0;
    s0->w18 = 0;
}
