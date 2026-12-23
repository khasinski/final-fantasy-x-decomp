#include "common.h"

#include "ovl_resident.h"
extern void chr_get_elem_mtx_normalized(void *, int, void *);
extern void func_01B03608(void *, float);
extern void mtx_look_dir(void *, void *);

#define SHARED_FN func_01B01628
#define SHARED_S1 chr_get_elem_mtx_normalized
#define SHARED_S2 mtx_look_dir
#define SHARED_S3 func_01B03608
#include "shared/func_01B00D60_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
