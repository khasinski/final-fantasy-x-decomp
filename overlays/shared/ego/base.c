#include "effect_scheduler.h"

/* F2 TU rank 64: base node class methods. Compiled with -O0. */

typedef struct EgoCounter {
    EgoClass *klass;        /* 0x00 */
    u16 count;              /* 0x04 */
} EgoCounter;

typedef struct EgoCounterArg {
    EgoCounter *obj;
} EgoCounterArg;

extern EgoClass g_ego_bs2_class; /* EgoBs2 */
extern EgoClass g_ego_node_class; /* EgoNode */

void EgoBs2_reset_count(EgoCounterArg *a);
void EgoNode_attach(EgoAttachArg *arg);

void EgoBs2_reset_count_thunk(EgoCounterArg *msg)
{
    EgoBs2_reset_count(msg);
    return;
}

void EgoBs2_init(EgoAttachArg *msg)
{
    msg->node->klass = &g_ego_bs2_class;
}

void EgoBs2_free(void *a)
{
}

void func_01B035A8(void)
{
}

void EgoBs2_reset_count(register EgoCounterArg *msg)
{
    msg->obj->count = 0;
}

void EgoNode_init(EgoAttachArg *msg)
{
    msg->node->klass = &g_ego_node_class;
    EgoNode_attach(msg);
}
