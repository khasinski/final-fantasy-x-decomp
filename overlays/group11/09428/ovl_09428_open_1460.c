#include "rcef_overlay.h"
#include "vu0.h"

#define VEC3_COPY(d, a) RC_VEC4_COPY(d, a)

extern int g_target_count;
extern float g_target_ground_pos[16][4];
extern int g_target_hit_flags[16];

extern void rcef_spark_trail_parent_task(W3Task *);

void aqua_breath_trail_hit_check_r5_seq(W3Task *task)
{
    float pos[4];
    Vec4 diff;
    int i;

    VEC3_COPY(pos, ((RcefObj *)task)->pos);
    pos[1] = 0.0f;
    for (i = 0; i < g_target_count; i++) {
        VEC3_SUB(&diff, g_target_ground_pos[i], pos);
        if (rcVec3fLength(&diff) < 5.0f) {
            g_target_hit_flags[i] = 1;
        }
    }
    rcef_spark_trail_parent_task(task);
}
