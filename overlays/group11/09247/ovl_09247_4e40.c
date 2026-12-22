#include "p6_short_visit.h"
#include "ovl_resident.h"

typedef struct {
    EgoNode node;
    void *p1C;
    void *p20;
    void *p24;
    int flags;
} Obj4DB0_09247_4e40;

extern void func_01B04C08(void **);
extern void func_01B04D48(void **);
extern void func_01B04F90(void **);
extern void func_01B06710(void **);
extern void func_01B06818(void **);

void func_01B04E40(void **a)
{
    (void)a;
}

void func_01B04E48(EgoShortVisit *a)
{
    EgoNode *o = a->cur;

    if (o->mark == a->mark) {
        a->done = 0;
    } else {
        EgoNode *c = o->last;
        while (c != o) {
            a->cur = c;
            c = c->prev;
            EgoVisitShortNode(a->cur, a);
        }
        a->cur = o;
        o->mark = a->mark;
        a->done = 1;
    }

    if (a->done & 1) {
        Obj4DB0_09247_4e40 *obj = (Obj4DB0_09247_4e40 *)a->cur;
        Ch_DrawMainSituation((int)obj->p24);
        if (obj->flags & 1) {
            void *t0 = obj->p1C;
            void *t1;
            void *t2;
            void *t3;
            void *t4;
            void *t5;
            func_01B06818(&t0);
            t1 = obj->p1C;
            func_01B06710(&t1);
            t2 = obj->p20;
            func_01B04D48(&t2);
            t3 = obj->p20;
            func_01B04C08(&t3);
            t4 = obj;
            func_01B04F90(&t4);
            t5 = obj;
            func_01B04E40(&t5);
        }
    }
}
