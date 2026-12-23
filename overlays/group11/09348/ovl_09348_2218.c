#include "effect_camera.h"
#include "particle_part_scene.h"

#include "ovl_resident.h"
#include "vu0.h"

extern PartScene9348 *D_01B0AB88;

extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void ifrit_summon_camera_init(void)
{
    PartScene9348 *s = D_01B0AB88;
    EffectCamera *p;

    effect_camera_init(0);
    p = effect_camera_get_slot(0);
    p->useTransform = 1;
    sceVu0UnitMatrix(p);
    sceVu0RotMatrixY(p, p, s->f1840);
    MMI_COPY_VEC_A3(p->transform.m[3], s->vec1540);
}
