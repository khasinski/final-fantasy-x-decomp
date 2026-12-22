#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNdPart_stop(void *);
void EgoNdPart_visit(void *);

void func_01B0AAF8(void *arg)
{
    EgoNdPart_stop(arg);
}

void func_01B0AB30(void *arg)
{
    EgoNdPart_visit(arg);
}
