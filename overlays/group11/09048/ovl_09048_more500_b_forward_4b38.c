#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoChr_detach(void *);

void EgoChr_detach_thunk(void *arg)
{
    EgoChr_detach(arg);
}
