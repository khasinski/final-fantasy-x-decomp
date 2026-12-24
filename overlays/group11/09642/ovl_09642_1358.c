#include "effect_camera.h"
#include "scene.h"

#include "vector_ops.h"
#include "ovl_resident.h"
extern Scene9642 *g_scene_work;

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void shiva_summon_camera_init(void)
{
    Scene9642 *w = g_scene_work;
    EffectCamera *o;

    effect_camera_init(0);
    o = effect_camera_get_slot(0);
    o->useTransform = 1;
    sceVu0UnitMatrix(o);
    sceVu0RotMatrixY(o, o, w->heading);
    copy_vec4_a3(o->transform.m[3], w->poses[0].position.f);
}
