#include "ego_trw_gd_hit.h"

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
} St8458;

extern void EgoNode_attach(EgoTrwGdHitInit *);
extern void vu0_vec3_sub(float *, void *, void *);
extern float vu0_vec3_length_xz(float *);
extern float ego_vec_angle_xz(float *);
extern int ballistic_solve_time(int, float, float, float, float *);

void EgoTrwGdHit_init_base(register EgoTrwGdHitInit *s0)
{
    EgoTrwGdHit *n = s0->obj;
    EgoVec *p = s0->parent;
    u8 pad08[0x40];
    St8458 st;
    float v70[4];
    int pad80;
    int i;

    (void)pad08;
    (void)pad80;

    EgoNode_attach(s0);
    vu0_vec3_sub(v70, s0->target, &p->v);
    st.f0C = vu0_vec3_length_xz(v70);
    st.f14 = -ego_vec_angle_xz(v70);
    st.f00 = 5.0f;

    for (i = 0; i < 32; i++) {
        if (ballistic_solve_time(s0->pickLater, v70[1], s0->gravity, st.f00, &st.f08) != 0) {
            if (st.f08 > s0->minTime) {
                break;
            }
        }
        st.f00 -= 0.5f;
    }

    if (i == 32) {
        st.f08 = 1.0f;
    }

    *s0->speed = st.f00;
    n->base.v.x = v70[0] / st.f08;
    n->base.v.z = v70[2] / st.f08;
    n->base.v.y = st.f00;
    n->flightTime = st.f08;
    n->gravity = s0->gravity;
    n->bounceCount = 0;
    n->ticks = 0;
    n->arrived = 0;
    n->ground = s0->ground;
}
