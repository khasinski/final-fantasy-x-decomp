#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoSe_start(void *);

void EgoSe_start_thunk(void *arg)
{
    EgoSe_start(arg);
}
