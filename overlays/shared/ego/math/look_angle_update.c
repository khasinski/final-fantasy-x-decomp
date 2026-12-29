#include "shared/ego/math/look_ang.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/battle/resident_api.h"

extern float ego_vec_angle_wy(float *v);
extern float ego_vec_angle_xz(float *v);

/* Turns the parent, an EgoIVec, to look from originPos to targetPos; `rate` is the part of the way per visit. */
void EgoLookAng_visit(EgoIter *visit)
{
    EgoNode *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoNode *child = node->last;
        while (child != node) {
            visit->cur = child;
            child = child->prev;
            visit->cur->klass->methods[EGO_NODE_VISIT].visit(visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        float vec[4];
        s32 ang[3];
        EgoIter targetVisit;
        EgoIter originVisit;
        EgoLookAng *look = (EgoLookAng *)visit->cur;
        s32 *angles = &((EgoIVec *)look->base.node.parent)->v.x;
        float len;
        s32 i;

        targetVisit.cur = &look->targetPos->node;
        targetVisit.mark = visit->mark;
        targetVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&targetVisit);

        originVisit.cur = &look->originPos->node;
        originVisit.mark = visit->mark;
        originVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&originVisit);

        sceVu0SubVector(vec, &look->targetPos->v, &look->originPos->v);

        OVL_LENGTH_XZ(len, vec);
        vec[3] = len;
        ang[0] = (s32)(ego_vec_angle_wy(vec) * 32768.0f / 3.1415927410125732421875f);
        ang[1] = (s32)((4.7123889923095703125f - ego_vec_angle_xz(vec)) * 32768.0f / 3.1415927410125732421875f);
        ang[2] = 0;

        for (i = 2; i >= 0; i--) {
            ang[i] += look->angleOffset[i];
            angles[i] += (s32)((float)((s16)ang[i] - (s16)angles[i]) * look->rate[i]);
        }
    }
}
