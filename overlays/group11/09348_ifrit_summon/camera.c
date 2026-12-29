#include "shared/camera/effect_camera.h"
#include "shared/particle_part_scene.h"

#include "shared/battle/resident_api.h"
#include "vu0.h"
#include "shared/battle/effect_api.h"

extern PartScene9348 *g_scene_work;


void ifrit_summon_camera_init(void)
{
    PartScene9348 *s = g_scene_work;
    EffectCamera *p;

    effect_camera_init(0);
    p = effect_camera_get_slot(0);
    p->useTransform = 1;
    sceVu0UnitMatrix(p);
    sceVu0RotMatrixY(p, p, s->f1840);
    MMI_COPY_VEC_A3(p->transform.m[3], s->vec1540);
}
