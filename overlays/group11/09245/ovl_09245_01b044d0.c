#include "ego.h"

typedef struct EgoShake EgoShake;
struct EgoShake {
    EgoClass *klass;     /* 0x00 */
    EgoShake *prev;   /* 0x04 */
    EgoShake *next;   /* 0x08 */
    EgoShake *last;   /* 0x0C */
    EgoShake *first;  /* 0x10 */
    EgoShake *parent; /* 0x14 */
    u16 count;        /* 0x18 */
    u8 tag;           /* 0x1A */
    u8 f1B;           /* 0x1B */
    float f1C;        /* 0x1C */
    float f20;        /* 0x20 */
    float f24;        /* 0x24 */
    float f28;        /* 0x28 */
    float f2C;        /* 0x2C */
    u8 f30;           /* 0x30 */
};

typedef struct {
    EgoShake *node;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    int f18;
} Msg44D0_09245_01b044d0;

typedef struct {
    EgoShake *node;
    EgoShake *parent;
} Msg4530;

extern EgoClass g_ego_shake_class; /* EgoShake */

void EgoShake_start(Msg44D0_09245_01b044d0 *a0)
{
    EgoShake *n = a0->node;

    n->f1C = a0->f04;
    n->f20 = a0->f08 - a0->f04;
    n->f24 = a0->f0C;
    n->f28 = a0->f10 - a0->f0C;
    n->f2C = a0->f14;
    n->f30 |= 1;
    if (a0->f18 != 0) {
        n->f30 |= 2;
    }
}

void EgoShake_init(Msg4530 *a0)
{
    EgoShake *n = a0->node;
    EgoShake *p = a0->parent;

    n->klass = &g_ego_shake_class;
    n->tag = 0xFF;
    n->first = n;
    n->last = n;
    n->parent = p;
    n->f1B = 0;

    if (p != 0) {
        n->prev = p;
        n->next = p->first;
        if (p->first == p) {
            p->last = n;
        } else {
            p->first->prev = n;
        }
        p->first = n;
        p->count++;
    }

    n->f30 = 0;
}
