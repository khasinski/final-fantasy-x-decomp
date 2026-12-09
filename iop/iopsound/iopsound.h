#ifndef FFX_IOPSOUND_H
#define FFX_IOPSOUND_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Tier-1 single-instruction IOP hardware primitives (docs/ASM_POLICY.md). */
#define IOP_GET_SP(dst) __asm__ volatile("ori %0, $sp, 0" : "=r"(dst))
#define IOP_NOP()       __asm__ volatile("nop")

/* IOPSOUND.IRX imported library stubs (12 libraries, 67 stubs) */

#define IMPORT_LIBRARY(name, major, minor)
#define IMPORT_FUNCTION(name, ordinal) extern s32 imp_##name##_##ordinal();
#define END_IMPORT_LIBRARY()
#include "imports.inc"
#undef END_IMPORT_LIBRARY
#undef IMPORT_FUNCTION
#undef IMPORT_LIBRARY

#endif /* FFX_IOPSOUND_H */
