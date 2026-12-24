/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B034B0..0x01B03630)
 * Shared across open battle-effect containers (3 functions, 372 bytes)
 */
#include "scene.h"

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

void Ch_DrawMainSituation(int a0);
void ego_obj_detach(void *m);
void ego_obj_restore(void *m);
void EgoNode_detach(void *m);
void EgoChrDraw_free(void *m);

void EgoChrDraw_mark_done(EgoChrDrawLocal **a0)
{
    (*a0)->flags |= 1;
}

void EgoChrDraw_init(EgoChrDrawInitLocal *a0)
{
    EgoChrDrawLocal *s = a0->draw;
    EgoNode *p = a0->parent;

    s->node.klass = &g_ego_chr_draw_class;
    s->node.mark = 0xFF;
    s->node.last = &s->node;
    s->node.first = &s->node;
    s->node.parent = p;
    s->node.b1B = 0;
    if (p != 0) {
        s->node.next = p;
        s->node.prev = p->last;
        if (p->last == p) {
            p->first = &s->node;
        } else {
            p->last->next = &s->node;
        }
        p->last = &s->node;
        p->count++;
    }
    s->object = a0->object;
    s->situation = a0->situation;
}

void EgoChrDraw_free(void *m)
{
    (void)m;
}

void EgoChrDraw_visit(EgoShortVisit *a0)
{
    void *m0;
    void *m1;
    void *m2;
    void *m3;
    EgoNode *s = a0->cur;
    EgoNode *c;

    if (s->mark == a0->mark) {
        a0->done = 0;
    } else {
        c = s->last;
        while (c != s) {
            a0->cur = c;
            c = c->prev;
            EgoVisitShortNode(a0->cur, a0);
        }
        a0->cur = s;
        s->mark = a0->mark;
        a0->done = 1;
    }

    if (a0->done & 1) {
        EgoChrDrawLocal *o = (EgoChrDrawLocal *)a0->cur;
        Ch_DrawMainSituation(o->situation);
        if (o->flags & 1) {
            m0 = o->object;
            ego_obj_detach(&m0);
            m1 = o->object;
            ego_obj_restore(&m1);
            m2 = o;
            EgoNode_detach(&m2);
            m3 = o;
            EgoChrDraw_free(&m3);
        }
    }
}
