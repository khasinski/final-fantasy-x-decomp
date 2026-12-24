#include "particle_flight.h"
#include "bounce_particle.h"
#include "vu0.h"

#include "ovl_resident.h"
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

void shape_player_init(ShapePlayer *, ShapeAnimation *);
void animated_trail_init(AnimatedTrail *, ShapeAnimation *, EffectVec *);
BounceParticle *bounce_particle_pool_alloc(void);
void shape_projectile_start(Flight *, float);

void bounce_particle_cull_arena_bounds(BounceParticle *p);

void shape_projectile_launch_trail(Flight *s)
{
    ShapeAnimation *res;
    AnimatedTrail *trail = &s->trail;

    res = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
    shape_player_init(&s->animation, res);
    s->color.packed = 0x80808080;
    s->flags = 1;
    s->scale = 0.07f;
    s->trailScale = 0.07f;
    res = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
    animated_trail_init(trail, res, &s->pos);
    s->trail.startColor.packed = 0x40808080;
    s->trail.endColor.packed = 0x00808080;
    s->trail.steps = 8;
    s->trail.spacing = 3.0f;
    s->trail.endScale = 0.8f;
    shape_projectile_start(s, 10.0f);
}

void shape_projectile_spawn_bounce_debris(Flight *s)
{
    BounceParticle *p;

    p = bounce_particle_pool_alloc();
    if (p != 0) {
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        MMI_COPY_VEC_A3(&p->pos, &s->target);
        if (p->pos.y >= -0.5f) {
            p->pos.y = -0.5f;
        }
        p->update = bounce_particle_cull_arena_bounds;
        p->vx = s->vel.x * (op_random(0.02f) + 0.3f);
        p->vy = op_random(0.2f) + (-3.8f);
        p->vz = s->vel.z * (op_random(0.02f) + 0.3f);
        p->fallSpeed = 0;
        p->gravity = op_random(0.01f) + 0.5f;
        p->gravityFactor = 2.0f;
        p->friction = 0.9f;
        p->floorY = -0.5f;
        p->angle = 0;
        p->angularVelocity = 0;
        p->scale = 0.07f;
        p->life = 0x10;
        p->colorDuration = 0x10;
        p->colorFrame = 0;
        p->endColor.rgba[3] = 0;
        p->flags = 0;
    }
}

void bounce_particle_cull_arena_bounds(BounceParticle *p)
{
    if (p->pos.x <= -55.0f || p->pos.x >= 55.0f || p->pos.z <= -91.0f) {
        p->update = 0;
        p->flags |= 1;
    }
}
