#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void ego_forward_target(void *);

void ego_forward_method(void *arg)
{
    ego_forward_target(arg);
}
