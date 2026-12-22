#ifndef FFX_DISC_PTR_H
#define FFX_DISC_PTR_H

#include "common.h"

/* Files loaded from the disc keep addresses in 32-bit words, first as offsets and, after relocation, as pointers.
 * These words must stay 32 bits wide so that the struct still describes the file. On the EE the macros are plain
 * casts. A 64-bit host cannot store a pointer in the word and has to supply its own pair before this header. */
#ifndef DISC_PTR
#define DISC_PTR(type, word) ((type *)(uptr)(word))
#define DISC_ADDR(pointer) ((u32)(uptr)(pointer))
#endif

/* The same for a word in memory: DISC_GET reads its address, DISC_SET stores a 32-bit value and DISC_MOVE adds an
 * offset. On the EE these are pointer accesses, so the compiler may assume that they do not change integers or
 * pointers to other types. Use one type for all such accesses to a word. */
#if defined(_R5900) || defined(__R5900__)
#define DISC_GET(type, word) (((struct { type *pointer; } *)&(word))->pointer)
#define DISC_SET(type, word, value) (DISC_GET(type, word) = (type *)(value))
#define DISC_MOVE(type, word, offset) DISC_SET(type, word, (s32)DISC_GET(type, word) + (offset))
#else
#define DISC_GET(type, word) DISC_PTR(type, word)
#define DISC_SET(type, word, value) ((word) = (value))
#define DISC_MOVE(type, word, offset) ((word) += (offset))
#endif

/* Type of a word that the original declares as a pointer. A u32 there changes the alias analysis of the EE compiler,
 * and with it the order of loads and stores. Read the word with DISC_PTR and write it with DISC_STORE. */
#if defined(_R5900) || defined(__R5900__)
#define DISC_WORD(type) type *
#else
#define DISC_WORD(type) u32
#endif
#define DISC_STORE(word, pointer) ((word) = (__typeof__(word))DISC_ADDR(pointer))

#endif
