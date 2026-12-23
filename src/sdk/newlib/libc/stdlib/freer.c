/* _free_r. Newlib's makefile compiles mallocr.c once for each function, here with -DDEFINE_FREE. */
#define DEFINE_FREE
#include "mallocr.c"
