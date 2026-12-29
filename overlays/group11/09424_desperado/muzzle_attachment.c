#include "shared/battle/effect_types.h"
#include "shared/draw/blur/blur_track.h"
#include "shared/math/vector_types.h"
#include "shared/particle/particle_shake.h"
#include "shared/battle/resident_api.h"
extern BlurTrack g_screen_blur;
extern ParticleShake g_screen_shake;

extern void effect_target_get_bone_pos(s32, s32, void *, void *);
extern void effect_target_get_bone_mtx_unscaled(s32, s32, void *);

void desperado_get_muzzle_pos(void *pos);
void desperado_get_muzzle_mtx(void *mtx);

void desperado_muzzle_attach_cb(P8PObj *muzzle)
{
    desperado_get_muzzle_mtx(muzzle->basis.matrix);
    desperado_get_muzzle_pos(&muzzle->trans);
    muzzle->mode = 2;
}

void desperado_blur_shake_reset(P8PObj *particle)
{
    g_screen_blur.start = 80;
    g_screen_blur.end = 0;
    g_screen_blur.duration = 16;
    g_screen_blur.remaining = 16;
    g_screen_shake.increment = 0.1f;
    g_screen_shake.phase = 0;
    g_screen_shake.remaining = 10;
}

void *desperado_get_actor_handle(void)
{
    return MsGetChrHandle(20);
}

void desperado_get_muzzle_pos(void *pos)
{
    Vec4 offset;

    offset.x = 500.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &offset, pos);
}

void desperado_get_muzzle_mtx(void *mtx)
{
    float m0[16];
    float m1[16];

    effect_target_get_bone_mtx_unscaled(-1, 6, m1);
    sceVu0UnitMatrix(m0);
    sceVu0RotMatrixY(m0, m0, -1.5707964f);
    sceVu0MulMatrix(mtx, m1, m0);
}
