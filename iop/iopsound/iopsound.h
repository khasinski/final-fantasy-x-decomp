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

/* Status bit operations return the updated mask. */
s32 func_00F038(s32 bit);
s32 func_00F084(s32 bit);
s32 func_00F0D4(s32 bit);
s32 func_00F120(s32 bit);

/* Memory and DMA services shared by the sound driver. */
s32 func_009360(const void *source, void *target, s32 size);
s32 func_0093C8(void *dst, s32 size, s32 val);
s32 func_009834(void *block);
void *func_009948(s32 size);
s32 func_00FD60(s32 ch, s32 mode, void *iop_addr, u32 size, void *start_addr);
s32 func_010028(void *src, void *dst, s32 size, s32 attr);

/* Tier-1 single-instruction IOP hardware primitives (docs/ASM_POLICY.md). */
#define IOP_GET_SP(dst) __asm__ volatile("ori %0, $sp, 0" : "=r"(dst))
#define IOP_NOP()       __asm__ volatile("nop")

/* IOPSOUND.IRX imported library stubs (12 libraries, 67 stubs) */

#define IMPORT_LIBRARY(name, major, minor)
#define IMPORT_FUNCTION(name, ordinal) extern s32 imp_##name##_##ordinal();
#define END_IMPORT_LIBRARY()
#include "imports.inc"

#define IOP_SOUND_SEPTEMBER (IOP_SOUND_VERSION == 0x20b || IOP_SOUND_VERSION == 0x20d)
#undef END_IMPORT_LIBRARY
#undef IMPORT_FUNCTION
#undef IMPORT_LIBRARY

/* The first Japanese driver has no 16-bit field at Track + 0x128.
 * Later fields move by two bytes, while the aligned stride stays 0x13c. */
#if IOP_SOUND_VERSION == 0x136
#define IOP_TRACK_TAIL(offset) ((offset) - 2)
#else
#define IOP_TRACK_TAIL(offset) (offset)
#endif

#endif /* FFX_IOPSOUND_H */
