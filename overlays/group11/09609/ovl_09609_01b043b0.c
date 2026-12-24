#include "scene.h"

extern s32 g_elem_throw_flash_particle_ids[];

extern void effect_caster_weapon_get_pos(float *);

void reels_elem_throw_flash_start_free_all(void) {
    FlightScene *work = g_scene;
    TrailGroup *blk = &work->group;
    s32 id;
    P8PObj *item;

    particle_mgr_free(&g_particle_mgr, blk->source);
    id = g_elem_throw_flash_particle_ids[blk->mode];
    item = &work->objects[id];
    particle_mgr_start(&g_particle_mgr, item, id, 0, 0, 0, 0.2f);
    effect_caster_weapon_get_pos(item->trans.f);
    item->rot.v.y = work->yaw;
    item->offset.v.y = 3.0f;
    item->offset.v.z = -3.0f;
}
