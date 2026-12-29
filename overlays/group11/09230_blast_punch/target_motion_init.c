#include "target_flight.h"
#include "shared/ego/node/attach.h"

typedef struct {
    EgoGoTgt *flight;
    EgoNode *parent;
    EgoNode *source;
    float speed;
    float acceleration;
} EgoGoTgtInit;

extern EgoClass g_ego_go_tgt_class; /* EgoGoTgt */

void EgoGoTgt_init(EgoGoTgtInit *message)
{
    EgoGoTgtInit *args = message;
    EgoGoTgt *flight = args->flight;

    EgoAttachNode(&flight->base.node, args->parent, &g_ego_go_tgt_class);
    {
        EgoNode *source = args->source;
        int index = 6;

        flight->base.v.w = 1.0f;
        flight->mode = GO_TGT_CENTER;
        flight->direction[0] = 0.0f;
        flight->direction[1] = 0.0f;
        flight->direction[2] = 0.0f;
        flight->direction[3] = 0.0f;
        flight->source = source;
        {
            float speed = args->speed;

            flight->index = index;
            flight->speed = speed;
            {
                float acceleration = args->acceleration;

                flight->finished = 0;
                flight->acceleration = acceleration;
            }
        }
    }
}
