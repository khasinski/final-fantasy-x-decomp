/* tu_176 0x1a55a8-0x1a56f8: medium; rcfxDamp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "vu0.h"

void rcfxGravityCalc(RcfxForce *base, R2Obj1A44 *particles)
{
    RcfxGravity *gravity = (RcfxGravity *)base;
    Vec4 *dst = particles->force;
    float scale = particles->mass;
    int n = particles->count;
    u_long128 tmp;
    int i;

    for (i = 0; i < n; i++) {
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(&gravity->acceleration) : "memory");
        __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(scale));
        __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
        __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(&tmp) : "memory");
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(i * sizeof(*dst) + (uptr)dst) : "memory");
        __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(&tmp) : "memory");
        __asm__ volatile("vadd.xyz $vf31, $vf31, $vf30");
        __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(i * sizeof(*dst) + (uptr)dst) : "memory");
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
        VU0_SCALE_XYZ_VF31(&tmp, &src[i], damp->damping);
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(&dst[i]) : "memory");
        __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(&tmp) : "memory");
        __asm__ volatile("vsub.xyz $vf31, $vf31, $vf30");
        __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(&dst[i]) : "memory");
    }
}

