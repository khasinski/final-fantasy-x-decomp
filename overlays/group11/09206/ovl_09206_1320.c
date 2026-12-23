#include "common.h"

extern void mesh_calc_bounds_center(void *, float *, float *, float *, float *);

#include "../../types/ModelHdr.h"

#include "../../types/SubHdr.h"

#include "../../types/Vtx3.h"

#include "../../types/UvOut.h"

#define SHARED_FN mesh_build_planar_uvs
#define SHARED_S1 mesh_calc_bounds_center
#include "shared/func_01B01320_09206.inc.c"
#undef SHARED_FN
#undef SHARED_S1
