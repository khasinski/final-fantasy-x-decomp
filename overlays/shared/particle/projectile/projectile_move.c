#include "shared/particle/particle_projectile.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern void particle_projectile_trail_fade_task(P8Task *);

static inline float vu0_vec3_len(float *v)
{
    float f;
    VU0_LENGTH_XYZ_A3(f, v);
    return f;
}

void particle_projectile_move_task(P8Task *task)
{
    float mat[16];
    float tmp[4];
    ParticleProjectile *o;
    o = task->arg.work;

    if (o->delay > 0) {
        o->delay--;
        return;
    }

    if (o->delay == 0) {
        MMI_COPY_VEC_A3(tmp, o->object.trans.f);
    } else {
        sceVu0AddVector(tmp, o->object.trans.f, o->velocity);
    }

#ifdef FFX_EFFECT_EARLY
    sceVu0SubVector(tmp, o->object.trans.f, o->target);
#else
    sceVu0SubVector(tmp, tmp, o->target);
#endif
    if (vu0_vec3_len(tmp) > o->speed) {
        if (o->delay == 0) {
            o->delay = -1;
        } else {
            sceVu0AddVector(o->object.trans.f, o->object.trans.f, o->velocity);
        }
        if (o->onMove != 0) {
            o->onMove(o);
        }
    } else {
        MMI_COPY_VEC_A3(o->object.trans.f, o->target);
        o->object.trans.f[3] = 1.0f;
        if (o->onHit != 0) {
            o->onHit(o);
        }
        if (!(o->flags & 2)) {
            particle_mgr_free(o->manager, &o->object);
        }
        if (o->flags & 1) {
            task->top->fn = particle_projectile_trail_fade_task;
        } else {
            o->flags |= 0x8000;
            effect_task_free(task);
            return;
        }
    }

    if (o->flags & 1) {
        float s;
        sceVu0UnitMatrix(mat);
        s = o->trailScale;
        mat[10] = s;
        mat[5] = s;
        mat[0] = s;
        animated_trail_draw(&o->trail, mat, o->object.trans.f);
    }
}
