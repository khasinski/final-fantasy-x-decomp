/* tu_120 0x170bc4-0x171530: high; unk_170BC4 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

#if VU0_ASM
INCLUDE_HASM("game/sa/sa_170BC4", SaMovAddMotionPrediction);

/* The movie dispatcher passes its second argument in a1. The routine widens
 * that signed offset and adds 24 to obtain the number of pixel groups. */
void SaMovPackDecodedToU8(void *context, int offset);
INCLUDE_HASM("game/sa/sa_170BC4", SaMovPackDecodedToU8);

void SaMovFillBlackMacroblock(void *buffer);
INCLUDE_HASM("game/sa/sa_170BC4", SaMovFillBlackMacroblock);

void SaMovClearMacroblock(void *buffer);
INCLUDE_HASM("game/sa/sa_170BC4", SaMovClearMacroblock);
#else
#include "sa_movie_c.h"
#endif

/* Expand one row of four quadwords into two interlaced rows.  When the two
 * fields share a source, load each pair only once. */
#define SA_COPY_FIELD_ROWS(dst, first, second, separate) do { \
    register u_long128 lo __asm__("$9"); /* DEBT(REG): lo in $9 holds the input row quadword held for the expanded field stores. */ \
    register u_long128 hi __asm__("$10"); /* DEBT(REG): hi in $10 holds the input row quadword held for the expanded field stores. */ \
    MMI_LQV(lo, 0, first); \
    MMI_LQV(hi, 16, first); \
    MMI_SQV(lo, 0, dst); \
    MMI_SQV(hi, 16, dst); \
    if (separate) { \
        MMI_LQV(lo, 0, second); \
        MMI_LQV(hi, 16, second); \
    } \
    MMI_SQV(lo, 64, dst); \
    MMI_SQV(hi, 80, dst); \
    MMI_LQV(lo, 32, first); \
    MMI_LQV(hi, 48, first); \
    MMI_SQV(lo, 32, dst); \
    MMI_SQV(hi, 48, dst); \
    if (separate) { \
        MMI_LQV(lo, 32, second); \
        MMI_LQV(hi, 48, second); \
    } \
    MMI_SQV(lo, 96, dst); \
    MMI_SQV(hi, 112, dst); \
} while (0)

static inline void saExpandFields(u64 dst, u64 first, u64 count, u64 second, int separate)
{
    register u64 groups __asm__("$8"); /* DEBT(REG): groups in $8 holds the number of field groups still to expand. */
    register u64 span __asm__("$9"); /* DEBT(REG): span in $9 holds the byte distance to the second output field. */
    register u64 back __asm__("$11"); /* DEBT(REG): back in $11 holds the advancing output cursor for the second field. */
    register u64 rows __asm__("$12"); /* DEBT(REG): rows in $12 holds the eight-row countdown within a field group. */

    MIPS_DMOVE(groups, count);
    MIPS_DMOVE(span, count);
    span <<= 10;
    back = dst + span;
    do {
        MIPS_DADDIU0(rows, 8);
        do {
            SA_COPY_FIELD_ROWS(dst, first, second, separate);
            first += 64;
            if (separate) {
                second += 64;
            }
            __asm__("" : "+r"(dst), "+r"(back)); /* DEBT(ORDER): Keep dst, first live here before the update of rows. */
            rows--;
            dst += 128;
        } while (rows != 0);

        MIPS_DADDIU0(rows, 8);
        do {
            SA_COPY_FIELD_ROWS(back, first, second, separate);
            first += 64;
            if (separate) {
                second += 64;
            }
            rows--;
            back += 128;
        } while (rows != 0);
        groups--;
    } while (groups != 0);
}

void SaExpandFieldsOneSource(u64 dst, u64 src, u64 groups)
{
    saExpandFields(dst, src, groups, src, 0);
}

void SaExpandFieldsTwoSources(u64 dst, u64 first, u64 groups, u64 second)
{
    saExpandFields(dst, first, groups, second, 1);
}

#if VU0_ASM
void task_init_asm(void);
INCLUDE_HASM("game/sa/sa_170BC4", task_init_asm);
#else
#include "sa_task_c.h"
#endif

void task_slot_free(void *task)
{
    MMI_SQ_ZERO(0xB0, task);
}

#if VU0_ASM /* otherwise in sa_task_c.h */
INCLUDE_HASM("game/sa/sa_170BC4", task_create_asm);

INCLUDE_HASM("game/sa/sa_170BC4", task_entry_asm);

INCLUDE_HASM("game/sa/sa_170BC4", task_run_asm);

INCLUDE_HASM("game/sa/sa_170BC4", task_wait);
#endif
