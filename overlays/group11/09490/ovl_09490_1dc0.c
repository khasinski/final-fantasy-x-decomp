#include "trail_scene.h"
#include "vu0.h"

extern s32 D_01B00938[];
extern s32 D_01B00948[];

void reels_elem_throw_flash_start(void) {
    TrailScene *work = D_01B0B398;
    TrailGroup *sub = &work->group;
    P8PObj *elem;
    s32 idx;

    if (sub->mode != 0) {
        particle_mgr_free(&D_01B0B2D0, sub->source);
    }
    idx = D_01B00938[sub->mode];
    elem = &work->objects[idx];
    particle_mgr_start(&D_01B0B2D0, elem, idx, 0, 0, 0, 0.2f);
    effect_caster_weapon_get_pos(elem->trans.f);
    *(elem->rot.f + 1) = work->yaw;
    elem->offset.v.y = 3.0f;
    elem->offset.v.z = -3.0f;
}

void reels_elem_hit_start(TrailFlight *obj, float *vec, s32 idx) {
    P8PObj *elem = &obj->impact;

    particle_mgr_start(&D_01B0B2D0, elem, D_01B00948[idx], 0, 0, particle_apply_damage, 0.2f);
    MMI_COPY_VEC_A3(elem->trans.f, obj->end);
    /* EE GCC allocates the object and impact pointers differently for named lanes. */
    *elem->rot.f = vec[0];
    *(elem->rot.f + 1) = vec[1];
    elem->param.chr = effect_target_get_chr_id(obj->target);
}
