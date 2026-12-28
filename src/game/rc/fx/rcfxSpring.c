/* tu_172 0x1a4a38-0x1a4dd8: medium; rcfxSpring (config/tu_map.tsv) */
/* Spring force of the particle simulation in rcfxParticle.c. Each spring joins two particles, pulls them back to its
 * rest length and damps their relative velocity; later versions limit the loop to 256 springs. rcbgPSim.c makes one spring for
 * every edge of the simulated model. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/rc_vu0.h"

RcfxSpring *rcfxSpringNew(void) {
    RcfxSpring *p = _rcAlloc(sizeof(*p), g_RcfxSpringSrcName, 0x13);

    rcfxSpringInit(p);
    return p;
}

void rcfxSpringDelete(RcfxForce *p) {
    rcfxSpringFini((RcfxSpring *)p);
    _rcFree(p);
}

void rcfxSpringInit(RcfxSpring *o) {
    o->base.w8 = 0;
    o->base.id = 0x30005;
    o->base.destroy = rcfxSpringDelete;
    o->base.reset = rcfxSpringResetStub;
    o->base.apply = rcfxSpringCalc;
    o->base.wC = 0;
    o->base.priority = 0;
    o->count = 0;
    o->k = 0.8f;
    o->pairs = 0;
    o->rest = 0;
    o->damp = 0.4f;
}

void rcfxSpringFini(RcfxSpring *o) {
    if (o->pairs != 0) {
        _rcFree(o->pairs);
        o->pairs = 0;
    }
    if (o->rest != 0) {
        _rcFree(o->rest);
        o->rest = 0;
    }
}

void rcfxSpringSetCnt(RcfxSpring *o, s32 n) {
    o->count = n;
    o->pairs = _rcRealloc(o->pairs, n * sizeof(*o->pairs), g_RcfxSpringSrcName, 0x37);
    o->rest = _rcRealloc(o->rest, n * sizeof(*o->rest), g_RcfxSpringSrcName, 0x38);
}

void rcfxSpringResetStub(RcfxForce *base, R2Obj1A44 *particles)
{
}

void rcfxSpringCalc(RcfxForce *base, R2Obj1A44 *particles)
{
    RcfxSpring *spring = (RcfxSpring *)base;
    Vec4 t0, t1, t2;
    RcfxEdge *pairs;
    float damp;
    float *rest;
    s32 cnt;
    float k;
    Vec4 *pos;
    Vec4 *force;
    Vec4 *vel;
#ifndef FFX_RCFX_EARLY
    s32 guard = 0x100;
#endif
    s32 i;

    cnt = spring->count;
    pairs = spring->pairs;
    rest = spring->rest;
    k = spring->k;
    damp = spring->damp;
    force = particles->force;
    pos = particles->positions;
    vel = particles->velocity;

    for (i = 0; i < cnt; i++) {
        int i0 = pairs[i].a;
        int i1 = pairs[i].b;
        float len;
        float min;

        rc_vec3_sub(&t0, &pos[i1], &pos[i0]);
        len = rcVec3fLength(&t0);
        min = spring->rest[i] / 1000.0f;
        if (len < min) {
            len = min;
        }
        RC_VEC3_SCALE(&t0, &t0, 1.0f / len);
        RC_VEC3_SCALE(&t1, &t0, k * (len - rest[i]));
        rc_vec3_sub(&t0, &vel[i1], &vel[i0]);
        RC_VEC3_SCALE(&t2, &t0, damp);
        rc_vec3_add(&t1, &t1, &t2);
        rc_vec3_add(&force[i0], &force[i0], &t1);
        rc_vec3_sub(&force[i1], &force[i1], &t1);
#ifndef FFX_RCFX_EARLY
        if (--guard <= 0) {
            break;
        }
#endif
    }
}
