/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B00D60..0x01B00E00 (1 function).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
extern void chr_get_elem_mtx_normalized(void *, int, void *);
extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);

#include "shared/battle/environment/lake_surface_matrix.inc.c"
