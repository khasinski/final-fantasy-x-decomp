#include "trail_scene.h"

void reels_aurochs_throw_flash_start(void) {
    TrailScene *work = D_01B0B398;
    P8PObj *sub = &work->objects[2];

    particle_mgr_start(&D_01B0B2D0, sub, 2, 0, 0, 0, 0.1f);
    effect_caster_weapon_get_pos(sub->trans.f);
    sub->rot.v.x = 0.031415928f;
    sub->rot.v.y = work->yaw;
    sub->offset.v.y = 4.0f;
}
