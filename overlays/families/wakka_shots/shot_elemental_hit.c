#include "shared/battle/overdrive/shot_scene_resources.h"
#include "vu0.h"

extern s32 g_elem_throw_flash_particle_ids[];
extern s32 g_elem_hit_particle_ids[];

void reels_elem_throw_flash_start(void) {
    TrailScene *work = g_scene;
    TrailGroup *sub = &work->group;
    P8PObj *elem;
    s32 idx;

    if (sub->mode != 0) {
        particle_mgr_free(&g_particle_mgr, sub->source);
    }
    idx = g_elem_throw_flash_particle_ids[sub->mode];
    elem = &work->objects[idx];
    particle_mgr_start(&g_particle_mgr, elem, idx, 0.2f, 0, 0, 0);
    effect_caster_weapon_get_pos(elem->trans.f);
    *(elem->rot.f + 1) = work->yaw;
    elem->offset.v.y = 3.0f;
    elem->offset.v.z = -3.0f;
}

void reels_elem_hit_start(TrailFlight *obj, float *vec, s32 idx) {
    P8PObj *elem = &obj->impact;

    particle_mgr_start(&g_particle_mgr, elem, g_elem_hit_particle_ids[idx], 0.2f, 0, 0, particle_apply_damage);
    MMI_COPY_VEC_A3(elem->trans.f, obj->end);
    /* EE GCC allocates the object and impact pointers differently for named lanes. */
    *elem->rot.f = vec[0];
    *(elem->rot.f + 1) = vec[1];
    elem->param.chr = effect_target_get_chr_id(obj->target);
}
