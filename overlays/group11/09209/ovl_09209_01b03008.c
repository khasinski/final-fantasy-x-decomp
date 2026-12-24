#include "animated_particle_slot.h"
#include "scene.h"
#include "vu0.h"
#include "ovl_resident.h"

#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

extern DiamondDustScene *g_scene_work;
extern u8 g_particle_mgr[];

extern void effect_task_free(void);
extern void diamond_dust_get_hand_pos(float *);
extern void animated_trail_draw(void *, float (*)[4], float *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void animated_trail_init(void *, void *, float *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void diamond_dust_hand_trail_task(P8Task *task)
{
    float mtx[4][4];          /* sp+0x00 */
    float pos[4];             /* sp+0x40 */
    DiamondDustScene *g = g_scene_work;

    if (g->handTrailFramesLeft > 0) {
        g->handTrailFramesLeft--;
    }
    if (g->handTrailFramesLeft <= 0) {
        if (g->handTrail.steps >= 2) {
            g->handTrail.steps -= 2;
        } else {
            effect_task_free();
            return;
        }
    }

    sceVu0UnitMatrix(mtx);
    mtx[2][2] = 0.03f;
    mtx[1][1] = 0.03f;
    mtx[0][0] = 0.03f;
    diamond_dust_get_hand_pos(pos);
    animated_trail_draw(&g->handTrail, mtx, pos);

    if (g->trailParticleFramesLeft > 0) {
        AnimatedParticleSlot *p;
        g->trailParticleFramesLeft--;
        p = animated_particle_pool_alloc();
        if (p != 0) {
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 1));
            COPY_VEC(p->pos, pos);
            p->pos[0] += op_random(1.0f);
            p->pos[1] += op_random(1.0f);
            p->pos[2] += op_random(1.0f);
            p->velocity[0] = op_random(0.1f);
            p->velocity[1] = op_random(0.1f);
            p->velocity[2] = op_random(0.1f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * 0.01f;
            p->acceleration[1] = p->velocity[1] * 0.01f;
            p->acceleration[2] = p->velocity[2] * 0.01f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.01f;
            p->life = 19;
            p->colorDuration = 0;
        }
    }
}

void diamond_dust_hand_trail_start(void)
{
    float pos[4];             /* sp+0x00 */
    DiamondDustScene *g = g_scene_work;
    AnimatedTrail *s0 = &g->handTrail;
    ShapeAnimation *tex;

    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 2);
    diamond_dust_get_hand_pos(pos);
    animated_trail_init(s0, tex, pos);
    s0->startColor.rgba[3] = 64;
    s0->startColor.rgba[2] = 64;
    s0->startColor.rgba[1] = 64;
    s0->startColor.rgba[0] = 64;
    s0->steps = 160;
    s0->endScale = 0.0f;
    g->handTrailFramesLeft = 500;
    g->trailParticleFramesLeft = 544;
    s0->spacing = 0.15f;
    effect_task_enqueue(effect_task_alloc(diamond_dust_hand_trail_task));
}
