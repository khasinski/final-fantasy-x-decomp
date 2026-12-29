#include "shared/ego/node/short_visit.h"
#include "shared/ego/objects.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/attack/heave_scene.h"

extern void MsScreenOffset(float, float);

void EgoShake_visit(EgoShortVisit *visit)
{
    void *m0;
    void *m1;
    EgoNode *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoNode *child = node->last;
        while (child != node) {
            visit->cur = child;
            child = child->prev;
            EgoVisitShortNode(visit->cur, visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        node = visit->cur;
        if (((EgoShake *)node)->flags & 1) {
            EgoShake *shake = (EgoShake *)node;
            if (shake->frames-- != 0.0f) {
                float r = frnd() - 0.99f;
                int signX = 1 - (MsRnd() & 2);
                float x = (shake->x + shake->xRange * r) * (float)signX;
                int signY = 1 - (MsRnd() & 2);
                float y = (shake->y + shake->yRange * r) * (float)signY;
                MsScreenOffset(x, y);
            } else {
                shake->flags &= ~1;
                if (shake->flags & 2) {
                    m0 = node;
                    EgoNode_detach(&m0);
                    m1 = node;
                    effect_clear_screen_offset(&m1);
                }
            }
        }
    }
}
