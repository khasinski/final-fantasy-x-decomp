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
    float m00[4][4];
    float v40[4];
    Scene9688 *g = g_scene;
    TrailGroup *sub = &g->subA;
    SeededTrail *trail;

    if (sub->remaining > 0) {
        sub->remaining--;
    }
    trail = &sub->trail;
    effect_caster_weapon_get_pos(v40);
    if (sub->remaining <= 0) {
        if (sub->mode == 0 && trail->steps > 0) {
            trail->steps--;
            COPY_VEC(v40, sub->position);
        } else {
            effect_task_free(a0);
            return;
        }
    } else {
        reels_elem_spawn_particles(sub->mode, v40);
        COPY_VEC(sub->position, v40);
    }

    if (sub->mode == 0) {
        sceVu0UnitMatrix(m00);
        m00[2][2] = 0.2f;
        m00[1][1] = 0.2f;
        m00[0][0] = 0.2f;
        seeded_trail_draw_zbias(trail, m00, v40);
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
    TrailGroup *sub = &g->subA;

    if (sub->mode == 0) {
        reels_elem_fire_trail_init(&sub->trail);
    }
    if (sub->mode != 1) {
        sub->remaining = 0x71;
        effect_task_enqueue(effect_task_alloc(reels_elem_charge_trail_task));
    }
}

void reels_elem_throw_flash_start_free_all(void)
{
    Scene9688 *g = g_scene;
    TrailGroup *sub = &g->subA;
    s32 idx;
    P8PObj *it;
    float f;

    particle_mgr_free(&g_particle_mgr, sub->source);
    idx = g_elem_throw_flash_particle_ids[sub->mode];
    it = &g->items[idx];
    particle_mgr_start(&g_particle_mgr, it, idx, 0, 0, 0, 0.2f);
    effect_caster_weapon_get_pos(it->trans.f);
    it->rot.v.y = g->heading;
    it->offset.v.y = 3.0f;
    it->offset.v.z = -3.0f;
}
