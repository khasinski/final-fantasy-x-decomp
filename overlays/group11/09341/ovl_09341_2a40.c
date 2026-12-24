#include "ego_chr_ovr.h"

extern EgoClass g_ego_chr_ovr_class; /* EgoChrOvr */

void EgoChrOvr_init(EgoChrOvrInit *a)
{
    EgoChrOvr *a2 = a->overlay;
    EgoNode *a1 = a->parent;

    a2->node.klass = &g_ego_chr_ovr_class;
    a2->node.mark = 0xFF;
    a2->node.last = &a2->node;
    a2->node.first = &a2->node;
    a2->node.parent = a1;
    a2->node.b1B = 0;
    if (a1 != 0) {
        a2->node.next = a1;
        a2->node.prev = a1->last;
        if (a1->last == a1) {
            a1->first = &a2->node;
        } else {
            a1->last->next = &a2->node;
        }
        a1->last = &a2->node;
        a1->count++;
    }
    {
        EgoChr *p08 = a->chr;
        EgoStdMat *p0C = a->transform;
        a2->flags = EGO_CHR_OVR_LOAD_TEXTURE;
        a2->chr = p08;
        a2->transform = p0C;
        a2->countdown = 1800;
        a2->fogEdgeY = 20000.0f;
        a2->mdc = 0;
        a2->fogBlendHeight = 0.0f;
        a2->texMode = 0;
    }
}
