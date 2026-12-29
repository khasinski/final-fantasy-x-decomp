#include "opus_runtime.h"

extern char D_01B09B68[];

extern int printf(char *, ...);

#define SHARED_FN opus_ovl_run_before
#define SHARED_S1 printf
#define SHARED_S2 D_01B09B68
#include "opus_run_before.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
