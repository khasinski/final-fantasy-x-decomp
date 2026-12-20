#include "particle_projectile.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void func_01B040E0(P8PppMgr *, P8PObj *);
extern void func_01B03990(P8Task *);
extern void func_01B05298(AnimatedTrail *, float *, float *);
extern void fn_5938(P8Task *);

static inline float vu0_vec3_len(float *v)
{
    float f;
    __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                     "vmul.xyz $vf1, $vf1, $vf1\n"
                     "vaddy.x  $vf1, $vf1, $vf1y\n"
                     "vaddz.x  $vf1, $vf1, $vf1z\n"
                     "vsqrt    Q, $vf1x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf1, $vf0, Q\n"
                     "qmfc2    $7, $vf1\n"
                     "mtc1     $7, %0"
                     : "=f"(f)
                     : "r"(v)
                     : "$7", "memory");
    return f;
}

void ovl_09304_5778(P8Task *t)
{
    float mat[16];
    float tmp[4];
    ParticleProjectile *o;
    o = t->arg.work;

    if (o->delay > 0) {
        o->delay--;
        return;
    }

    if (o->delay == 0) {
        MMI_COPY_VEC_A3(tmp, o->object.trans.f);
    } else {
        func_002DD020(tmp, o->object.trans.f, o->velocity);
    }

    func_002DD038(tmp, tmp, o->target);
    if (vu0_vec3_len(tmp) > o->speed) {
        if (o->delay == 0) {
            o->delay = -1;
        } else {
            func_002DD020(o->object.trans.f, o->object.trans.f, o->velocity);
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
            func_01B040E0(o->manager, &o->object);
        }
        if (o->flags & 1) {
            t->top->fn = fn_5938;
        } else {
            o->flags |= 0x8000;
            func_01B03990(t);
            return;
        }
    }

    if (o->flags & 1) {
        float s;
        func_002DD128(mat);
        s = o->trailScale;
        mat[10] = s;
        mat[5] = s;
        mat[0] = s;
        func_01B05298(&o->trail, mat, o->object.trans.f);
    }
}
