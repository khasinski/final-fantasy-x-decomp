#include "common.h"

#include "shared/battle/resident_api.h"
#include "slice_api.h"

void zanmato_screen_slash_diag_sync_cam(P8PObj *particle)
{
    float screen_mtx[4][4];
    float matrix[4][4];         /* the camera, then the turn of the slash */
    float offset[4];
    P8Vec *basis = particle->basis.mtx;
    float scale;

    effect_copy_screen_camera_mtx(screen_mtx, matrix);
    sceVu0InversMatrix(basis, matrix);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 5.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(particle->trans.f, basis, offset);
    particle->trans.v.w = 1.0f;
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixZ(matrix, matrix, 0.8796459436416626f);
    sceVu0MulMatrix(basis, basis, matrix);
    scale = effect_camera_get_depth_scale() * 0.0018f;
    particle->scale.v.w = scale;
    particle->scale.v.z = scale;
    particle->scale.v.y = scale;
    particle->scale.v.x = scale;
}
