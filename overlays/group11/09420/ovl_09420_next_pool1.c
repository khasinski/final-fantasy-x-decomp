#include "animated_particle.h"

void particle_anim_init(ParticleAnimation *, ShapeAnimation *);

void func_01B03B70(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    particle_anim_init(&p->anim, a);
    ResetParticleMotion(p);
}

void func_01B03BD0(AnimatedParticle *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->active = 0;
}
