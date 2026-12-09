/* tu_120 0x170bc4-0x171530: high; unk_170BC4 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r1.h"
#include "ffx/g1.h"

INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00170BC4);

/* The movie dispatcher passes its second argument in a1. The routine widens
 * that signed offset and adds 24 to obtain the number of pixel groups. */
void func_00170D4C(void *context, int offset);
INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00170D4C);

void func_00170DC4(void *buffer);
INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00170DC4);

void func_00170E14(void *buffer);
INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00170E14);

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

    __asm__ volatile("daddu %0, $0, %1" : "=r"(groups) : "r"(count));
    __asm__ volatile("daddu %0, $0, %1" : "=r"(span) : "r"(count));
    span <<= 10;
    back = dst + span;
    __asm__ volatile("" : "+r"(back)); /* DEBT(ORDER): Keep back live here before entry to the loop. */
    do {
        __asm__ volatile("daddiu %0, $0, 8" : "=r"(rows));
        do {
            SA_COPY_FIELD_ROWS(dst, first, second, separate);
            first += 64;
            if (separate) {
                second += 64;
            }
            __asm__ volatile("" : "+r"(dst) : "r"(first)); /* DEBT(ORDER): Keep dst, first live here before the update of rows. */
            rows--;
            dst += 128;
        } while (rows != 0);

        __asm__ volatile("daddiu %0, $0, 8" : "=r"(rows));
        do {
            SA_COPY_FIELD_ROWS(back, first, second, separate);
            first += 64;
            if (separate) {
                second += 64;
            }
            __asm__ volatile("" : "+r"(back) : "r"(first)); /* DEBT(ORDER): Keep back, first live here before the update of rows. */
            rows--;
            back += 128;
        } while (rows != 0);
        groups--;
        __asm__ volatile("" : "+r"(groups)); /* DEBT(ORDER): Keep the decremented field-group count for the loop-back test after both fields advance. */
    } while (groups != 0);
}

void func_00170E3C(u64 dst, u64 src, u64 groups)
{
    saExpandFields(dst, src, groups, src, 0);
}

void func_00170EE8(u64 dst, u64 first, u64 groups, u64 second)
{
    saExpandFields(dst, first, groups, second, 1);
}

void func_00170FBC(void);
INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00170FBC);

void func_00170FF8(void *task)
{
    MMI_SQ_ZERO(0xB0, task);
}

INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00171004);

INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_00171090);

INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_001710D4);

INCLUDE_ASM("build/ee_asm/game/sa/sa_170BC4", func_0017135C);
