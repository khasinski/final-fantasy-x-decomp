#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"
#include "shared/ego/math/move_vector.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

void EgoMoveVec_visit(EgoShortVisit *visit) {
    float tmp[4];
    EgoShortVisit targetVisit;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        EgoMoveVec *move = (EgoMoveVec *)visit->cur;
        EgoVec *target;
        float ratio;
        target = move->target;
        targetVisit.mark = visit->mark;
        targetVisit.cur = &target->node;
        EgoVisitShortNode(&target->node, &targetVisit);

        move->speed += move->acceleration;
        move->progress += move->speed;
        move->frames += 1.0f;
        ratio = move->progress * move->progress * move->frames;
        move->ratio = ratio;
        if (ratio >= 1.0f) {
            move->ratio = 1.0f;
        }
        sceVu0SubVector(tmp, &move->target->v, &move->from.x);
        sceVu0ScaleVector(tmp, tmp, move->ratio);
        {
            float *dst = &move->base.v.x;
            OVL_VEC3_ADD_SRC_FIRST(dst, &move->from.x, tmp);
        }
    }
}
