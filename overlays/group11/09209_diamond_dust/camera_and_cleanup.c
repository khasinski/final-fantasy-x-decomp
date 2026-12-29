#include "shared/camera/effect_camera.h"
#include "diamond_dust_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern P8Targets g_targets;
extern DiamondDustScene *g_scene_work;

void diamond_dust_camera_init(void)
{
    DiamondDustScene *w = g_scene_work;
    EffectCamera *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj->transform.m);
    sceVu0RotMatrixY(obj->transform.m, obj->transform.m, w->casterYaw);
    copy_vec(&obj->transform.m[3][0], w->casterPos);
}

void diamond_dust_scene_cleanup(void)
{
    int i;

    effect_target_set_effect_level(-1, 1);
    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 1);
        effect_target_set_motion_speed(i, -1);
    }
    effect_camera_free();
}
