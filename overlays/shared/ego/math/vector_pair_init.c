#include "shared/ego/effect_scheduler.h"

/* Shared constructor for EgoSumVec (two vectors) and EgoRtPos (a vector and a transform). */
typedef struct {
    EgoVec base;
    EgoVec *first;
    void *second;
} EgoVectorPair;

typedef struct {
    EgoVectorPair *obj;
    EgoNode *parent;
    EgoVec *first;
    void *second;
} EgoVectorPairInit;

extern void EgoNode_attach(EgoVectorPairInit *);

void ego_obj_init_base(register EgoVectorPairInit *msg)
{
    EgoNode_attach(msg);
    msg->obj->first = msg->first;
    msg->obj->second = msg->second;
}
