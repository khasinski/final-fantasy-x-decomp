/* tu_175 0x1a5358-0x1a55a8: medium; rcfxGravity (config/tu_map.tsv) */
/* Wind and gravity of the particle simulation in rcfxParticle.c. The wind force blows along a fixed direction plus a
 * variation whose strength moves smoothly from one random value to the next; with normals only the part along each
 * normal acts. Its set-up is in rcfxWind.c. The second half creates the gravity force, whose calculation is in
 * rcfxDamp.c. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/rc_vu0.h"


void rcfxWindCalc(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxWind *wind = (RcfxWind *)force;
    Vec4 t0;
    Vec4 t1;
    float t = particles->time;
    Vec4 *nrm = particles->normals;
    s32 cnt = particles->count;
    Vec4 *dst = particles->force;
    float s;
    s32 i;

    if (wind->endTime < t) {
        wind->startTime = wind->endTime;
        wind->startValue = wind->endValue;
        wind->endTime = wind->endTime + wind->interval;
        wind->endValue = 1.0f - (rand() * 4.656613e-10f) * 2.0f;
    }
    t = (t - wind->startTime) / wind->interval;
    t = t * t * (3.0f - (t + t));
    s = wind->startValue + (wind->endValue - wind->startValue) * t;
    {
        Vec4 *tp = &t1;
        Vec4 *src = &wind->variation;
        RC_VEC3_SCALE(tp, src, s);
    }

    RC_VEC3_ADD_VF31(&wind->direction, &t1);
    VU0_SQC2_NR(31, 0, &t0);

    if (nrm != 0) {
        for (i = 0; i < cnt; i++) {
            float f = rcVec3fDot(&t0, &nrm[i]);
            rc_vec3_scale(&t1, &nrm[i], f);

            rc_vec3_add_to(&dst[i], &t1);
        }
    } else {
        for (i = 0; i < cnt; i++) {
            rc_vec3_add_to(&dst[i], &t0);
        }
    }
}

RcfxGravity *rcfxGravityNew(void) {
    RcfxGravity *p = _rcAlloc(sizeof(*p), g_RcfxGravitySrcName, 0x12);

    rcfxGravityInit(p);
    return p;
}

void rcfxGravityDelete(RcfxForce *p) {
    _rcFree(p);
}

void rcfxGravityInit(RcfxGravity *o) {
    o->base.id = 0x30002;
    o->base.destroy = rcfxGravityDelete;
    o->base.apply = rcfxGravityCalc;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.priority = 0;
    o->acceleration.z = o->acceleration.w = 0.0f;
    o->acceleration.y = 0.0f;
    o->acceleration.x = 0.0f;
}
