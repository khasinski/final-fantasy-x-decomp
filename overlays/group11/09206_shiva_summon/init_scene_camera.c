#include "shared/camera/effect_camera.h"
#include "shared/three_pass_mesh_state.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern MeshEffect09206 *g_scene_work;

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
