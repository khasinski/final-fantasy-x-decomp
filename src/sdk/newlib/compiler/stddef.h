/* The part of the compiler's <stddef.h> that newlib uses. Written for this project. */
#if !defined(_R5900) && !defined(__R5900__)
#include_next <stddef.h>
#else
#ifndef _STDDEF_H
#define _STDDEF_H

typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#ifndef __cplusplus
typedef __WCHAR_TYPE__ wchar_t;
#endif

#ifndef NULL
#define NULL 0
#endif
#define offsetof(type, member) ((size_t) & ((type *) 0)->member)

#endif
#endif
