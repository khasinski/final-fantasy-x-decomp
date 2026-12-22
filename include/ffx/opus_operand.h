#ifndef FFX_OPUS_OPERAND_H
#define FFX_OPUS_OPERAND_H

#include "ffx/types.h"

/* The opcode determines whether to sign-extend a byte or halfword before
 * addressing the slot. A vector operand points to its first component. */
/* DEBT(CAST): the bytecode addresses aligned floats by byte displacement. */
#define OPUS_FLOAT_AT(sub, byteOffset) ((float *)((u8 *)(sub) + (byteOffset)))

/* The top bit of a stored task pc marks an instruction of the second pass. No valid pointer has this bit. */
#define OPUS_PC_SECOND_PASS ((uptr)1 << (sizeof(uptr) * 8 - 1))

/* Slot operands count bytes, including signed displacements from a8.
 * Halfword instructions require an aligned destination. */
#define OPUS_BYTES_AT(sub, offset) ((u8 *)(sub) + (offset))
#define OPUS_SCRATCH(sub) OPUS_BYTES_AT(sub, offsetof(ScriptSub, a8))
/* DEBT(CAST): the script selects a halfword within the slot by byte address. */
#define OPUS_HALFWORDS_AT(sub, offset) ((u16 *)OPUS_BYTES_AT(sub, offset))

/* DEBT(CAST): EE copies a parameter in one aligned lq/sq pair. A struct
 * assignment on this compiler splits the transfer into smaller loads. */
#define OPUS_PARAM_QUAD(param) (*(u_long128 *)&(param))

/* A branch stores a signed 16-bit displacement in bytes from its opcode. */
static inline u16 *opusJumpAt(u16 *pc, int operand)
{
    /* DEBT(CAST): the instruction stream is word-aligned but offsets count bytes. */
    return (u16 *)((u8 *)pc + (s16)pc[operand]);
}

#endif
