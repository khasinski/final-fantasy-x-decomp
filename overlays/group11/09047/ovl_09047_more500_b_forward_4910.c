#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoChr_restore(void *);
void EgoChr_visit(void *);

void EgoChr_restore_thunk(void *arg)
{
    EgoChr_restore(arg);
}

void EgoChr_visit_thunk(void *arg)
{
    EgoChr_visit(arg);
}
