#include "common.h"

#include "blur_track.h"
#include "ovl_vec.h"
#include "particle_shake.h"
#include "ovl_resident.h"
extern BlurTrack D_01B08250;
extern ParticleShake D_01B08270;

extern void effect_target_get_bone_pos(s32, s32, void *, void *);
extern void effect_target_get_bone_mtx_unscaled(s32, s32, void *);

void desperado_get_muzzle_pos(void *a0);
void desperado_get_muzzle_mtx(void *a0);

void desperado_muzzle_attach_cb(u8 *a0)
{
    desperado_get_muzzle_mtx(a0 + 0x80);
    desperado_get_muzzle_pos(a0 + 0xD0);
    a0[0x126] = 2;
}

void desperado_blur_shake_reset(void)
{
    D_01B08250.start = 80;
    D_01B08250.end = 0;
    D_01B08250.duration = 16;
    D_01B08250.remaining = 16;
    D_01B08270.increment = 0.1f;
    D_01B08270.phase = 0;
    D_01B08270.remaining = 10;
}

void *desperado_get_actor_handle(void)
{
    return MsGetChrHandle(20);
}

void desperado_get_muzzle_pos(void *a0)
{
    Vec4 v;

    v.x = 500.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &v, a0);
}

void desperado_get_muzzle_mtx(void *a0)
{
    float m0[16];
    float m1[16];

    effect_target_get_bone_mtx_unscaled(-1, 6, m1);
    sceVu0UnitMatrix(m0);
    sceVu0RotMatrixY(m0, m0, -1.5707964f);
    sceVu0MulMatrix(a0, m1, m0);
}
