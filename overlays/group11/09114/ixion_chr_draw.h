#ifndef FFX_IXION_CHR_DRAW_H
#define FFX_IXION_CHR_DRAW_H

#include "p6_short_visit.h"
#include "ovl_resident.h"

typedef struct EgoChrDraw {
    EgoNode node;
    int situation;
} EgoChrDraw;

/* Both visits call Ch_DrawMainSituation with jal. The unused draw result is inferred. */
static inline int draw_situation(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        EgoChrDraw *draw = (EgoChrDraw *)visit->cur;
        Ch_DrawMainSituation(draw->situation);
        return 1;
    }
    return 0;
}

#endif
