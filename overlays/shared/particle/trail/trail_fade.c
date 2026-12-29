#include "shared/particle/particle_projectile.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"


void particle_projectile_trail_fade_task(P8Task *task)
{
    float mat[16];
    ParticleProjectile *o = task->arg.work;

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
        effect_task_free(task);
    }
}
