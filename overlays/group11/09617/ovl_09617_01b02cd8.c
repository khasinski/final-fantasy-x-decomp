#include "triumphant_grasp.h"
#include "externs.h"

void triumphant_grasp_scale_task(EgoTaskCall *call) {
    GraspScale *o = call->context;

    switch (o->state) {
    case 0:
        o->size = 0.0f;
        o->state++;
        /* fallthrough */
    case 1:
        o->size += 0.008f;
        if (o->size >= 1.0f) {
            o->state = 10000;
        }
        break;
    case 10000:
        if (o->particle.flags & 4) {
            ego_task_unlink(call->task);
            o->state = 20000;
        }
        break;
    }
    o->scale.v.w = (o->size + o->minSize) * 0.02f * 4.5f;
}
