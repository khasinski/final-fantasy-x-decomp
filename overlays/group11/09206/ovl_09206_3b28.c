#include "effect_camera.h"
#include "three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
extern MeshEffect09206 *g_scene_work;
extern void effect_camera_init(int);
extern EffectCamera *effect_camera_get_slot(int);

void shiva_summon_camera_init(void)
{
    MeshEffect09206 *w = g_scene_work;
    EffectCamera *o;
    effect_camera_init(0);
    o = effect_camera_get_slot(0);
    o->useTransform = 1;
    sceVu0UnitMatrix(o);
    sceVu0RotMatrixY(o, o, w->heading);
    copy_vec(&o->transform.m[3], &w->poses[0].position);
}
