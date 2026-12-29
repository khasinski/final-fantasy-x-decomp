#include "scene.h"
#include "shared/ego/node/node_visit.h"
#include "shared/battle/resident_api.h"

extern void EgoRing_get_spans(PointSpans *);
extern void EgoLzrMv_get_ground_point(EgoLzrMvQuery *);

/* The end of the beam is the newest point of its emitter. */
void EgoLinePos_visit(EgoIter *visit)
{
    EgoVisitChildren(visit);

    if (visit->done & 1) {
        PointSpans spans;
        EgoIter emitterVisit;
        EgoLzrMvQuery ground;
        EgoLinePos *position = (EgoLinePos *)visit->cur;

        emitterVisit.cur = &position->emitter->ring.node;
        emitterVisit.mark = visit->mark;
        EgoVisitNode(&emitterVisit);

        spans.ring = &position->emitter->ring;
        EgoRing_get_spans(&spans);
        if (spans.count[0] == 0) {
            ground.emitter = position->emitter;
            ground.out = &position->position.v;
            EgoLzrMv_get_ground_point(&ground);
        } else {
            sceVu0CopyVector(&position->position.v, &spans.points[1][spans.count[1] - 1]);
            position->position.v.w = 1.0f;
        }
    }
}
