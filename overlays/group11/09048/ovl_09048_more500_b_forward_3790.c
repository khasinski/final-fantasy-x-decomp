#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNode_visit(void *);

void EgoNode_visit_thunk(void *arg)
{
    EgoNode_visit(arg);
}
