#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoChrPos2_free(void *);
void EgoChrPos2_visit(void *);
void EgoNode_append_child(void *);
void EgoChrPos2_detach(void *);

void EgoChrPos2_free_thunk(void *arg)
{
    EgoChrPos2_free(arg);
}

void EgoChrPos2_visit_thunk(void *arg)
{
    EgoChrPos2_visit(arg);
}

void EgoChrPos2_append_child_thunk(void *arg)
{
    EgoNode_append_child(arg);
}

void EgoChrPos2_detach_thunk(void *arg)
{
    EgoChrPos2_detach(arg);
}
