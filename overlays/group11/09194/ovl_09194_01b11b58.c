#include "common.h"

typedef struct {
    u8 pad00[0x12C];
    void *p12C;
    u8 pad130[0x10];
    void *p140;
    void *p144;
    void *p148;
    u8 f14C;
} Node11B58;

typedef struct {
    Node11B58 *node;
    void *parent;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} Msg11B58;

extern void EgoMat_init_base(Msg11B58 *);
extern void ego_stub_return_arg(void *);

void EgoChrMat_init_base(register Msg11B58 *s0)
{
    Node11B58 *n = s0->node;

    EgoMat_init_base(s0);
    ego_stub_return_arg(s0->p0C);
    ego_stub_return_arg(s0->p10);
    ego_stub_return_arg(s0->p14);
    n->p140 = s0->p0C;
    n->p148 = s0->p10;
    n->p144 = s0->p14;
    n->p12C = s0->p08;
    n->f14C = 0;
}
