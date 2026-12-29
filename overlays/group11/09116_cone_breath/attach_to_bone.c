#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_types.h"

extern void effect_target_get_bone_mtx_unscaled(int, int, void *);

void cone_breath_attach_bone16_cb(P8PObj *effect)
{
    P8Vec rotation[4];
    P8Vec transform[4];
    P8Vec origin;
    P8Vec offset;
    P8Vec *saved;
    P8Vec *delta;

    sceVu0UnitMatrix(rotation[0].f);
    sceVu0RotMatrixX(rotation[0].f, rotation[0].f, 0.87266463f);
    sceVu0RotMatrixY(rotation[0].f, rotation[0].f, -1.5707964f);
    effect_target_get_bone_mtx_unscaled(-1, 16, transform);
    sceVu0MulMatrix(transform, transform, rotation);
    saved = &origin;
    {
        P8Vec *source = &transform[3];
        MMI_COPY_VEC_A3(&saved->q, &source->q);
    }
    offset.f[0] = 0.0f;
    offset.f[1] = 2.0f;
    offset.f[2] = -2.0f;
    offset.f[3] = 1.0f;
    delta = &offset;
    transform[3].f[0] = transform[3].f[1] = transform[3].f[2] = offset.f[0];
    sceVu0ApplyMatrix(delta, transform, delta);
    VU0_ADD_XYZ_SRC_FIRST(effect->trans.f, saved, delta);
}
