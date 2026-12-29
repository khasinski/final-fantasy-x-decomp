#include "shared/battle/overdrive/shot_scene_resources.h"

void reels_aurochs_throw_flash_start(void) {
    TrailScene *work = g_scene;
    P8PObj *sub = &work->objects[2];

    particle_mgr_start(&g_particle_mgr, sub, 2, 0.1f, 0, 0, 0);
    effect_caster_weapon_get_pos(sub->trans.f);
    sub->rot.v.x = 0.031415928f;
    sub->rot.v.y = work->yaw;
    sub->offset.v.y = 4.0f;
}
