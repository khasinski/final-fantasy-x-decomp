#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoSe_detach(void *);

void EgoSe_detach_thunk(void *arg)
{
    EgoSe_detach(arg);
}
