/* tu_174 0x1a4fc8-0x1a5358: medium; rcfxWind (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

#include "vu0.h"

void rcfxNailUpdate(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxNail *nail = (RcfxNail *)force;
    s32 i;
    uptr b18 = (uptr)particles->positions;

    for (i = 0; i < nail->count; i++) {
        uptr src = (nail->indices[i] << 4) + b18;
        uptr dst = (i * 16) + (uptr)nail->local;
        VU0_COPY_VEC_VF31(dst, src);
        if (nail->anchor != 0) {
            rcVec3fApplyMatrix(&nail->target[i], &nail->local[i], nail->anchor);
        } else {
            uptr d2 = (i * 16) + (uptr)nail->target;
            uptr s2 = (i * 16) + (uptr)nail->local;
            VU0_COPY_VEC_VF31(d2, s2);
        }
        {
            uptr d3 = (i * 16) + (uptr)nail->current;
            uptr s3 = (i * 16) + (uptr)nail->target;
            VU0_COPY_VEC_VF31(d3, s3);
        }
    }
    nail->lastTime = particles->time;
}

void rcfxNailCalc(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxNail *nail = (RcfxNail *)force;
    Vec4 tmp0;
    Vec4 tmp1;
    uptr p28 = (uptr)nail->target;
    uptr p2C = (uptr)nail->current;
    uptr p24 = (uptr)nail->local;
    void *p34 = nail->anchor;
    s32 cnt = nail->count;
    uptr b24 = (uptr)particles->force;
    uptr b18 = (uptr)particles->positions;
    s32 i;
    u32 ti;

    if (p34 != 0) {
        for (i = 0; i < cnt; i++) {
            rcVec3fApplyMatrix((void *)(p28 + (i << 4)), (void *)(p24 + (i << 4)), nail->anchor);
        }
    } else if (cnt > 0) {
        uptr src = p24;
        uptr dst = p28;
        i = cnt;
        do {
            VU0_COPY_VEC_VF31(dst, src);
            src += 16;
            dst += 16;
            i--;
            /* DEBT(FAKE): reproduce the handwritten VU0 copy loop padding. */
            __asm__ volatile("nop");
        } while (i != 0);
    }

    {
        float prev = nail->lastTime;
        float denom;
        float b0;
        i = 0;
        b0 = particles->time;
        denom = particles->endTime - prev;
        prev = b0 - prev;
        {
            union { float f; u32 u; } _u;
            _u.f = prev / denom;
            ti = _u.u;
        }
        nail->lastTime = b0;
    }

    if (cnt > 0) {
        do {
            s32 idx = nail->indices[i];
            uptr v1 = (i * 16) + p28;
            uptr v0 = (i * 16) + p2C;
            uptr dst18;
            Vec4 *dst24;
            float z;

            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vsub.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%2)"
                             :
                             : "r"(v1), "r"(v0), "r"(&tmp0)
                             : "memory");

            VU0_SCALE_XYZ_VF31(&tmp1, &tmp0, ti);

            VU0_ADD_XYZ_VF31_INPLACE(v0, &tmp1);

            dst18 = (idx << 4) + b18;
            VU0_COPY_VEC_VF31(dst18, v0);

            dst24 = (Vec4 *)((idx << 4) + b24);
            z = 0.0f;
            dst24->w = z;
            dst24->z = z;
            dst24->y = z;
            dst24->x = z;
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

    VU0_COPY_VEC_VF31(dst, direction);
    spread = &wind->variation;
    VU0_COPY_VEC_VF31(spread, variation);
    wind->interval = windInterval;
}
