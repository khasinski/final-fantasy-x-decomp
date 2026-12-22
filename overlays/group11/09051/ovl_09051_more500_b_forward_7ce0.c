#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void func_01B07E00(void *);
void func_01B07E28(void *);
void EgoNode_append_child(void *);
void func_01B07EF8(void *);

void func_01B07CE0(void *arg)
{
    func_01B07E00(arg);
}

void func_01B07D18(void *arg)
{
    func_01B07E28(arg);
}

void func_01B07D50(void *arg)
{
    EgoNode_append_child(arg);
}

void func_01B07D88(void *arg)
{
    func_01B07EF8(arg);
}
