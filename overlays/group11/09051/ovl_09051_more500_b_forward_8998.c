#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoStdMat_free(void *);
void EgoStdMat_visit(void *);
void EgoStdMat_append_child(void *);
void EgoStdMat_detach(void *);

void EgoStdMat_free_thunk(void *arg)
{
    EgoStdMat_free(arg);
}

void EgoStdMat_visit_thunk(void *arg)
{
    EgoStdMat_visit(arg);
}

void EgoStdMat_append_child_thunk(void *arg)
{
    EgoStdMat_append_child(arg);
}

void EgoStdMat_detach_thunk(void *arg)
{
    EgoStdMat_detach(arg);
}
