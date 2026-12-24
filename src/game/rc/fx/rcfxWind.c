/* tu_174 0x1a4fc8-0x1a5358: medium; rcfxWind (config/tu_map.tsv) */
/* Two parts of the particle simulation in rcfxParticle.c. The nail functions, for the object made in rcfxNail.c, move
 * the held particles to their anchor points and clear the force on them. The rest creates the wind force and sets its
 * direction, variation and interval; the wind itself is calculated in rcfxGravity.c. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

#include "ffx/rc_vu0.h"

void rcfxNailUpdate(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxNail *nail = (RcfxNail *)force;
    s32 i;
    Vec4 *positions = particles->positions;

    for (i = 0; i < nail->count; i++) {
        rc_vec4_copy(&nail->local[i], &positions[nail->indices[i]]);
        if (nail->anchor != 0) {
            rcVec3fApplyMatrix(&nail->target[i], &nail->local[i], nail->anchor);
        } else {
            rc_vec4_copy(&nail->target[i], &nail->local[i]);
        }
        rc_vec4_copy(&nail->current[i], &nail->target[i]);
    }
    nail->lastTime = particles->time;
}

void rcfxNailCalc(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxNail *nail = (RcfxNail *)force;
    Vec4 tmp0;
    Vec4 tmp1;
    Vec4 *target = nail->target;
    Vec4 *current = nail->current;
    Vec4 *local = nail->local;
    void *p34 = nail->anchor;
    s32 cnt = nail->count;
    Vec4 *force_out = particles->force;
    Vec4 *positions = particles->positions;
    s32 i;
    float t;

    if (p34 != 0) {
        for (i = 0; i < cnt; i++) {
            rcVec3fApplyMatrix(&target[i], &local[i], nail->anchor);
        }
    } else {
        for (i = 0; i < cnt; i++) {
            rc_vec4_copy(&target[i], &local[i]);
        }
    }

    {
        float prev = nail->lastTime;
        float denom;
        float b0;
        i = 0;
        b0 = particles->time;
        denom = particles->endTime - prev;
        prev = b0 - prev;
        t = prev / denom;
        nail->lastTime = b0;
    }

    if (cnt > 0) {
        do {
            s32 idx = nail->indices[i];

            rc_vec3_sub_src_first(&tmp0, &target[i], &current[i]);
            rc_vec3_scale(&tmp1, &tmp0, t);
            rc_vec3_add_to(&current[i], &tmp1);
            rc_vec4_copy(&positions[idx], &current[i]);
            force_out[idx].x = force_out[idx].y = force_out[idx].z = force_out[idx].w = 0.0f;
            i++;
        } while (i < cnt);
    }
}

RcfxWind *rcfxWindNew(void) {
    RcfxWind *p = _rcAlloc(sizeof(*p), g_RcfxWindSrcName, 0x15);

    rcfxWindInit(p);
    return p;
}

void rcfxWindDelete(RcfxForce *p) {
    _rcFree(p);
}

void rcfxWindInit(RcfxWind *o) {
    o->base.id = 0x30006;
    o->base.destroy = rcfxWindDelete;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.apply = rcfxWindCalc;
    o->base.priority = 0;
    o->direction.x = 1.0f;
    o->direction.y = 0.0f;
    o->direction.z = 0.0f;
    o->direction.w = 0.0f;
    o->variation.x = 0.0f;
    o->variation.y = 0.0f;
    o->variation.z = 0.1f;
    o->variation.w = 0.0f;
    o->interval = 1.0f;
    o->endTime = o->direction.y;
    o->startTime = o->direction.y;
    o->endValue = o->direction.y;
    o->startValue = o->direction.y;
}

void rcfxWindSet(RcfxWind *wind, const Vec4 *direction, const Vec4 *variation, float windInterval)
{
    Vec4 *dst = &wind->direction;
    Vec4 *spread;

    rc_vec4_copy(dst, direction);
    spread = &wind->variation;
    rc_vec4_copy(spread, variation);
    wind->interval = windInterval;
}
