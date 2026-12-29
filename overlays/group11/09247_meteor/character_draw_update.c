#include "shared/ego/node/short_visit.h"
#include "scene.h"
#include "shared/battle/resident_api.h"

extern void EgoChrs_cleanup(void **);
extern void EgoChrs_detach(void **);
extern void EgoChrDraw_detach(void **);

void EgoChrDraw_free(void **a)
{
    (void)a;
}

static __inline__ void ego_chrs_detach(EgoChrs *group)
{
    void *m = group;
    EgoChrs_detach(&m);
}

static __inline__ void ego_chrs_cleanup(EgoChrs *group)
{
    void *m = group;
    EgoChrs_cleanup(&m);
}

static __inline__ void ego_chr_draw_detach(EgoChrDrawNode *node)
{
    void *m = node;
    EgoChrDraw_detach(&m);
}

static __inline__ void ego_chr_draw_free(EgoChrDrawNode *node)
{
    void *m = node;
    EgoChrDraw_free(&m);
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
            ego_chr_detach(obj->caster);
            ego_chr_restore(obj->caster);
            ego_chrs_detach(obj->group);
            ego_chrs_cleanup(obj->group);
            ego_chr_draw_detach(obj);
            ego_chr_draw_free(obj);
        }
    }
}
