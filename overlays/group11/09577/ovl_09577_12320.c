#include "common.h"

typedef struct {
    u8 pad00[0x30];
    void *p30;
    void *p34;
} Node12320;

typedef struct {
    Node12320 *node;
    void *parent;
    void *p08;
    void *p0C;
} Msg12320;

extern void EgoNode_attach(Msg12320 *);

void EgoNode_attach_with_ptrs(register Msg12320 *s0)
{
    EgoNode_attach(s0);
    s0->node->p30 = s0->p08;
    s0->node->p34 = s0->p0C;
}
