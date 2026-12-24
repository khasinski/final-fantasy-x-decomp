#include "vu0.h"
#include "scene.h"
#include "externs.h"

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern s32 g_elem_throw_flash_particle_ids[];

extern void sceVu0UnitMatrix(float (*m)[4]);
extern void seeded_trail_draw_zbias(SeededTrail *a0, float (*m)[4], float *v);
extern void seeded_trail_init(SeededTrail *a0, ShapeAnimation *tex);

void reels_elem_charge_trail_task(P8Task *a0)
{
    float basis[4][4];
    float position[4];
    Scene9688 *g = g_scene;
    TrailGroup *group = &g->elem;
    SeededTrail *trail;

    if (group->remaining > 0) {
        group->remaining--;
    }
    trail = &group->trail;
    effect_caster_weapon_get_pos(position);
    if (group->remaining <= 0) {
        if (group->mode == 0 && trail->steps > 0) {
            trail->steps--;
            COPY_VEC(position, group->position);
        } else {
            effect_task_free(a0);
            return;
        }
    } else {
        reels_elem_spawn_particles(group->mode, position);
        COPY_VEC(group->position, position);
    }

    if (group->mode == 0) {
        sceVu0UnitMatrix(basis);
        basis[2][2] = 0.2f;
        basis[1][1] = 0.2f;
        basis[0][0] = 0.2f;
        seeded_trail_draw_zbias(trail, basis, position);
    }
}

void reels_elem_fire_trail_init(SeededTrail *a0)
{
    ShapeAnimation *tex = *particle_mgr_get_shape_anim(&g_particle_mgr, 11);
    seeded_trail_init(a0, tex);
    a0->steps = 0x10;
    a0->spacing = 1.0f;
    a0->endScale = 0.5f;
    a0->startColor.rgba[3] = 0x40;
}

void reels_elem_charge_trail_start(void)
{
    Scene9688 *g = g_scene;
    TrailGroup *group = &g->elem;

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
    Scene9688 *g = g_scene;
    TrailGroup *group = &g->elem;
    s32 idx;
    P8PObj *it;
    float f;

    particle_mgr_free(&g_particle_mgr, group->source);
    idx = g_elem_throw_flash_particle_ids[group->mode];
    it = &g->items[idx];
    particle_mgr_start(&g_particle_mgr, it, idx, 0, 0, 0, 0.2f);
    effect_caster_weapon_get_pos(it->trans.f);
    it->rot.v.y = g->heading;
    it->offset.v.y = 3.0f;
    it->offset.v.z = -3.0f;
}
