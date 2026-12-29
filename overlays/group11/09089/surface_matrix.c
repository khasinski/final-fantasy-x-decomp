/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B00D60..0x01B00E00 (1 function).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
extern void chr_get_elem_mtx_normalized(void *, int, void *);
extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);

#define SHARED_FN lake_build_surface_mtx_bone3
#define SHARED_S1 chr_get_elem_mtx_normalized
#define SHARED_S2 mtx_look_dir
#define SHARED_S3 mtx_make_scale_uniform
#include "shared/battle/environment/lake_surface_matrix.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
