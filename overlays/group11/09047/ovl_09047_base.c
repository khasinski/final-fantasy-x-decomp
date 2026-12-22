#include "p6_overlay.h"

/* F2 TU rank 64: base node class methods. Compiled with -O0. */

typedef struct EgoCounter {
    EgoClass *klass;        /* 0x00 */
    u16 count;              /* 0x04 */
} EgoCounter;

typedef struct EgoCounterArg {
    EgoCounter *obj;
} EgoCounterArg;

extern EgoClass D_01B025F0; /* EgoBs2 */
extern EgoClass D_01B02610; /* EgoNode */

void EgoBs2_reset_count(EgoCounterArg *a);
void EgoNode_attach(EgoAttachArg *arg);

void func_01B03508(EgoCounterArg *a)
{
    EgoBs2_reset_count(a);
    return;
}

void EgoBs2_init(EgoAttachArg *a)
{
    a->node->klass = &D_01B025F0;
}

void func_01B03580(void *a)
{
}

void func_01B035A8(void)
{
}

void EgoBs2_reset_count(register EgoCounterArg *a)
{
    a->obj->count = 0;
}

void EgoNode_init(EgoAttachArg *a)
{
    a->node->klass = &D_01B02610;
    EgoNode_attach(a);
}
