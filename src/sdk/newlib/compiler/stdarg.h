/* The compiler's <stdarg.h> for the EE calling convention (EABI, single-precision FPU), without varargs.h support.
   Written for this project.

   A variadic function saves the unused ones of its 8 integer argument registers just below the arguments on the
   stack, so all variable arguments lie in a row of 8-byte slots. A float is passed as a double, which has no FPU
   register on the EE. */
#if !defined(_R5900) && !defined(__R5900__)
#include_next <stdarg.h>
#else
#ifndef _STDARG_H
#define _STDARG_H
#define _ANSI_STDARG_H_

typedef char *__gnuc_va_list;
typedef __gnuc_va_list va_list;

/* __builtin_args_info(2): integer argument registers taken by the named parameters */
#define va_start(ap, last) \
    (ap = (__gnuc_va_list) __builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, type) (*(type *) (void *) ((ap += 8) - 8))
#define va_end(ap) ((void) 0)

#endif
#endif
