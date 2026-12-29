#ifndef FFX_OPUS_OPERAND_H
#define FFX_OPUS_OPERAND_H

#include "ffx/types.h"

/* The discs before International use the earlier OP script command set. */
#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28) || \
    defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA) || defined(FFX_TARGET_OCT26) || defined(FFX_TARGET_USA)
#define FFX_OP_EARLY
#endif

/* The North American retail build added palette scaling and weapon tint commands. */
#if defined(FFX_OP_EARLY) && !defined(FFX_TARGET_USA)
#define FFX_OP_PRE_US
#endif

/* The top bit of a stored task pc marks an instruction of the second pass. No valid pointer has this bit. */
#define OPUS_PC_SECOND_PASS ((uptr)1 << (sizeof(uptr) * 8 - 1))

/* Both branches and slot operands count bytes. The opcode selects the
 * origin (PC, slot or slot scratch area) and the sign of the displacement.
 * The stream supplies aligned addresses for halfwords and floats. */
#define OPUS_BYTES_AT(base, displacement) ((u8 *)(base) + (displacement))
#define OPUS_SCRATCH(sub) OPUS_BYTES_AT(sub, offsetof(ScriptSub, scratch))
#define OPUS_FLOAT_AT(sub, offset) ((float *)OPUS_BYTES_AT(sub, offset))
#define OPUS_HALFWORDS_AT(sub, offset) ((u16 *)OPUS_BYTES_AT(sub, offset))

/* DEBT(CAST): EE copies a parameter in one aligned lq/sq pair. A struct
 * assignment on this compiler splits the transfer into smaller loads. */
#define OPUS_PARAM_QUAD(param) (*(u_long128 *)&(param))

/* A branch stores a signed 16-bit displacement in bytes from its opcode. */
static inline u16 *opusJumpAt(u16 *pc, int operand)
{
    return OPUS_HALFWORDS_AT(pc, (s16)pc[operand]);
}

#endif
