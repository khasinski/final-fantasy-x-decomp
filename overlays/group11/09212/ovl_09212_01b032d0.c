#include "common.h"

#include "ovl_resident.h"
typedef struct Ovl09212SubAF {
    u8 pad00[0x64];
    float f64;
    u8 pad68[0x5C];
    float fC4;
    u8 padC8[0xC];
    float fD4;
    u8 padD8[0x58];
} Ovl09212SubAF;

typedef struct Ovl09212Work_09212_01b032d0 {
    u8 pad00[0x720];
    Ovl09212SubAF s720;
    Ovl09212SubAF s850;
    u8 pad980[0x40];
    u8 f9C0[0x40];
    float fA00[4];
    u8 padA10[0x30];
    float fA40[4];
    u8 padA50[0x50];
    float fAA0[4];
    float fAB0[4];
    u8 padAC0[0x270C];
    s32 w31CC;
} Ovl09212Work_09212_01b032d0;

extern Ovl09212Work_09212_01b032d0 *D_01B0A8E8;

void effect_target_make_scale_rot_mtx(s32, void *, void *);
float bezier_eval_quad(float, float, float, float);

void bahamut_summon_lit_descent_step(void)
{
    Ovl09212Work_09212_01b032d0 *w = D_01B0A8E8;
    float mtx[4][4];
    float vec[4];
    float t;
    float val;
    s32 cnt;

    {
        float *p = &w->fAA0[1];
        float a = *p + 0.031415928f;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    effect_target_make_scale_rot_mtx(-1, w->f9C0, w->fAA0);

    {
        Ovl09212SubAF *sub = &w->s720;
        sub->fD4 += 8.333333f;
        cnt = --w->w31CC;
        sub = &w->s850;
        sub->fD4 += 8.333333f;
    }
    w->fAB0[1] += 8.333333f;

    if (cnt == 0) {
        sceVu0UnitMatrix(mtx);
        sceVu0RotMatrixY(mtx, mtx, op_random(3.1415927f));
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = op_random_p(10.0f) + 30.0f;
        vec[3] = 1.0f;
        sceVu0ApplyMatrix(vec, mtx, vec);
        w->w31CC = 40;
        w->fA40[0] = w->fAB0[0] + vec[0];
        w->fA40[1] = w->fAB0[1] + 50.0f;
        w->fA40[2] = w->fAB0[2] + vec[2];
        w->fA40[3] = 20.0f;
    }

    t = (float)w->w31CC / 40.0f;
    w->fA40[1] = (w->fAB0[1] - 100.0f) * (1.0f - t) + (w->fAB0[1] + 100.0f) * t;
    val = bezier_eval_quad(0.0f, 1.0f, 0.0f, t);
    w->fA00[2] = val;
    w->fA00[1] = val;
    w->fA00[0] = val;

    Sg_SetFocus(0, func_002EFD78() % 0x8000);
    Sg_SetFocus(1, func_002EFD78() % 0x8000);
}
