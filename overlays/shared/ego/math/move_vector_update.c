#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

/* A point on the way from `from` to `target`. */
typedef struct EgoMoveVec EgoMoveVec;

struct EgoMoveVec {
    EgoVec base;
    float from[4];
    EgoMoveVec *target;
    float ratio;
    float progress;
    float speed;
    float acceleration;
    float frames;
};

void EgoMoveVec_visit(EgoShortVisit *visit) {
    float tmp[4];
    EgoShortVisit targetVisit;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        EgoMoveVec *move = (EgoMoveVec *)visit->cur;
        EgoMoveVec *target;
        float ratio;
        target = move->target;
        targetVisit.mark = visit->mark;
        targetVisit.cur = &target->base.node;
        EgoVisitShortNode(&target->base.node, &targetVisit);

        move->speed += move->acceleration;
        move->progress += move->speed;
        move->frames += 1.0f;
        ratio = move->progress * move->progress * move->frames;
        move->ratio = ratio;
        if (ratio >= 1.0f) {
            move->ratio = 1.0f;
        }
        sceVu0SubVector(tmp, &move->target->base.v, move->from);
        sceVu0ScaleVector(tmp, tmp, move->ratio);
        {
            float *dst = &move->base.v.x;
            OVL_VEC3_ADD_SRC_FIRST(dst, move->from, tmp);
        }
    }
}
