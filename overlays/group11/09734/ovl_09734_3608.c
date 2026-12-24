#include "common.h"
#include "ovl_resident.h"


#define SPLINE_INIT_LINE spline_init_linear_segment
#include "spline_line.inc.c"
#undef SPLINE_INIT_LINE
