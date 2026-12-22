#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoChr_restore(void *);
void EgoChr_visit(void *);

void func_01B04A30(void *arg)
{
    EgoChr_restore(arg);
}

void func_01B04A68(void *arg)
{
    EgoChr_visit(arg);
}
