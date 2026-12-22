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

#endif
