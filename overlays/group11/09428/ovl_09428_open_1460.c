#include "rcef_overlay.h"
#include "vu0.h"

#define VEC3_COPY(d, a) RC_VEC4_COPY(d, a)

extern int D_01B01B28;
extern float D_01B01B30[16][4];
extern int D_01B01C30[16];

extern void rcef_spark_trail_parent_task(W3Task *);

void aqua_breath_trail_hit_check_r5_seq(W3Task *t)
{
    float pos[4];
    Vec4 diff;
    int i;

    VEC3_COPY(pos, ((RcefObj *)t)->pos);
    pos[1] = 0.0f;
    for (i = 0; i < D_01B01B28; i++) {
        VEC3_SUB(&diff, D_01B01B30[i], pos);
        if (rcVec3fLength(&diff) < 5.0f) {
            D_01B01C30[i] = 1;
        }
    }
    rcef_spark_trail_parent_task(t);
}
