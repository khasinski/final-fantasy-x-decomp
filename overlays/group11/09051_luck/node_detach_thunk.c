#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNode_detach(void *);

void EgoNode_detach_thunk(void *arg)
{
    EgoNode_detach(arg);
}
