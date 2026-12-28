/* tu_120 0x170bc4-0x171530: high; unk_170BC4 (config/tu_map.tsv) */
/* Low-level code, mostly in assembly, for the movie player and the task switcher. The movie functions work on one
 * macroblock: add the motion prediction, pack the result to 8 bits, clear it, or fill it with black; movie_str.c
 * calls them. Two C functions without a caller interleave the rows of two picture fields. The task functions create,
 * run and suspend the tasks of sa_task.c. Other compilers use the C versions in sa_movie_c.h and sa_task_c.h. */
#include "common.h"
#include "vu0.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

#if VU0_ASM
INCLUDE_HASM("game/sa/sa_movie_task", SaMovAddMotionPrediction);

/* The movie dispatcher passes its second argument in a1. The routine widens
 * that signed offset and adds 24 to obtain the number of pixel groups. */
void SaMovPackDecodedToU8(void *context, int offset);
INCLUDE_HASM("game/sa/sa_movie_task", SaMovPackDecodedToU8);

void SaMovFillBlackMacroblock(void *buffer);
INCLUDE_HASM("game/sa/sa_movie_task", SaMovFillBlackMacroblock);

void SaMovClearMacroblock(void *buffer);
INCLUDE_HASM("game/sa/sa_movie_task", SaMovClearMacroblock);

void SaExpandFieldsOneSource(u8 *dst, const u8 *src, u64 groups);
INCLUDE_HASM("game/sa/sa_movie_task", SaExpandFieldsOneSource);

void SaExpandFieldsTwoSources(u8 *dst, const u8 *first, u64 groups, const u8 *second);
INCLUDE_HASM("game/sa/sa_movie_task", SaExpandFieldsTwoSources);
#else
#include "sa_movie_c.h"
#endif

#if VU0_ASM
void task_init_asm(void);
INCLUDE_HASM("game/sa/sa_movie_task", task_init_asm);
#else
#include "sa_task_c.h"
#endif

void task_slot_free(void *task)
{
    MMI_SQ_ZERO(0xB0, task);
}

#if VU0_ASM /* otherwise in sa_task_c.h */
INCLUDE_HASM("game/sa/sa_movie_task", task_create_asm);

INCLUDE_HASM("game/sa/sa_movie_task", task_entry_asm);

INCLUDE_HASM("game/sa/sa_movie_task", task_run_asm);

INCLUDE_HASM("game/sa/sa_movie_task", task_wait);
#endif
