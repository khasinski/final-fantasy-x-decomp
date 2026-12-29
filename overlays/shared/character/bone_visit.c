#include "bone_position.h"
#include "shared/ego/api.h"
#include "shared/battle/resident_api.h"

void EgoBonePos_visit(EgoBonePosVisitMsg *msg) {
    EgoBonePosNode *obj;
    EgoVec_visit(msg);
    if ((u8)(msg->flags & 1) == 0) {
        return;
    }
    obj = msg->obj;
    Ch_ElemGetPos(obj->chr, obj->bone, 0, (struct Vec4 *)&obj->position.v);
    sceVu0AddVector(&obj->position.v, &obj->position.v, &obj->offset);
}
