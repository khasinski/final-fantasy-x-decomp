/* tu_175 0x1a5358-0x1a55a8: medium; rcfxGravity (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"
#include "vu0.h"


void func_001A5358(RcfxForce *force, R2Obj1A44 *particles)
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
        wind->endValue = 1.0f - (func_002EFD78() * 4.656613e-10f) * 2.0f;
    }
    t = (t - wind->startTime) / wind->interval;
    t = t * t * (3.0f - (t + t));
    s = wind->startValue + (wind->endValue - wind->startValue) * t;
    {
        Vec4 *tp = &t1;
        Vec4 *src = &wind->variation;
        u32 bits;

        __asm__ volatile("mfc1 %0, %1" : "=r"(bits) : "f"(s));
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(src) : "memory");
        __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(bits));
        __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
        __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(tp) : "memory");
    }

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vadd.xyz $vf31, $vf31, $vf30"
                     :
                     : "r"(&wind->direction), "r"(&t1)
                     : "memory");
    __asm__ volatile(".set noreorder\n\tsqc2 $vf31, 0(%0)\n\t.set reorder" : : "r"(&t0) : "memory");

    if (nrm != 0) {
        for (i = 0; i < cnt; i++) {
            float f = func_0018F0E8(&t0, &nrm[i]);
            VU0_SCALE_XYZ_VF31(&t1, &nrm[i], f);

            __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(&dst[i]) : "memory");
            __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(&t1) : "memory");
            __asm__ volatile("vadd.xyz $vf31, $vf31, $vf30");
            __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(&dst[i]) : "memory");
        }
    } else if (cnt > 0) {
        Vec4 *p = dst;
        Vec4 *q = &t0;
        i = cnt;
        do {
            VU0_ADD_XYZ_VF31_INPLACE(p, q);
            p++;
            i--;
            /* DEBT(FAKE): reproduce the handwritten VU0 loop padding before the branch. */
            __asm__ volatile("nop");
            __asm__ volatile(".set noreorder\n\tnop\n\t.set reorder");
        } while (i != 0);
    }
}

RcfxGravity *rcfxGravityNew(void) {
    RcfxGravity *p = _rcAlloc(sizeof(*p), D_0056DE60, 0x12);

    func_001A5558(p);
    return p;
}

void func_001A5550(RcfxForce *p) {
    func_0018FC10(p);
}

void func_001A5558(RcfxGravity *o) {
    o->base.id = 0x30002;
    o->base.destroy = func_001A5550;
    o->base.apply = func_001A55A8;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.priority = 0;
    o->acceleration.z = o->acceleration.w = 0.0f;
    o->acceleration.y = 0.0f;
    o->acceleration.x = 0.0f;
}
