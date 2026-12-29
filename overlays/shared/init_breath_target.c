#include "shared/ego/th.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_th_tgt_class; /* EgoThTgt */

void EgoThTgt_init_with_aux(EgoThTgtInit *args)
{
    EgoThTgt *node = args->target;

    EgoAttachNode(&node->node, args->parent, &g_ego_th_tgt_class);

    {
        EgoVec *position = args->position;
        EgoThTgt *link = args->link;
        node->link = link;
        node->position = position;
        if (link != 0) {
            void *nextPath = &link->pos;
            node->nextPath = nextPath;
            return;
        }
        node->nextPath = 0;
    }
}
