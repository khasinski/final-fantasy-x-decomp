#include "shared/ego/node/short_visit.h"

/* One function shared by containers 09557, 09621: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(EgoShakeVisit *visit)
{
    void *detached;
    void *cleared;
    EgoShakeNode *node = visit->node;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoShakeNode *child = node->first;
        while (child != node) {
            visit->node = child;
            child = child->next;
            visit->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)visit);
        }
        visit->node = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        node = visit->node;
        if (node->flags & 1) {
            if (node->framesLeft-- != 0.0f) {
                float r = frnd() - 0.99f;
                int xSign = 1 - (MsRnd() & 2);
                float x = (node->xBase + node->xRange * r) * (float)xSign;
                int ySign = 1 - (MsRnd() & 2);
                float y = (node->yBase + node->yRange * r) * (float)ySign;
                float strength = node->startStrength - (node->framesLeft / node->frames) * node->strengthChange;
                node->strength = strength;
                MsScreenOffset(x * strength, y * strength);
            } else {
                node->flags &= ~1;
                if (node->flags & 2) {
                    detached = node;
                    EgoNode_detach(&detached);
                    cleared = node;
                    effect_clear_screen_offset(&cleared);
                }
            }
        } else {
            MsScreenOffset(0.0f, 0.0f);
        }
    }
}
