#include "particle_part_scene.h"
#include "animated_particle_slot.h"

#include "vector_ops.h"
#include "ovl_resident.h"
extern u8 g_particle_mgr_cfg1;
extern u8 g_particle_mgr_cfg2;
extern PartScene9348 *g_scene_work;

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void ifrit_summon_spawn_rising_sparks(void) {
    float mat0[16];
    float mat1[16];
    float v80[4];
    float v90[4];
    PartScene9348 *s = g_scene_work;
    int i, j;

    sceVu0UnitMatrix(mat0);
    v90[0] = 0.0f;
    v90[1] = 0.0f;
    v90[3] = 1.0f;

    for (i = 0; i < 25; i++) {
        for (j = 0; j < 8; j++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            ShapeAnimation **tex;
            float r;
            if (p == 0) {
                break;
            }
            tex = particle_mgr_get_shape_anim(&g_particle_mgr_cfg1, 2);
            shape_player_init(&p->animation, *tex);
            copy_vec(p->pos, s->vec1560);
            p->pos[1] += op_random(20.0f) - 30.0f;
            r = op_random(3.14159274f);
            sceVu0RotMatrixY(mat1, mat0, r);
            v90[2] = op_random(25.0f);
            sceVu0ApplyMatrix(v80, mat1, v90);
            p->pos[0] += v80[0];
            p->pos[2] += v80[2];
            p->velocity[0] = v80[0] * 0.015f + op_random(0.02f);
            p->velocity[1] = -op_random_p(2.0f);
            p->velocity[2] = v80[2] * 0.015f + op_random(0.02f);
            p->angle = op_random(3.14159274f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = op_random(0.01f) + 0.035f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.03f;
            p->scaleFactor = 0.0f;
            p->scaleDuration = 140;
            p->scaleFrame = 0;
            p->life = 140;
            p->colorDuration = 0;
            p->delay = i;
        }
    }
}

void ifrit_summon_yuna_rise_step(void) {
    PartScene9348 *s = g_scene_work;
    float y = s->vec1540[1] - 1.0f;
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
}

void ifrit_summon_yuna_hover_offset(void) {
    float mat[16];
    float v[4];
    PartScene9348 *s = g_scene_work;
    float y;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, s->vec1530[1]);
    v[0] = -10.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, mat, v);
    s->vec14E0[0] = s->vec1540[0] + v[0];
    y = s->vec1570[1] - 80.0f;
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
}

void ifrit_summon_ascent_step(void) {
    PartScene9348 *s = g_scene_work;
    float y;
    s->vec1560[1] -= 1.0f;
    y = s->vec1540[1] - 0.5f;
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
}

void ifrit_summon_pillar_flame_start(void) {
    PartScene9348 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[6];
    particle_mgr_start(&g_particle_mgr_cfg2, obj, 1, 0.055f, 0, 0, 0);
    copy_vec(obj->trans.f, s->vec1560);
    obj->rot.v.y = s->f1840;
    obj->trans.f[1] += 20.0f;
}
