#include "shared/particle/particle_flight.h"
#include "vu0.h"

#include "particle_state.h"
#include "shared/battle/effect_api.h"

extern P8PObj g_ground_impact_particles[];


void shape_projectile_ground_impact_cb(Flight *ball)
{
    if (ball->pos.x > -55.0f && ball->pos.x < 55.0f && ball->pos.z > -91.0f && ball->pos.y >= 0.0f) {
        P8PObj *impact;

        ball->flags |= 2;
        if (ball->vel.y != 0.0f) {
            float t = 1.0f - (-(ball->pos.y - ball->vel.y) / ball->vel.y);
            ball->pos.x -= ball->vel.x * t;
            ball->pos.z -= ball->vel.z * t;
        }
        ball->pos.y = 0.0f;
        MMI_COPY_VEC_A3(&ball->target, &ball->pos);
        impact = &g_ground_impact_particles[ball->index];
        particle_mgr_start(g_particle_mgr, impact, 2, 0.1f, 0, 0, 0);
        MMI_COPY_VEC_A3(&impact->trans, &ball->target);
        ball->cbMove = 0;
        shape_projectile_spawn_bounce_debris(ball);
    }
}
