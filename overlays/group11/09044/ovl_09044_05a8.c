#include "v6_runtime.h"

extern char D_01B09B68[];

extern int func_002EF240(char *, ...);

#define SHARED_FN opus_ovl_run_before
#define SHARED_S1 func_002EF240
#define SHARED_S2 D_01B09B68
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
