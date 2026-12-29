#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoVec_visit(void *);

void EgoVec_visit_thunk(void *arg)
{
    EgoVec_visit(arg);
}
