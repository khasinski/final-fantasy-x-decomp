#include "shared/ego/node/short_visit.h"

/* One function shared by containers 09557, 09621: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(MsgB860 *a0)
{
    void *m0;
    void *m1;
    NodeB860 *node = a0->node;

    if (node->tag == a0->tag) {
        a0->flags = 0;
    } else {
        NodeB860 *c = node->first;
        while (c != node) {
            a0->node = c;
            c = c->next;
            a0->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)a0);
        }
        a0->node = node;
        node->tag = a0->tag;
        a0->flags = 1;
    }

    if (a0->flags & 1) {
        node = a0->node;
        if (node->flags & 1) {
            if (node->f2C-- != 0.0f) {
                float r = frnd() - 0.99f;
                int s1 = 1 - (MsRnd() & 2);
                float x = (node->f1C + node->f20 * r) * (float)s1;
                int s2i = 1 - (MsRnd() & 2);
                float y = (node->f24 + node->f28 * r) * (float)s2i;
                float amp = node->f38 - (node->f2C / node->f30) * node->f3C;
                node->f34 = amp;
                MsScreenOffset(x * amp, y * amp);
            } else {
                node->flags &= ~1;
                if (node->flags & 2) {
                    m0 = node;
                    EgoNode_detach(&m0);
                    m1 = node;
                    effect_clear_screen_offset(&m1);
                }
            }
        } else {
            MsScreenOffset(0.0f, 0.0f);
        }
    }
}
