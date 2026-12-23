#define OPEN_RING_ANG_TBL D_01B01B00
#define OPEN_RING_DIST D_01B01B0C
#define OPEN_RING_VEL_Y D_01B01B10
#define OPEN_RING_FRAME D_01B01B14
#define OPEN_RING_DUR D_01B01B1C
#define OPEN_RING_START_FN aqua_breath_mouth_mist_bone73_seq
#define OPEN_RING_NEXT_FN aqua_breath_trail_hit_check_r5_seq
#define OPEN_RING_PARTICLE_FN func_01B01538
#define OPEN_RING_TRAIL_FN rcef_kick_par_fade_in_task
#define OPEN_RING_SPAWN_FN aqua_breath_ring_particle_spawn
#define OPEN_RING_V0_X -4.0f
#define OPEN_RING_BONE 0x4A
#define OPEN_RING_USE_POS_P
#define OPEN_RING_CUSTOM_STEP
#define OPEN_RING_EXTRA_DECL void aqua_breath_sweep_back_seq(W3Task *t);
#include "../../open_ring_spawn.inc.c"

void aqua_breath_sweep_out_seq(W3Task *t)
{
    float pos[4];
    float vel[4];
    float ang;
    RcefObj *o;
    int i;

    ang = rcefLerp(1, D_01B01B00[1], D_01B01B00[2], (float)D_01B01B14 / 25.0f);
    if (D_01B01B14 == 0) {
        rcefMainCreateTask(&D_00313CB0, aqua_breath_mouth_mist_bone73_seq);
    }
    o = rcefMainCreateTask(&D_00313CB0, func_01B01538);
    aqua_breath_ring_particle_spawn(o, ang, 0, 2);
    if ((D_01B01B14 & 0xF) == 0) {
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
        RcefObj *o3 = rcefMainCreateTask(&D_00313CB0, func_01B01538);
        aqua_breath_ring_particle_spawn(o3, ang, i, 2);
    }
    D_01B01B14++;
    if (D_01B01B14 >= 26) {
        D_01B01B14 = 0;
        rcefTaskSetSeq(t, aqua_breath_sweep_back_seq);
    }
}

void aqua_breath_sweep_back_seq(W3Task *t)
{
    float pos[4];
    float vel[4];
    float ang;
    RcefObj *o;
    int i;

    ang = rcefLerp(1, D_01B01B00[2], D_01B01B00[1], (float)D_01B01B14 / 25.0f);
    if (D_01B01B14 >= 25) {
        o = rcefMainCreateTask(&D_00313CB0, aqua_breath_trail_hit_check_r5_seq);
    } else {
        o = rcefMainCreateTask(&D_00313CB0, func_01B01538);
    }
    aqua_breath_ring_particle_spawn(o, ang, 0, 2);
    if ((D_01B01B14 & 0xF) == 0) {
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
        RcefObj *o3 = rcefMainCreateTask(&D_00313CB0, func_01B01538);
        aqua_breath_ring_particle_spawn(o3, ang, i, 2);
    }
    D_01B01B14++;
    if (D_01B01B14 >= 51) {
        t->flags |= 4;
    }
}
