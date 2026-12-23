#include "v6_runtime.h"

extern char D_01B08588[];

extern int printf(char *, ...);

#define SHARED_FN opus_ovl_run_before
#define SHARED_S1 printf
#define SHARED_S2 D_01B08588
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
