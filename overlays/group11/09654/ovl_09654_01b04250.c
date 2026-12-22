#include "paired_scene.h"
#include "effect_camera.h"
#include "vu0.h"

#include "ovl_resident.h"
extern Scene9654 *g_state_db20;
extern void g_fn_ae58(int);
extern EffectCamera *g_fn_b188(int);

void func_01B04250(void)
{
    Scene9654 *st = g_state_db20;
    EffectCamera *obj;
    u8 *dst;
    float *src;

    g_fn_ae58(0);
    obj = g_fn_b188(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, st->scene.heading);
    dst = (u8 *)obj->transform.m[3];
    src = st->scene.poses[0].position.f;
    MMI_COPY_VEC_A3(dst, src);
}
