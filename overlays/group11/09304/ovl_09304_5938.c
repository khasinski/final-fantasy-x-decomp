#include "particle_projectile.h"
#include "ovl_resident.h"

extern void animated_trail_draw(AnimatedTrail *, float *, float *);
extern void effect_task_free(P8Task *);

void particle_projectile_trail_fade_task(P8Task *t)
{
    float mat[16];
    ParticleProjectile *o = t->arg.work;

    if (o->trail.steps > 0) {
        float s;
        o->trail.steps = (int)((float)o->trail.steps * 0.5f);
        sceVu0UnitMatrix(mat);
        s = o->trailScale;
        mat[10] = s;
        mat[5] = s;
        mat[0] = s;
        animated_trail_draw(&o->trail, mat, o->target);
    } else {
        o->flags |= 0x8000;
        effect_task_free(t);
    }
}
