/* tu_176 0x1a55a8-0x1a56f8: medium; rcfxDamp (config/tu_map.tsv) */
/* Two forces of the particle simulation in rcfxParticle.c. The gravity force adds mass times acceleration to every
 * particle (the object is set up in rcfxGravity.c); the damping force is complete here and pulls against each
 * particle's velocity. rcbgPSim.c adds both to a simulated model when the particle data asks for them. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_vu0.h"

void rcfxGravityCalc(RcfxForce *base, R2Obj1A44 *particles)
{
    RcfxGravity *gravity = (RcfxGravity *)base;
    Vec4 *dst = particles->force;
    float scale = particles->mass;
    int n = particles->count;
    u_long128 tmp;
    int i;

    for (i = 0; i < n; i++) {
        rc_vec3_scale(&tmp, &gravity->acceleration, scale);
        rc_vec3_add_to(&dst[i], &tmp);
    }
}

RcfxDamp *rcfxDampNew(void) {
    RcfxDamp *p = _rcAlloc(sizeof(*p), g_RcfxDampSrcName, 0x12);

    rcfxDampInit(p);
    return p;
}

void rcfxDampDelete(RcfxForce *p) {
    _rcFree(p);
}

void rcfxDampInit(RcfxDamp *o) {
    o->base.id = 0x30003;
    o->base.destroy = rcfxDampDelete;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.apply = rcfxDampCalc;
    o->base.priority = 0;
    o->damping = 0.0001f;
}

void rcfxDampCalc(RcfxForce *base, R2Obj1A44 *particles)
{
    RcfxDamp *damp = (RcfxDamp *)base;
    Vec4 *dst = particles->force;
    Vec4 *src = particles->velocity;
    int n = particles->count;
    u_long128 tmp;
    int i;

    for (i = 0; i < n; i++) {
        rc_vec3_scale(&tmp, &src[i], damp->damping);
        rc_vec3_sub(&dst[i], &dst[i], &tmp);
    }
}

