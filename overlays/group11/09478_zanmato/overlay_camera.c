#include "shared/battle/effect_types.h"

#include "shared/battle/resident_api.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

void zanmato_screen_overlay_sync_cam(P8PObj *particle)
{
    float screen_mtx[4][4];
    float camera_mtx[4][4];
    float offset[4];
    P8Vec *basis = particle->basis.mtx;

    effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
    sceVu0InversMatrix(basis, camera_mtx);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 5.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(particle->trans.f, basis, offset);
    particle->trans.v.w = 1.0f;
}
