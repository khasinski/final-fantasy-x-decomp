#include "bone_position.h"

extern void EgoNode_attach(EgoBonePosInitMsg *msg);
extern EgoClass g_ego_bone_pos_class; /* EgoBonePos */

void EgoBonePos_init(EgoBonePosInitMsg *msg) {
    EgoNode_attach(msg);
    msg->obj->position.v.w = 1.0f;
    msg->obj->chr = msg->chr;
    msg->obj->bone = msg->bone;
    msg->obj->offset.x = 0.0f;
    msg->obj->offset.y = 0.0f;
    msg->obj->offset.z = 0.0f;
    msg->obj->offset.w = 0.0f;
    msg->obj->position.node.klass = &g_ego_bone_pos_class;
}
