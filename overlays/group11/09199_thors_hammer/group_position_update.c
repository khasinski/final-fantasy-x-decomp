#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/node/node_visit.h"

extern u8 g_root_pos_vec[];
extern void EgoTgts_get_center(IxionGroupCenter *);

static inline void update_group_position(EgoIter *visit)
{
    void *object = visit->cur;
    EgoGrpPos *position = object;
    if (position->group != 0) {
        EgoIter m;
        IxionGroupCenter arg;
        m.cur = &position->group->node;
        m.mark = visit->mark;
        EgoVisitNode(&m);
        arg.group = position->group;
        arg.dst = &position->position.v;
        arg.origin = g_root_pos_vec;
        EgoTgts_get_center(&arg);
        position->position.v.w = 1.0f;
    }
}

void EgoGrpPos_visit(EgoIter *visit)
{
    EgoVisitChildren(visit);
    if (visit->done & 1) {
        update_group_position(visit);
    }
}
