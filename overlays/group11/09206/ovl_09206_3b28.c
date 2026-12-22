#include "effect_camera.h"
#include "three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
extern MeshEffect09206 *D_01B0C888;
extern void func_01B098B8(int);
extern EffectCamera *func_01B09BE8(int);

void func_01B03B28(void)
{
    MeshEffect09206 *w = D_01B0C888;
    EffectCamera *o;
    func_01B098B8(0);
    o = func_01B09BE8(0);
    o->useTransform = 1;
    sceVu0UnitMatrix(o);
    sceVu0RotMatrixY(o, o, w->heading);
    copy_vec(&o->transform.m[3], &w->poses[0].position);
}
