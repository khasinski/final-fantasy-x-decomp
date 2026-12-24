#include "p6_short_visit.h"
#include "scene.h"
#include "ovl_resident.h"

extern void EgoChrs_cleanup(void **);
extern void EgoChrs_detach(void **);
extern void EgoChrDraw_detach(void **);

void EgoChrDraw_free(void **a)
{
    (void)a;
}

void EgoChrDraw_visit(EgoShortVisit *a)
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
        EgoChrDrawNode *obj = (EgoChrDrawNode *)a->cur;
        Ch_DrawMainSituation(obj->situation);
        if (obj->flags & 1) {
            void *t0 = obj->caster;
            void *t1;
            void *t2;
            void *t3;
            void *t4;
            void *t5;
            EgoChr_detach_thunk(&t0);
            t1 = obj->caster;
            EgoChr_restore_thunk(&t1);
            t2 = obj->group;
            EgoChrs_detach(&t2);
            t3 = obj->group;
            EgoChrs_cleanup(&t3);
            t4 = obj;
            EgoChrDraw_detach(&t4);
            t5 = obj;
            EgoChrDraw_free(&t5);
        }
    }
}
