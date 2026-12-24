#include "p6_short_visit.h"
#include "ego_objects.h"
#include "ovl_resident.h"

extern void MsScreenOffset(float, float);
extern void EgoNode_detach(void *);
extern void effect_clear_screen_offset(void *);

void EgoShake_visit(EgoShortVisit *a0)
{
    void *m0;
    void *m1;
    EgoNode *node = a0->cur;

    if (node->mark == a0->mark) {
        a0->done = 0;
    } else {
        EgoNode *c = node->last;
        while (c != node) {
            a0->cur = c;
            c = c->prev;
            EgoVisitShortNode(a0->cur, a0);
        }
        a0->cur = node;
        node->mark = a0->mark;
        a0->done = 1;
    }

    if (a0->done & 1) {
        node = a0->cur;
        if (((EgoShake *)node)->flags & 1) {
            EgoShake *shake = (EgoShake *)node;
            if (shake->frames-- != 0.0f) {
                float r = frnd() - 0.99f;
                int s1 = 1 - (MsRnd() & 2);
                float x = (shake->x + shake->xRange * r) * (float)s1;
                int s2i = 1 - (MsRnd() & 2);
                float y = (shake->y + shake->yRange * r) * (float)s2i;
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
