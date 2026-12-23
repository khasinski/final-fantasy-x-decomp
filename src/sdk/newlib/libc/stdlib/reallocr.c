/* _realloc_r. Newlib's makefile compiles mallocr.c once for each function, here with -DDEFINE_REALLOC. */
#define DEFINE_REALLOC
#include "mallocr.c"
