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

void func_01B035C8(EgoCounterArg *a);
void func_01B03778(EgoAttachArg *arg);

void func_01B03508(EgoCounterArg *a)
{
    func_01B035C8(a);
    return;
}

void func_01B03548(EgoAttachArg *a)
{
    a->node->klass = &D_01B025F0;
}

void func_01B03580(void *a)
{
}

void func_01B035A8(void)
{
}

void func_01B035C8(register EgoCounterArg *a)
{
    a->obj->count = 0;
}

void func_01B035F8(EgoAttachArg *a)
{
    a->node->klass = &D_01B02610;
    func_01B03778(a);
}
