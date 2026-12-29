#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoSe_free(void *);
void EgoSe_visit(void *);

void EgoSe_free_thunk(void *arg)
{
    EgoSe_free(arg);
}

void EgoSe_visit_thunk(void *arg)
{
    EgoSe_visit(arg);
}
