#include "vu0.h"
#include "scene.h"
#include "externs.h"

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern s32 g_elem_throw_flash_particle_ids[];

extern void sceVu0UnitMatrix(float (*m)[4]);
extern void seeded_trail_draw_zbias(SeededTrail *trail, float (*m)[4], float *v);
extern void seeded_trail_init(SeededTrail *trail, ShapeAnimation *tex);

void reels_elem_charge_trail_task(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    SeededTrail *trail;

    if (group->remaining > 0) {
        group->remaining--;
    }
    trail = &group->trail;
    effect_caster_weapon_get_pos(pos);
    if (group->remaining <= 0) {
        if (group->mode == 0 && trail->steps > 0) {
            trail->steps--;
            COPY_VEC(pos, group->lastPosition);
        } else {
            effect_task_free(task);
            return;
        }
    } else {
        reels_elem_spawn_particles(group->mode, pos);
        COPY_VEC(group->lastPosition, pos);
    }

    if (group->mode == 0) {
        sceVu0UnitMatrix(basis);
        basis[2][2] = 0.2f;
        basis[1][1] = 0.2f;
        basis[0][0] = 0.2f;
        seeded_trail_draw_zbias(trail, basis, pos);
    }
}

void reels_elem_fire_trail_init(SeededTrail *trail)
{
    ShapeAnimation *animation = *particle_mgr_get_shape_anim(&g_particle_mgr, 11);
    seeded_trail_init(trail, animation);
    trail->steps = 0x10;
    trail->spacing = 1.0f;
    trail->endScale = 0.5f;
    trail->startColor.rgba[3] = 0x40;
}

void reels_elem_charge_trail_start(void)
{
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;

    if (group->mode == 0) {
        reels_elem_fire_trail_init(&group->trail);
    }
    if (group->mode != 1) {
        group->remaining = 0x71;
        effect_task_enqueue(effect_task_alloc(reels_elem_charge_trail_task));
    }
}

void reels_elem_throw_flash_start_free_all(void)
{
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    s32 id;
    P8PObj *object;

    particle_mgr_free(&g_particle_mgr, group->source);
    id = g_elem_throw_flash_particle_ids[group->mode];
    object = &scene->objects[id];
    particle_mgr_start(&g_particle_mgr, object, id, 0, 0, 0, 0.2f);
    effect_caster_weapon_get_pos(object->trans.f);
    object->rot.v.y = scene->yaw;
    object->offset.v.y = 3.0f;
    object->offset.v.z = -3.0f;
}
