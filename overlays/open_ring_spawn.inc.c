#include "rcef_overlay.h"
#include "vu0.h"

#define VEC3_COPY(d, a) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)" : : "r"(d), "r"(a) : "memory")
#define VEC3_ADD(d, a, b) \
    __asm__ volatile(".set noreorder\n\tlqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t.set reorder" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")

extern float OPEN_RING_ANG_TBL[3];
extern float OPEN_RING_DIST;
extern float OPEN_RING_VEL_Y;
extern int OPEN_RING_FRAME;
extern int OPEN_RING_DUR;

extern void OPEN_RING_START_FN(W3Task *);
extern void OPEN_RING_NEXT_FN(W3Task *);
extern void OPEN_RING_PARTICLE_FN(W3Task *);
extern void OPEN_RING_TRAIL_FN(W3Task *);

extern void rcefGetChrElemPos(int, int, float *, float *);
extern float rcefLerp(int, float, float, float);
extern float func_002E8648(float);
extern float func_002E89C0(float);

#ifdef OPEN_RING_EXTRA_DECL
OPEN_RING_EXTRA_DECL
#endif

void OPEN_RING_SPAWN_FN(RcefObj *o, float ang, int idx, int count)
{
    float v0[4];
    float pos[4];
    float vel[4];
    float tmp[4];
    float ang_r = ang;
    float sc;
    float rng_k;
    float one_f;
    float sc_v;
    float *vel_p;
#ifdef OPEN_RING_USE_POS_P
    float *pos_p;
#endif
    float c;

    if (idx != 0) {
        ang_r += (float)func_002EFD78() * 4.6566128730773926e-10f * 0.34906584f - 0.17453292f;
    }
    vel[0] = -func_002E89C0(ang_r) * OPEN_RING_DIST;
    vel[1] = OPEN_RING_VEL_Y;
    one_f = 1.0f;
    c = func_002E8648(ang_r);
    vel[2] = -c * OPEN_RING_DIST;
    vel_p = vel;
    VEC3_SCALE(vel_p, vel_p, one_f / (float)OPEN_RING_DUR);
    v0[0] = OPEN_RING_V0_X;
    v0[1] = 0.0f;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
#ifdef OPEN_RING_USE_POS_P
    pos_p = pos;
    rcefGetChrElemPos(D_00313CB0.caster, OPEN_RING_BONE, v0, pos_p);
#else
    rcefGetChrElemPos(D_00313CB0.caster, OPEN_RING_BONE, v0, pos);
#endif
    rng_k = 4.6566128730773926e-10f;
    {
        float r0 = (float)func_002EFD78();
        float k360 = 360.0f;
        r0 *= rng_k;
        ang_r = r0 * k360;
    }
    sc = (float)func_002EFD78() * rng_k * 0.2f + 0.14f;
    {
        sc_v = sc * 1.5f;
        sc = sc * 0.5f;
        sc_v = (sc_v - sc) / (float)OPEN_RING_DUR;
        VEC3_SCALE(tmp, vel_p, (float)idx / (float)count);
#ifdef OPEN_RING_USE_POS_P
        VEC3_ADD(pos_p, pos_p, tmp);
#else
        VEC3_ADD(pos, pos, tmp);
#endif
    }
    vel[1] -= ((float)func_002EFD78() * rng_k * 15.0f) / (float)OPEN_RING_DUR;
    o->flagsBC |= 0x4000;
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0.0f;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = ang_r;
    o->rot[3] = 0;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->scale[3] = 0.0f;
    o->scale_vel[0] = sc_v;
    o->scale_vel[1] = sc_v;
    o->scale_vel[2] = sc_v;
    o->scale_vel[3] = 0;
    o->rgba[0] = 0.7f;
    o->rgba[1] = 1.1f;
    o->rgba[2] = one_f;
    o->rgba[3] = 0.4f;
    o->task.frame[o->task.sp].arg1 = idx;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
}

#ifndef OPEN_RING_CUSTOM_STEP
void OPEN_RING_STEP_FN(W3Task *t)
{
    float pos[4];
    float vel[4];
    float ang;
    RcefObj *o;
    int i;

    ang = rcefLerp(1, OPEN_RING_ANG_TBL[2], OPEN_RING_ANG_TBL[1], (float)OPEN_RING_FRAME / 38.0f);
    if (OPEN_RING_FRAME == 0) {
        rcefMainCreateTask(&D_00313CB0, OPEN_RING_START_FN);
    }
    o = rcefMainCreateTask(&D_00313CB0, OPEN_RING_PARTICLE_FN);
    OPEN_RING_SPAWN_FN(o, ang, 0, 2);
    if ((OPEN_RING_FRAME & 0xF) == 0) {
        VEC3_COPY(pos, o->pos);
        VEC3_COPY(vel, o->vel);
        o = rcefMainCreateTask(&D_00313CB0, OPEN_RING_TRAIL_FN);
        o->pos[0] = pos[0];
        o->pos[1] = pos[1];
        o->pos[2] = pos[2];

        o->pos[3] = 0.0f;
        o->vel[0] = vel[0];
        o->vel[1] = vel[1];
        o->vel[2] = vel[2];
        o->vel[3] = 0.0f;
    }
    for (i = 1; i < 2; i++) {
        RcefObj *o3 = rcefMainCreateTask(&D_00313CB0, OPEN_RING_PARTICLE_FN);
        OPEN_RING_SPAWN_FN(o3, ang, i, 2);
    }
    OPEN_RING_FRAME++;
    if (OPEN_RING_FRAME >= 38) {
        OPEN_RING_FRAME = 0;
        rcefTaskSetSeq(t, OPEN_RING_NEXT_FN);
    }
}
#endif
