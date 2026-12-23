#include "ego.h"

typedef struct {
    u8 pad00[0x1C];
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    u8 pad34[0x04];
    float f38;
    float f3C;
    u8 b40;
} Target4328_09621_b758;

typedef struct {
    Target4328_09621_b758 *dst;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    int w20;
} Arg4328_09621_b758;

typedef struct EgoShake {
    EgoClass *klass;
    struct EgoShake *prev;
    struct EgoShake *next;
    struct EgoShake *head;
    struct EgoShake *tail;
    struct EgoShake *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x18];
    int w34;
    u8 pad38[0x08];
    u8 b40;
} EgoShake;

typedef struct {
    EgoShake *n;
    EgoShake *p;
} Arg43A8_09621_b758;

extern EgoClass D_01B02310; /* EgoShake */


void EgoShake_start(Arg4328_09621_b758 *a)
{
    Target4328_09621_b758 *d = a->dst;
    d->f1C = a->f04;
    d->f20 = a->f08 - a->f04;
    d->f24 = a->f0C;
    d->f28 = a->f10 - a->f0C;
    d->f30 = a->f1C;
    d->f2C = a->f1C;
    d->f38 = a->f18;
    d->f3C = a->f18 - a->f14;
    d->b40 |= 1;
    if (a->w20 != 0) {
        d->b40 |= 2;
    }
}

static inline void init_node(EgoShake *n, EgoShake *p, EgoClass *klass)
{
#include "shared/init_node_09230_body.inc.c"
}

void EgoShake_init(Arg43A8_09621_b758 *a)
{
    EgoShake *n = a->n;
    init_node(n, a->p, &D_01B02310);
    n->b40 = 0;
    n->w34 = 0;
}
