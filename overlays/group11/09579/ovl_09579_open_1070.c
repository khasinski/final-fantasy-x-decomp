#include "rcef_overlay.h"
#include "externs.h"
#include "vu0.h"

#define VEC3_COPY(d, a) RC_VEC4_COPY(d, a)



extern void aqua_breath_ring_particle_spawn(RcefObj *, float, int, int);
extern void rcef_spark_trail_hit_check_task(W3Task *);
extern void func_01B014D8(W3Task *);
extern void rcef_kick_par_fade_in_task(W3Task *);

extern float rcefLerp(int, float, float, float);

void rcef_arc_wave_emitter_task(W3Task *t)
{
    float pos[4];
    float vel[4];
    float ang;
    RcefObj *o;
    int i;

    ang = rcefLerp(1, D_01B01AA0[1], D_01B01AA0[2], (float)D_01B01AB4 / 38.0f);
    o = rcefMainCreateTask(&D_00313CB0, rcef_spark_trail_hit_check_task);
    aqua_breath_ring_particle_spawn(o, ang, 0, 2);
    if ((D_01B01AB4 & 0xF) == 0) {
        VEC3_COPY(pos, o->pos);
        VEC3_COPY(vel, o->vel);
        o = rcefMainCreateTask(&D_00313CB0, rcef_kick_par_fade_in_task);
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
        RcefObj *o3 = rcefMainCreateTask(&D_00313CB0, func_01B014D8);
        aqua_breath_ring_particle_spawn(o3, ang, i, 2);
    }
    D_01B01AB4++;
    if (D_01B01AB4 >= 39) {
        t->flags |= 4;
    }
}
