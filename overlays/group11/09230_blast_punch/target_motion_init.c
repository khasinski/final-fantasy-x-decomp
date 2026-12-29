#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

typedef struct EgoGoTgt {
    EgoVec base;
    u8 pad30[0x10];
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    int f58;
    int f5C;
    u8 f60;
    u8 f61;
} EgoGoTgt;

typedef struct EgoGoTgtInitArg {
    EgoGoTgt *node;
    EgoNode *parent;
    int f8;
    float fC;
    float f10;
} EgoGoTgtInitArg;

extern EgoClass g_ego_go_tgt_class; /* EgoGoTgt */

void EgoGoTgt_init(EgoGoTgtInitArg *a0)
{
    EgoGoTgtInitArg *arg = a0;
    EgoGoTgt *n = arg->node;

    EgoAttachNode(&n->base.node, arg->parent, &g_ego_go_tgt_class);
    {
        int f8 = arg->f8;
        int six = 6;
        n->base.v.w = 1.0f;
        n->f60 = 3;
        n->f40 = 0.0f;
        n->f44 = 0.0f;
        n->f48 = 0.0f;
        n->f4C = 0.0f;
        n->f58 = f8;
        {
            float fC = arg->fC;
            n->f5C = six;
            n->f50 = fC;
            {
                float f10 = arg->f10;
                n->f61 = 0;
                n->f54 = f10;
            }
        }
    }
}
