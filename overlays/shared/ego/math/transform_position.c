#include "shared/task/scene_translation.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoRtPos *node;
    u8 done;
    u8 mark;
    u8 pad06[10];
} EgoRtPosVisit;

extern void EgoVec_visit(EgoRtPosVisit *);

void EgoRtPos_visit(register EgoRtPosVisit *visit)
{
    EgoVec_visit(visit);
    if (!(visit->done & 1)) {
        return;
    }
    {
        EgoRtPos *position;
        EgoIter localVisit;
        EgoIter sourceVisit;

        position = visit->node;
        localVisit.cur = &position->local->node;
        localVisit.mark = visit->mark;
        localVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&localVisit);

        sourceVisit.cur = &position->source->node;
        sourceVisit.mark = visit->mark;
        sourceVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&sourceVisit);

        sceVu0ApplyMatrix(&position->node.v, position->source->worldMatrix, &position->local->v);
    }
}
