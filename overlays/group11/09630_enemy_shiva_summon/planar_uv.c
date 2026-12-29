#include "common.h"

extern void mesh_calc_bounds_center(void *, float *, float *, float *, float *);

#include "group11/09206_shiva_summon/planar_uv.h"

#define SHARED_FN mesh_build_planar_uvs
#define SHARED_S1 mesh_calc_bounds_center
#include "group11/09206_shiva_summon/mesh_planar_uv.inc.c"
#undef SHARED_FN
#undef SHARED_S1
