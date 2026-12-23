#include "triumphant_grasp.h"
#include "externs.h"

extern void triumphant_grasp_scale_task(EgoTaskCall *);

void triumphant_grasp_scale_start(GraspScale *o, EgoStdMat *parent, EgoVec *position) {
    ego_task_init(&o->task, triumphant_grasp_scale_task, o);
    ego_task_push_back(&D_01B00B00, &o->task);

    ego_vec_init(&o->scale, &D_01B00B18);
    o->scale.v.x = 1.0f;
    o->scale.v.y = 1.0f;
    o->scale.v.z = 1.0f;
    o->scale.v.w = 0.0f;
    ego_std_mat_init(&o->transform, &D_01B00B18, parent, position, &D_01B008C0, &o->scale);
    ego_part_init(&o->particle, &D_01B00B38, &o->transform, D_01B0FDFC, &D_01B0FDD0, 0);

    o->minSize = 0.0f;
    o->w1C = 0;
    o->state = 0;
}
