#include "p6_short_visit.h"
#include "ovl_resident.h"

struct EgoChrDraw;
struct SNodeCtxF810;

typedef struct EgoChrDraw {
    EgoClass *klass;
    struct EgoChrDraw *prev;
    struct EgoChrDraw *next;
    struct EgoChrDraw *last;
    struct EgoChrDraw *first;
    struct EgoChrDraw *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    int p1C;
} EgoChrDraw;

typedef struct {
    EgoChrDraw *node;
    EgoChrDraw *parent;
    int p08;
} ArgF810;

typedef struct SNodeCtxF810 {
    EgoChrDraw *node;
    u8 b04;
    u8 b05;
    u8 pad06[2];
} SNodeCtxF810;

extern EgoClass g_vt_f810; /* EgoChrDraw */

void EgoChrDraw_init_simple(ArgF810 *a)
{
    EgoChrDraw *n = a->node;
    EgoChrDraw *p = a->parent;

    n->klass = &g_vt_f810;
    n->b1A = 0xFF;
    n->first = n;
    n->last = n;
    n->parent = p;
    n->b1B = 0;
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
    n->p1C = a->p08;
}

void func_01B0F878(void)
{
}

void EgoChrDraw_visit_simple(SNodeCtxF810 *ctx)
{
    EgoChrDraw *self = ctx->node;
    if (self->b1A == ctx->b05) {
        ctx->b04 = 0;
    } else {
        EgoChrDraw *it = self->first;
        while (it != self) {
            SNodeCtxF810 *arg;
            ctx->node = it;
            arg = ctx;
            it = it->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)arg);
        }
        ctx->node = self;
        self->b1A = ctx->b05;
        ctx->b04 = 1;
    }

    if (ctx->b04 & 1) {
        Ch_DrawMainSituation(ctx->node->p1C);
        __asm__(""); /* DEBT(ORDER): keep jal and the shared epilogue instead of a sibling jump. */
    }
}
