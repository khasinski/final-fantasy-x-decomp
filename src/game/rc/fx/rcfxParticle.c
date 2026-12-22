/* tu_171 0x1a43b0-0x1a4a38: medium; rcfxParticle (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_fx_ext.h"

void func_001A43B0(void)
{
}

R2Obj1A44 *rcfxParticleNew(void) {
    R2Obj1A44 *p = _rcAlloc(sizeof(*p), g_RcfxParticleSrcName, 0x14);

    rcfxParticleInit(p);
    return p;
}

void rcfxParticleDelete(void *p) {
    rcfxParticleFini(p);
    _rcFree(p);
}

void rcfxParticleInit(R2Obj1A44 *o) {
    o->step = 0.03f;
    o->fC = 0.001f;
    o->mass = 0.1f;
    o->time = 0;
    o->endTime = 0;
    o->count = 0;
    o->positions = 0;
    o->normals = 0;
    o->velocity = 0;
    o->force = 0;
    o->forceCount = 0;
    o->forces = 0;
    o->w30 = 0;
}

void rcfxParticleFini(void *p) {
    R2Obj1A44 *o = p;

    if (o->positions) {
        _rcFree(o->positions);
        o->positions = 0;
    }
    if (o->normals) {
        _rcFree(o->normals);
        o->normals = 0;
    }
    if (o->velocity) {
        _rcFree(o->velocity);
        o->velocity = 0;
    }
    if (o->force) {
        _rcFree(o->force);
        o->force = 0;
    }
    rcfxParticleFiniForces(o);
}

void rcfxParticleSetCnt(R2Obj1A44 *o, int n) {
    o->count = n;
    o->positions = _rcRealloc(o->positions, n * 16, g_RcfxParticleSrcName, 0x46);
    o->normals = _rcRealloc(o->normals, n * 16, g_RcfxParticleSrcName, 0x47);
    o->velocity = _rcRealloc(o->velocity, n * 16, g_RcfxParticleSrcName, 0x48);
    o->force = _rcRealloc(o->force, n * 16, g_RcfxParticleSrcName, 0x49);
}

void rcfxParticleAddForce(R2Obj1A44 *o, RcfxForce *f)
{
    int i;
    int j;

    for (i = 0; i < o->forceCount; i++) {
        if (f->priority < o->forces[i]->priority) {
            int n;
            o->forces = _rcRealloc(o->forces, (o->forceCount + 1) * 4, g_RcfxParticleSrcName, 0x58);
            n = o->forceCount;
            o->forceCount = n + 1;
            for (j = n; j > i; j--) {
                o->forces[j] = o->forces[j - 1];
            }
            o->forces[i] = f;
            return;
        }
    }
    o->forces = _rcRealloc(o->forces, (o->forceCount + 1) * 4, g_RcfxParticleSrcName, 0x65);
    {
        int n = o->forceCount;
        o->forceCount = n + 1;
        o->forces[n] = f;
    }
}

void rcfxParticleFiniForces(void *p) {
    R2Obj1A44 *o = p;
    int i;

    for (i = 0; i < o->forceCount; i++) {
        RcfxForce *f = o->forces[i];
        if (f->destroy != 0) {
            f->destroy(f);
        }
    }
    if (o->forces != 0) {
        _rcFree(o->forces);
        o->forces = 0;
    }
}

void rcfxParticleResetForce(R2Obj1A44 *o) {
    int i;
    for (i = 0; i < o->forceCount; i++) {
        if (o->forces[i]->reset != 0) {
            o->forces[i]->reset(o->forces[i], o);
        }
    }
    rcfxParticleClearForces(o);
}

void rcfxParticleClearForces(R2Obj1A44 *o) {
    int i;
    for (i = 0; i < o->count; i++) {
        o->velocity[i].x = o->velocity[i].y = o->velocity[i].z = o->velocity[i].w = 0.0f;
    }
}

#include "vu0.h"

void rcfxParticleCalcForce(R2Obj1A44 *o)
{
    int i;
    int n = o->count;
    Vec4 *force = o->force;
    Vec4 *pos = o->positions;
    Vec4 *vel = o->velocity;
    float mass = o->mass;
    float dt_mass;
    float dt = o->step;
    float tmp[4];

    for (i = 0; i < n; i++) {
        force[i].x = force[i].y = force[i].z = force[i].w = 0.0f;
    }
    dt_mass = dt / mass;
    for (i = 0; i < o->forceCount; i++) {
        RcfxForce *f = o->forces[i];
        if (f->apply != 0) {
            f->apply(f, o);
        }
    }
    {
        int k_dm;
        /* DEBT(FAKE): Explicit MIPS_MFC1 hoists dt_mass float->GPR conversion once before the loop (direct float "r" repeats mfc1 inside loop). */
        MIPS_MFC1(k_dm, dt_mass);
        for (i = 0; i < n; i++) {
            float *t = tmp;
            VU0_SCALE_XYZ_VF31(t, &force[i], k_dm);

            VU0_ADD_XYZ_VF31_INPLACE(&vel[i], t);

            VU0_SCALE_XYZ_VF31(t, &vel[i], dt);

            __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                             "lqc2     $vf30, 0(%2)\n"
                             "vadd.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%0)"
                             :
                             : "r"(&pos[i]), "r"(&pos[i]), "r"(t)
                             : "memory");
        }
    }
    o->step = dt;
}

void rcfxParticleSetTime(struct R2Obj1A44 *o, float f)
{
    int i = 0x20;
    float end = o->time + 0.5f;

    o->endTime = end;
    while (o->time < end) {
        rcfxParticleCalcForce(o);
        i--;
        o->time += o->step;
        if (i <= 0) {
            break;
        }
    }
}
