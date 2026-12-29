/* The task of a ring that marks the targets it has reached. The includer defines AQUA_BREATH_HIT_TASK, the function, and
 * AQUA_BREATH_HIT_RADIUS. */
#include "aqua_breath.h"

void AQUA_BREATH_HIT_TASK(W3Task *task)
{
    float pos[4];
    Vec4 diff;
    int i;

    RC_VEC4_COPY(pos, ((RcefObj *)task)->pos);
    pos[1] = 0.0f;
    for (i = 0; i < g_target_count; i++) {
        VEC3_SUB(&diff, g_target_ground_pos[i], pos);
        if (rcVec3fLength(&diff) < AQUA_BREATH_HIT_RADIUS) {
            g_target_hit_flags[i] = 1;
        }
    }
    rcef_spark_trail_parent_task(task);
}
