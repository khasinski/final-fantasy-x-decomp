#include "shared/particle/animated/animated_particle_slot.h"
#include "diamond_dust_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;
extern u8 g_particle_mgr[];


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
            effect_task_free(task);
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
            copy_vec(p->pos, pos);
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
    AnimatedTrail *trail = &g->handTrail;
    ShapeAnimation *tex;

    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 2);
    diamond_dust_get_hand_pos(pos);
    animated_trail_init(trail, tex, pos);
    trail->startColor.rgba[3] = 64;
    trail->startColor.rgba[2] = 64;
    trail->startColor.rgba[1] = 64;
    trail->startColor.rgba[0] = 64;
    trail->steps = 160;
    trail->endScale = 0.0f;
    g->handTrailFramesLeft = 500;
    g->trailParticleFramesLeft = 544;
    trail->spacing = 0.15f;
    effect_task_enqueue(effect_task_alloc(diamond_dust_hand_trail_task));
}
