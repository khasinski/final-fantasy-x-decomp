#include "particle_draw_setup.h"

#include "ovl_resident.h"
#include "vu0.h"
extern ParticleScene9649 *D_01B0B1F8;
extern void func_01B083F0(int);
extern ParticleMeshTransform *func_01B08720(int);

void func_01B019D0(void)
{
    ParticleScene9649 *scene = D_01B0B1F8;
    ParticleMeshTransform *obj;

    func_01B083F0(0);
    obj = func_01B08720(0);
    obj->active = 1;
    sceVu0UnitMatrix(obj->matrix);
    sceVu0RotMatrixY(obj->matrix, obj->matrix, scene->heading);
    MMI_COPY_VEC_A3(obj->matrix[3], scene->front);
}
