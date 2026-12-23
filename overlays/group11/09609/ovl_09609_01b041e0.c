#include "scene.h"
#include "vu0.h"

extern void sceVu0UnitMatrix(float (*)[4]);
extern void reels_elem_spawn_particles(s32, float *);
extern void effect_caster_weapon_get_pos(float *);
extern void seeded_trail_init(SeededTrail *, ShapeAnimation *);
extern void seeded_trail_draw(SeededTrail *, float (*)[4], float *);

void reels_elem_charge_trail_task(P8Task *task) {
    float mat[4][4];
    float pos[4];
    FlightScene *base = g_scene;
    TrailGroup *blk = &base->group;
    SeededTrail *sub;

    if (blk->remaining > 0) {
        blk->remaining--;
    }
    sub = &blk->trail;
    effect_caster_weapon_get_pos(pos);
    if (blk->remaining <= 0) {
        if (blk->mode == 0 && sub->steps > 0) {
            sub->steps--;
            MMI_COPY_VEC_A3(pos, blk->lastPosition);
        } else {
            effect_task_free(task);
            return;
        }
    } else {
        reels_elem_spawn_particles(blk->mode, pos);
        MMI_COPY_VEC_A3(blk->lastPosition, pos);
    }

    if (blk->mode == 0) {
        sceVu0UnitMatrix(mat);
        mat[2][2] = 0.2f;
        mat[1][1] = 0.2f;
        mat[0][0] = 0.2f;
        seeded_trail_draw(sub, mat, pos);
    }
}

void reels_elem_fire_trail_init(SeededTrail *sub) {
    seeded_trail_init(sub, *particle_mgr_get_shape_anim(&g_particle_mgr, 0xA));
    sub->steps = 0x10;
    sub->spacing = 1.0f;
    sub->endScale = 0.5f;
    sub->startColor.rgba[3] = 0x40;
}
