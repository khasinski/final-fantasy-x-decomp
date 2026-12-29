#include "shared/task/scene_translation.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoRtPos *node;
    u8 done;
    u8 mark;
    u8 pad06[10];
} EgoRtPosVisit;

extern void EgoVec_visit(EgoRtPosVisit *);

void EgoRtPos_visit(register EgoRtPosVisit *s0)
{
    EgoVec_visit(s0);
    if (!(s0->done & 1)) {
        return;
    }
    {
        EgoRtPos *n;
        EgoIter m1;
        EgoIter m2;

        n = s0->node;
        m1.cur = &n->local->node;
        m1.mark = s0->mark;
        m1.cur->klass->methods[EGO_NODE_VISIT].visit(&m1);

        m2.cur = &n->source->node;
        m2.mark = s0->mark;
        m2.cur->klass->methods[EGO_NODE_VISIT].visit(&m2);

        sceVu0ApplyMatrix(&n->node.v, n->source->worldMatrix, &n->local->v);
    }
}
