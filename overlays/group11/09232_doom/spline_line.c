#include "common.h"
#include "shared/battle/resident_api.h"


#define SPLINE_INIT_LINE spline_init_linear_segment
#include "shared/math/spline_line.inc.c"
#undef SPLINE_INIT_LINE
