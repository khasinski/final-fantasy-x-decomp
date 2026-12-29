#include "common.h"

extern void mesh_calc_bounds_center(void *, float *, float *, float *, float *);

#include "shared/planar_uv.h"

#define SHARED_FN mesh_build_planar_uvs
#define SHARED_S1 mesh_calc_bounds_center
#include "shared/mesh_planar_uv.inc.c"
#undef SHARED_FN
#undef SHARED_S1
