#include "common.h"

#include "shared/battle/resident_api.h"
#include "slice_api.h"

void zanmato_screen_slash_sync_cam(P8PObj *particle)
{
    float screen_mtx[4][4];
    float camera_mtx[4][4];
    float offset[4];
    P8Vec *basis = particle->basis.mtx;
    float scale;

    effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
    sceVu0InversMatrix(basis, camera_mtx);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 5.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(particle->trans.f, basis, offset);
    particle->trans.v.w = 1.0f;
    scale = effect_camera_get_depth_scale() * 0.0018f;
    particle->scale.v.w = scale;
    particle->scale.v.z = scale;
    particle->scale.v.y = scale;
    particle->scale.v.x = scale;
}
