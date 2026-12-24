#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNdPart_stop(void *);
void EgoNdPart_visit(void *);

void EgoNdPart_stop_thunk(void *arg)
{
    EgoNdPart_stop(arg);
}

void EgoNdPart_visit_thunk(void *arg)
{
    EgoNdPart_visit(arg);
}
