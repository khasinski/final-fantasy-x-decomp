#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoCtrl_detach(void *);

void EgoCtrl_detach_thunk(void *arg)
{
    EgoCtrl_detach(arg);
}
