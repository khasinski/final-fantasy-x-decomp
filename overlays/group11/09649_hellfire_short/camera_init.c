#include "group11/09351_hellfire/particle_setup_draw.h"

#include "shared/battle/resident_api.h"
#include "vu0.h"
extern ParticleScene9649 *g_scene_work;
extern void effect_camera_init(int);
extern ParticleMeshTransform *effect_camera_get_slot(int);

void hellfire_camera_init(void)
{
    ParticleScene9649 *scene = g_scene_work;
    ParticleMeshTransform *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->active = 1;
    sceVu0UnitMatrix(obj->matrix);
    sceVu0RotMatrixY(obj->matrix, obj->matrix, scene->heading);
    MMI_COPY_VEC_A3(obj->matrix[3], scene->front);
}
