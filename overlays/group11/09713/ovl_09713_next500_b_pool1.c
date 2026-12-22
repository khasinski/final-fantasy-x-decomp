#include "animated_particle.h"

/* Battle-effect overlay 09713: byte-exact C helpers and callbacks. */

void particle_anim_init(ParticleAnimation *, ShapeAnimation *);

void func_01B02B08(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    particle_anim_init(&p->anim, a);
    ResetParticleMotion(p);
}

void func_01B02B68(AnimatedParticle *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->active = 0;
}
