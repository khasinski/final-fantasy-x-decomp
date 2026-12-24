#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoMat_free(void *);
void EgoMat_visit(void *);
void EgoNode_append_child(void *);
void EgoMat_detach(void *);

void EgoMat_free_thunk(void *arg)
{
    EgoMat_free(arg);
}

void EgoMat_visit_thunk(void *arg)
{
    EgoMat_visit(arg);
}

void EgoMat_append_child_thunk(void *arg)
{
    EgoNode_append_child(arg);
}

void EgoMat_detach_thunk(void *arg)
{
    EgoMat_detach(arg);
}
