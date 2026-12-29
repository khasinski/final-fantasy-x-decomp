#ifndef FFX_TIMED_EFFECT_H
#define FFX_TIMED_EFFECT_H

#include "ffx/types.h"

/* A fixed duration includes the start frame. With length -1 the run
 * callback ends the entry by returning zero. */
typedef struct {
    int start;
    int len;
    void (*on_start)(int);
    int (*on_run)(int);
    void (*on_end)(int);
    int arg;
} TtEnt;

typedef struct {
    int enabled;
    int pad;
} TtSlot;

typedef struct {
    int frame;
    int count;
    int active;
    TtSlot slot[32];
    TtEnt *entries;
} TtRing;

int Sg_GetCurExecFrames(void);

static inline int TtFinish(TtRing *r, TtEnt *e, TtSlot *sl)
{
    if (e->on_end != 0) {
        e->on_end(e->arg);
    }
    sl->enabled = 0;
    return --r->active;
}

#endif
