#include "vu0.h"

#include "ovl_resident.h"
typedef union {
    float vector[4];
    u_long128 quad;
} QuadVector;

typedef struct {
    u8 pad00[0xD0];
    float attachment[4];
} AttachmentEffect;

extern void effect_target_get_bone_mtx_unscaled(int, int, void *);

void cone_breath_attach_bone16_cb(AttachmentEffect *effect)
{
    QuadVector rotation[4];
    QuadVector transform[4];
    QuadVector origin;
    QuadVector offset;
    QuadVector *saved;
    QuadVector *delta;

    sceVu0UnitMatrix(rotation[0].vector);
    sceVu0RotMatrixX(rotation[0].vector, rotation[0].vector, 0.87266463f);
    sceVu0RotMatrixY(rotation[0].vector, rotation[0].vector, -1.5707964f);
    effect_target_get_bone_mtx_unscaled(-1, 16, transform);
    sceVu0MulMatrix(transform, transform, rotation);
    saved = &origin;
    {
        QuadVector *source = &transform[3];
        MMI_COPY_VEC_A3(&saved->quad, &source->quad);
    }
    offset.vector[0] = 0.0f;
    offset.vector[1] = 2.0f;
    offset.vector[2] = -2.0f;
    offset.vector[3] = 1.0f;
    delta = &offset;
    transform[3].vector[0] = transform[3].vector[1] = transform[3].vector[2] = offset.vector[0];
    sceVu0ApplyMatrix(delta, transform, delta);
    VU0_ADD_XYZ_SRC_FIRST(effect->attachment, saved, delta);
}
