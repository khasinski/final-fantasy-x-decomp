#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

extern ParticleScene9351 *g_scene_work;
extern ParticleModel g_blast_wave_models[];
extern void hellfire_meteor_impact_cb(ParticleImpactModel *);

extern void particle_mgr_start(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, float f0);
extern void particle_projectile_start(ParticleImpactModel *a0, s32 a1, float f0);
extern void particle_mgr_free(void *a0, void *a1);
extern void effect_task_free(P8Task *a0);
extern void effect_target_get_bone_pos(s32 a0, s32 a1, s32 a2, float *a3);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *a0, s32 a1);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void hellfire_meteor_launch_start(void)
{
    ParticleScene9351 *g = g_scene_work;
    ParticleImpactModel *big = &g->impactModel;
    s32 n;
    s32 i;
    ParticleTarget *e;

    particle_mgr_start(g_particle_mgr, big, 9, 0, 0, 0, 0.06000000238418579f);
    COPY_VEC(big->model.position, g->launchPoint);
    big->model.pitch = g->facing[0];
    big->model.heading = g->facing[1];
    COPY_VEC(big->target, g->origin);
    big->resources = g_particle_mgr;
    big->state = 0;
    big->field394 = 0;
    big->field398 = 0;
    big->flags = 0;
    big->callback = hellfire_meteor_impact_cb;
    particle_projectile_start(big, 1, 12.0f);

    n = g_target_count;
    e = g->targets;
    for (i = 0; i < n; i++, e++) {
        e->scale[2] = 0.75f;
        e->scale[1] = 0.75f;
        e->scale[0] = 0.75f;
    }
}

void hellfire_slab_ring_hide(void)
{
    g_blast_wave_models[0].flags |= 1;
}

void hellfire_slab_ring_show(void)
{
    g_blast_wave_models[0].modelScale[3] = 0.18f;
    g_blast_wave_models[0].modelScale[2] = 0.18f;
    g_blast_wave_models[0].modelScale[1] = 0.18f;
    g_blast_wave_models[0].modelScale[0] = 0.18f;
    g_blast_wave_models[0].flags &= ~1;
}

void hellfire_slab_ring_explode(void)
{
    ParticleScene9351 *g = g_scene_work;
    ParticleModel *it0 = &g_blast_wave_models[0];
    ParticleModel *it1 = &g_blast_wave_models[1];

    particle_mgr_free(g_particle_mgr, it0);
    particle_mgr_start(g_particle_mgr, it1, 4, 0, 0, 0, 0.18f);
    {
        /* DEBT(REG): Keep src in $3 for the vector load. */
        register void *src __asm__("$3") = it0->position;
        /* DEBT(ORDER): Materialize the source address before the vector copy. */
        __asm__("" : "+r"(src));
        COPY_VEC(it1->position, src);
    }
    it1->heading = g->heading;
}

void hellfire_foot_sparks_task(P8Task *a0)
{
    float pts[4][4];
    float (*pt)[4];
    float floor_y;
    s32 i;

    if (a0->arg.half[0] > 0) {
        a0->arg.half[0]--;
        return;
    }
    a0->arg.half[1]--;
    if (a0->arg.half[1] <= 0) {
        effect_task_free(a0);
        return;
    }

    effect_target_get_bone_pos(-1, 0x11, 0, pts[0]);
    effect_target_get_bone_pos(-1, 0x37, 0, pts[1]);
    effect_target_get_bone_pos(-1, 0x92, 0, pts[2]);
    effect_target_get_bone_pos(-1, 0xA3, 0, pts[3]);
    floor_y = effect_target_get_ground_y(-1) - 2.0f;

    pt = pts;
    for (i = 0; i < 2; pt++, i++) {
        AnimatedParticleSlot *p;
        if ((*pt)[1] < floor_y) {
            continue;
        }
        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 2));
        COPY_VEC(p->pos, *pt);
        p->pos[0] += op_random(1.0f);
        p->pos[1] = floor_y - 1.0f;
        p->pos[2] += op_random(1.0f);
        p->velocity[0] = op_random(0.15f);
        p->velocity[1] = op_random(0.04f) + -0.08f;
        p->velocity[2] = op_random(0.15f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0001f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        {
            float sz = (op_random(0.2f) + 1.0f) * 0.35f;
            p->delay = 0;
            p->life = 0x20;
            p->colorDuration = 0x20;
            p->endColor.rgba[3] = 0;
            p->baseScale = sz;
        }
    }
}
