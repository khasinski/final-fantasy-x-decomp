#include "ego_init.h"

typedef struct {
    EgoOmd *node;
    EgoNode *parent;
    EgoStdMat *transform;
    void *mesh;
} EgoOmdInit;

extern void EgoNode_attach(EgoOmdInit *);

void EgoOmd_init_base(register EgoOmdInit *s0)
{
    EgoOmd *n = s0->node;
    EgoNode_attach(s0);
    n->transform = s0->transform;
    n->mesh = s0->mesh;
    *(u32 *)((u8 *)n + 0x24) = 0x80808080; /* DEBT(CAST): -O0 requires explicit addiu; direct member access shrinks .text by 4B */
}
