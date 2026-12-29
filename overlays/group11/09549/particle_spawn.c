#include "shared/particle/animated/animated_particle.h"

void particle_anim_init(ParticleAnimation *, ShapeAnimation *);

void anim_particle_spawn(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    particle_anim_init(&p->anim, a);
    ResetParticleMotion(p);
}

void anim_particle_reset(AnimatedParticle *p)
{
    memset(p, 0, sizeof(*p));
    p->active = 0;
}
