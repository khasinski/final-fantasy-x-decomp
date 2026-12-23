#include "timed_effect.h"

void *memset(void *, int, int);

#ifdef TT_RING_FN_LOG
extern char TT_RING_STR_INIT[];
extern char TT_RING_STR_END[];
int TT_RING_FN_LOG(char *, ...);
void TT_RING_FN_ERR(char *, ...);
#endif

#ifdef TT_RING_STUB_V1
int TT_RING_STUB_V1(char *fmt, ...)
{
    return 0;
}

void TT_RING_STUB_V2(char *fmt, ...)
{
}

int TT_RING_STUB_V3(char *fmt, ...)
{
    return 0;
}
#endif

#ifdef TT_RING_STUB_0
void TT_RING_STUB_0(void)
{
}

void TT_RING_STUB_1(void)
{
}

void TT_RING_STUB_2(int a, int b)
{
}

void TT_RING_STUB_3(void)
{
}

void TT_RING_STUB_4(void)
{
}

void TT_RING_STUB_5(void)
{
}
#endif

void TT_RING_FN_INIT(TtRing *r, TtEnt *tbl, int n)
{
    int i;

#ifdef TT_RING_FN_LOG
    TT_RING_FN_LOG(TT_RING_STR_INIT);
    if (n > 32) {
        TT_RING_FN_ERR(TT_RING_STR_INIT);
    }
#endif
    memset(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int TT_RING_FN_UPDATE(TtRing *r)
{
#include "timed_effect_update.inc"
}

int TT_RING_FN_END(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

#ifdef TT_RING_LOG_END
    TT_RING_FN_LOG(TT_RING_STR_END);
#endif
    if (r->active == 0) {
        return 0;
    }
    sl = r->slot;
    e = r->entries;
    for (i = 0; i < r->count; i++, sl++, e++) {
        if (sl->enabled != 0) {
            if (e->on_end != 0) {
                e->on_end(e->arg);
            }
            sl->enabled = 0;
            r->active = r->active - 1;
        }
    }
#ifdef TT_RING_FN_ERR
    if (r->active != 0) {
        TT_RING_FN_ERR(TT_RING_STR_END);
    }
#endif
}
