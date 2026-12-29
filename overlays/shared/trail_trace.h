#ifndef FFX_TRAIL_TRACE_H
#define FFX_TRAIL_TRACE_H

#include "ffx/mdc_model.h"

typedef float TrailVector[4] __attribute__((aligned(16)));

/* On a miss the caller keeps its original endpoint. */
typedef s32 TrailModelTrace(MdcHdr *model, const TrailVector direction, const TrailVector origin,
                            TrailVector result, s32 select_minimum);

#endif
