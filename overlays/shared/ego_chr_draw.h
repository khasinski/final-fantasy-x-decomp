#ifndef FFX_EGO_CHR_DRAW_H
#define FFX_EGO_CHR_DRAW_H

#include "shared/ego/effect_scheduler.h"

/* Draws the characters of one situation while the scene runs (EgoChrDraw of 09114 and 09614, see
 * EgoChrDraw_visit_simple). 09247, 09316 and 09617 have versions of the class with other members from 0x1C on. */
typedef struct EgoChrDraw {
    EgoNode node;
    int situation;              /* 0x1C see Ch_DrawMainSituation */
} EgoChrDraw;

typedef struct {
    EgoChrDraw *draw;
    EgoNode *parent;
    int situation;
} EgoChrDrawInit;

#if defined(__R5900__)
typedef char EgoChrDrawLayout[offsetof(EgoChrDraw, situation) == 0x1C && sizeof(EgoChrDraw) == 0x20 ? 1 : -1];
typedef char EgoChrDrawInitLayout[
    offsetof(EgoChrDrawInit, situation) == 8 && sizeof(EgoChrDrawInit) == 0xC ? 1 : -1];
#endif

extern void EgoChrDraw_init_simple(void *);
extern void EgoChrDraw_detach(void *);
extern void EgoChrDraw_free(void *);    /* empty in retail, name from its use only */

static __inline__ void ego_chr_draw_init_simple(EgoChrDraw *draw, EgoNode *parent, int situation)
{
    EgoChrDrawInit m;
    m.draw = draw;
    m.parent = parent;
    m.situation = situation;
    EgoChrDraw_init_simple(&m);
}

static __inline__ void ego_chr_draw_detach(EgoChrDraw *draw)
{
    EgoChrDraw *m = draw;
    EgoChrDraw_detach(&m);
}

static __inline__ void ego_chr_draw_free(EgoChrDraw *draw)
{
    EgoChrDraw *m = draw;
    EgoChrDraw_free(&m);
}

#endif
