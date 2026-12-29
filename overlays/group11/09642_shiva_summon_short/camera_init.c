#include "shared/camera/effect_camera.h"
#include "scene_work.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
extern Scene9642 *g_scene_work;

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void shiva_summon_camera_init(void)
{
    Scene9642 *work = g_scene_work;
    EffectCamera *camera;

    effect_camera_init(0);
    camera = effect_camera_get_slot(0);
    camera->useTransform = 1;
    sceVu0UnitMatrix(camera);
    sceVu0RotMatrixY(camera, camera, work->heading);
    copy_vec4_a3(camera->transform.m[3], work->poses[0].position.f);
}
