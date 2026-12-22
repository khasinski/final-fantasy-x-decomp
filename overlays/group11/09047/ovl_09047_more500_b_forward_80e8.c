#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void func_01B08208(void *);
void func_01B08230(void *);
void EgoNode_append_child(void *);
void func_01B08300(void *);

void func_01B080E8(void *arg)
{
    func_01B08208(arg);
}

void func_01B08120(void *arg)
{
    func_01B08230(arg);
}

void func_01B08158(void *arg)
{
    EgoNode_append_child(arg);
}

void func_01B08190(void *arg)
{
    func_01B08300(arg);
}
