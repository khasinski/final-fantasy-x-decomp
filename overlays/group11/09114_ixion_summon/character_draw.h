#ifndef FFX_IXION_CHR_DRAW_H
#define FFX_IXION_CHR_DRAW_H

#include "ego_chr_draw.h"
#include "shared/ego/node/short_visit.h"
#include "shared/battle/resident_api.h"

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
