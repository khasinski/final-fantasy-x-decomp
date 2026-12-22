/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B034B0..0x01B03630)
 * Shared across open battle-effect containers (3 functions, 372 bytes)
 */
#include "p6_short_visit.h"

typedef struct EgoChrDraw EgoChrDraw;
struct EgoChrDraw {
    EgoClass *klass;       /* 0x00 */
    EgoChrDraw *prev;      /* 0x04 */
    EgoChrDraw *next;      /* 0x08 */
    EgoChrDraw *child_h;   /* 0x0C */
    EgoChrDraw *child_t;   /* 0x10 */
    EgoChrDraw *parent;    /* 0x14 */
    u16 child_cnt;       /* 0x18 */
    u8 flag1A;           /* 0x1A */
    u8 flag1B;           /* 0x1B */
    int p1C;             /* 0x1C */
    void *f20;           /* 0x20 */
    int flags;           /* 0x24 */
};

typedef struct CtorArg34C8 {
    EgoChrDraw *self;
    EgoChrDraw *parent;
    int p1C;
    void *f20;
} CtorArg34C8;

typedef struct UpdArg3540 {
    EgoChrDraw *obj;
    u8 f4;
    u8 f5;
} UpdArg3540;

extern EgoClass D_01B01DC0; /* EgoChrDraw */

void Ch_DrawMainSituation(int a0);
void func_01B03448(void *m);
void func_01B03308(void *m);
void func_01B03668(void *m);
void func_01B03538(void *m);

void func_01B034B0(EgoChrDraw **a0)
{
    (*a0)->flags |= 1;
}

void func_01B034C8(CtorArg34C8 *a0)
{
    EgoChrDraw *s = a0->self;
    EgoChrDraw *p = a0->parent;

    s->klass = &D_01B01DC0;
    s->flag1A = 0xFF;
    s->child_t = s;
    s->child_h = s;
    s->parent = p;
    s->flag1B = 0;
    if (p != 0) {
        s->prev = p;
        s->next = p->child_t;
        if (p->child_t == p) {
            p->child_h = s;
        } else {
            p->child_t->prev = s;
        }
        p->child_t = s;
        p->child_cnt++;
    }
    s->p1C = a0->p1C;
    s->f20 = a0->f20;
}

void func_01B03538(void *m)
{
    (void)m;
}

void func_01B03540(UpdArg3540 *a0)
{
    void *m0;
    void *m1;
    void *m2;
    void *m3;
    EgoChrDraw *s = a0->obj;
    EgoChrDraw *c;

    if (s->flag1A == a0->f5) {
        a0->f4 = 0;
    } else {
        c = s->child_t;
        while (c != s) {
            a0->obj = c;
            c = c->next;
            a0->obj->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)a0);
        }
        a0->obj = s;
        s->flag1A = a0->f5;
        a0->f4 = 1;
    }

    if (a0->f4 & 1) {
        EgoChrDraw *o = a0->obj;
        Ch_DrawMainSituation((int)o->f20);
        if (o->flags & 1) {
            m0 = (void *)o->p1C;
            func_01B03448(&m0);
            m1 = (void *)o->p1C;
            func_01B03308(&m1);
            m2 = o;
            func_01B03668(&m2);
            m3 = o;
            func_01B03538(&m3);
        }
    }
}
