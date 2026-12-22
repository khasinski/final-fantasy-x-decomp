#include "effect_camera.h"
#include "scene.h"

#include "vector_ops.h"
#include "ovl_resident.h"
extern Scene9642 *D_01B09148;

extern void func_01B06430(int);
extern EffectCamera *func_01B06760(int);

void func_01B01358(void)
{
    Scene9642 *w = D_01B09148;
    EffectCamera *o;

    func_01B06430(0);
    o = func_01B06760(0);
    o->useTransform = 1;
    sceVu0UnitMatrix(o);
    sceVu0RotMatrixY(o, o, w->heading);
    copy_vec4_a3(o->transform.m[3], w->poses[0].position.f);
}
