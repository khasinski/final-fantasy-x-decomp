#ifndef FFX_VARARGS_H
#define FFX_VARARGS_H

/* The compiler bundle has no stdarg.h. On the EE a va_list points at the saved argument registers: 8-byte slots just
 * below the stack arguments. VA_START_SLOTS takes the number of argument registers after the last named parameter. */
#if defined(_R5900) || defined(__R5900__)
typedef char *va_list;
#define VA_START_SLOTS(ap, last, slots) ((ap) = (char *)__builtin_next_arg(last) - (slots) * 8)
#define va_arg(ap, type) (*(type *)(((ap) += 8) - 8))
#define va_end(ap) ((void)0)
#else
typedef __builtin_va_list va_list;
#define VA_START_SLOTS(ap, last, slots) __builtin_va_start(ap, last)
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define va_end(ap) __builtin_va_end(ap)
#endif

#endif
