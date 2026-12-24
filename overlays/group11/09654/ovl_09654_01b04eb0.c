#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

void zanmato_screen_slash_sync_cam(P8PObj *particle)
{
    u8 m0[0x40];
    u8 m1[0x40];
    float v[4];
    P8Vec *basis = particle->basis.mtx;
    float s;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(basis, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(particle->trans.f, basis, v);
    particle->trans.v.w = 1.0f;
    s = effect_camera_get_depth_scale() * 0.0018f;
    particle->scale.v.w = s;
    particle->scale.v.z = s;
    particle->scale.v.y = s;
    particle->scale.v.x = s;
}
