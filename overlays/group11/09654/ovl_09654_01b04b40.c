#include "p8_types.h"

#include "ovl_resident.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

void zanmato_screen_overlay_sync_cam(P8PObj *particle)
{
    u8 m0[0x40];
    u8 m1[0x40];
    float v[4];
    P8Vec *basis = particle->basis.mtx;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(basis, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(particle->trans.f, basis, v);
    particle->trans.v.w = 1.0f;
}
