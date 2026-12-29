#include "shared/target/target_list_scene.h"

void effect_apply_damage(int, int);

void *particle_mgr_get_resource(SceneResource *r, int i)
{
    return &r->records[i];
}

struct ShapeAnimation **particle_mgr_get_shape_anim(SceneResource *r, int i)
{
    return &r->values[i];
}

void effect_apply_damage_all(P8PObj *obj)
{
    (void)obj;
    effect_apply_damage(-5, 0);
}

void effect_apply_damage_all_no_motion(void)
{
    effect_apply_damage(-5, 2);
}

void particle_apply_damage(SceneParticle *p)
{
    effect_apply_damage(p->chr, 0);
}

void particle_apply_hit_motion_only(SceneParticle *p)
{
    effect_apply_damage(p->chr, 8);
}
