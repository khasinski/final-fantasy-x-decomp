#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoIVec_free(void *);
void EgoIVec_visit(void *);
void EgoNode_append_child(void *);
void EgoIVec_detach(void *);

void EgoIVec_free_thunk(void *arg)
{
    EgoIVec_free(arg);
}

void EgoIVec_visit_thunk(void *arg)
{
    EgoIVec_visit(arg);
}

void EgoIVec_append_child_thunk(void *arg)
{
    EgoNode_append_child(arg);
}

void EgoIVec_detach_thunk(void *arg)
{
    EgoIVec_detach(arg);
}
