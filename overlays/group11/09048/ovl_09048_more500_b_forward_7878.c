#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoVec_detach(void *);

void EgoVec_detach_thunk(void *arg)
{
    EgoVec_detach(arg);
}
