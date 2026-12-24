#include "scene.h"
#include "ovl_resident.h"

extern BahamutSummonWork *g_scene_work;

void effect_target_make_scale_rot_mtx(s32, void *, void *);
float bezier_eval_quad(float, float, float, float);

void bahamut_summon_lit_descent_step(void)
{
    BahamutSummonWork *w = g_scene_work;
    float mtx[4][4];
    float vec[4];
    float t;
    float val;
    s32 cnt;

    {
        float *p = &w->casterRot.f[1];
        float a = *p + 0.031415928f;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    effect_target_make_scale_rot_mtx(-1, &w->casterMtx, w->casterRot.f);

    {
        P8PObj *sub = &w->descentPartA;
        float y = sub->trans.v.y + 8.333333f;
        cnt = --w->lightCycleFrames;
        sub->trans.v.y = y;
        sub = &w->descentPartB;
        sub->trans.v.y += 8.333333f;
    }
    w->casterPos.f[1] += 8.333333f;

    if (cnt == 0) {
        sceVu0UnitMatrix(mtx);
        sceVu0RotMatrixY(mtx, mtx, op_random(3.1415927f));
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = op_random_p(10.0f) + 30.0f;
        vec[3] = 1.0f;
        sceVu0ApplyMatrix(vec, mtx, vec);
        w->lightCycleFrames = 40;
        w->lightPos[0] = w->casterPos.f[0] + vec[0];
        w->lightPos[1] = w->casterPos.f[1] + 50.0f;
        w->lightPos[2] = w->casterPos.f[2] + vec[2];
        w->lightPos[3] = 20.0f;
    }

    t = (float)w->lightCycleFrames / 40.0f;
    w->lightPos[1] = (w->casterPos.f[1] - 100.0f) * (1.0f - t) + (w->casterPos.f[1] + 100.0f) * t;
    val = bezier_eval_quad(0.0f, 1.0f, 0.0f, t);
    w->lightColor[2] = val;
    w->lightColor[1] = val;
    w->lightColor[0] = val;

    Sg_SetFocus(0, rand() % 0x8000);
    Sg_SetFocus(1, rand() % 0x8000);
}
