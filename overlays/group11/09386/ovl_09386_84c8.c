#include "ego_bone_pos.h"

extern void EgoVec_visit(EgoBonePosVisitMsg *msg);
extern void fn_sys_107428(struct Chr *, int, int, EgoFloat4 *);
extern void fn_sys_2dd020(EgoFloat4 *, EgoFloat4 *, EgoFloat4 *);

void EgoBonePos_visit(EgoBonePosVisitMsg *msg) {
    EgoBonePosNode *obj;
    EgoVec_visit(msg);
    if ((u8)(msg->flags & 1) == 0) {
        return;
    }
    obj = msg->obj;
    fn_sys_107428(obj->chr, obj->bone, 0, &obj->position.v);
    fn_sys_2dd020(&obj->position.v, &obj->position.v, &obj->offset);
}
