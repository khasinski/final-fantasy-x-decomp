#include "common.h"
#include "resident_api.h"


#define SPLINE_INIT_LINE spline_init_linear_segment
#include "spline_line.inc.c"
#undef SPLINE_INIT_LINE
