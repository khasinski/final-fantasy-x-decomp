#include "shared/battle/attack/paired_scene.h"
#include "shared/camera/effect_camera.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern Scene9654 *g_scene;
extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void zanmato_camera_init(void)
{
    Scene9654 *st = g_scene;
    EffectCamera *obj;
    u8 *dst;
    float *src;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, st->scene.heading);
    dst = (u8 *)obj->transform.m[3];
    src = st->scene.poses[0].position.f;
    MMI_COPY_VEC_A3(dst, src);
}
