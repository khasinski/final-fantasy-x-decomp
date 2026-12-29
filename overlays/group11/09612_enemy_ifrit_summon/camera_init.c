#include "shared/camera/effect_camera.h"
#include "group11/09348_ifrit_summon/particle_part_scene.h"

#include "shared/battle/resident_api.h"
#include "vu0.h"

extern PartScene9612 *g_scene_work;

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void ifrit_summon_camera_init(void)
{
    PartScene9612 *s = g_scene_work;
    EffectCamera *p;

    effect_camera_init(0);
    p = effect_camera_get_slot(0);
    p->useTransform = 1;
    sceVu0UnitMatrix(p);
    sceVu0RotMatrixY(p, p, s->yaw);
    MMI_COPY_VEC_A3(p->transform.m[3], s->position);
}
