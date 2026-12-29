#ifndef FFX_SA_MOVIE_C_H
#define FFX_SA_MOVIE_C_H

/* C versions of the handwritten macroblock functions of sa_movie_task.c, for compilers that do not target the EE.
 * A macroblock has 16x16 luma values, then 8x8 Cb and 8x8 Cr. The values are s16 before and u8 after packing. */
#include "ffx/movie_work.h"

typedef struct {
    s16 y[16][16];
    s16 chroma[2][8][8];
} SaMacroblock;

typedef struct {
    u8 y[16][16];
    u8 chroma[2][8][8];
} SaPackedMacroblock;

static inline s16 saAddSaturated(s16 a, s16 b)
{
    int sum = a + b;

    return sum > 0x7FFF ? 0x7FFF : sum < -0x8000 ? -0x8000 : sum;
}

/* 0..255. MovWork.sampleLimit holds eight times the limit 0x7F00: adding it saturates large values (signed), subtracting it cuts
 * negative ones (unsigned). */
static inline u8 saPackSample(s16 value, const u16 *limit)
{
    u16 sum = (u16)saAddSaturated(value, (s16)*limit);

    return sum > *limit ? (u8)(sum - *limit) : 0;
}

/* `rows` rows of one plane: out = pack(residual + prediction). The prediction starts at column x of the block pair
 * left, right. All rows have `width` values. */
static inline void saPredictRows(u8 *out, const s16 *residual, const s16 *left, const s16 *right, int x, int width, int rows,
                                 const u16 *limit)
{
    int i;

    for (; rows > 0; rows--) {
        for (i = 0; i < width; i++) {
            s16 predicted = x + i < width ? left[x + i] : right[x + i - width];

            out[i] = saPackSample(saAddSaturated(residual[i], predicted), &limit[i & 7]);
        }
        out += width;
        residual += width;
        left += width;
        right += width;
    }
}

/* One plane from the four reference blocks, which are the corners of a 2 x 2 square, at the offset x, y */
static inline void saPredictPlane(u8 *out, const s16 *residual, const s16 *const *corner, int x, int y, int width,
                                  const u16 *limit)
{
    int upper = width - y;

    saPredictRows(out, residual, corner[0] + y * width, corner[1] + y * width, x, width, upper, limit);
    saPredictRows(out + upper * width, residual + upper * width, corner[2], corner[3], x, width, y, limit);
}

/* ((MovWork *)work)->outputPtr = residual block + reference at (motionX, motionY), which are 0..15 */
void SaMovAddMotionPrediction(void *context)
{
    MovWork *work = context;
    const SaMacroblock *residual = (const SaMacroblock *)work->decodedPtr;
    SaPackedMacroblock *out = (SaPackedMacroblock *)work->outputPtr;
    const u16 *limit = (const u16 *)work->sampleLimit;
    const s16 *corner[4];
    int plane;
    int i;

    for (i = 0; i < 4; i++) {
        corner[i] = ((const SaMacroblock *)work->blk[i])->y[0];
    }
    saPredictPlane(out->y[0], residual->y[0], corner, work->motionX, work->motionY, 16, limit);
    for (plane = 0; plane < 2; plane++) {
        for (i = 0; i < 4; i++) {
            corner[i] = ((const SaMacroblock *)work->blk[i])->chroma[plane][0];
        }
        saPredictPlane(out->chroma[plane][0], residual->chroma[plane][0], corner, work->motionX >> 1, work->motionY >> 1, 8,
                       limit);
    }
}

/* Packs offset + 24 groups of 32 values from decodedPtr to outputPtr. The movie code calls it with offset 0. That is twice the
 * size of a macroblock: the second half is not used and overwrites reference[0], which intra pictures do not need. It
 * also reads values that it wrote before, so each group is read as a whole first, as the original does. */
void SaMovPackDecodedToU8(void *context, int offset)
{
    MovWork *work = context;
    const u8 *in = work->decodedPtr;
    const u16 *limit = (const u16 *)work->sampleLimit;
    u8 *out = work->outputPtr;
    int groups = offset + 24;
    int i;

    do {
        s16 value[32];

        __builtin_memcpy(value, in, sizeof(value));
        for (i = 0; i < 32; i++) {
            out[i] = saPackSample(value[i], &limit[i & 7]);
        }
        in += sizeof(value);
        out += 32;
    } while (--groups != 0);
}

void SaMovFillBlackMacroblock(void *buffer)
{
    SaMacroblock *block = buffer;
    int i;

    __builtin_memset(block->y, 0, sizeof(block->y));
    for (i = 0; i < 2 * 8 * 8; i++) {
        block->chroma[0][0][i] = 0x80;
    }
}

/* Clears a macroblock */
void SaMovClearMacroblock(void *buffer)
{
    __builtin_memset(buffer, 0, sizeof(SaMacroblock));
}

/* Eight pairs of 64-byte rows: one of the first field, then one of the second */
static inline u8 *saInterleaveRows(u8 *dst, const u8 *first, const u8 *second)
{
    int row;

    for (row = 0; row < 8; row++) {
        __builtin_memcpy(dst, first, 64);
        __builtin_memcpy(dst + 64, second, 64);
        dst += 2 * 64;
        first += 64;
        second += 64;
    }
    return dst;
}

/* Expands two fields into full frames. Of the 16 rows of a group, the first eight go to the upper half of the output and the
 * other eight to the lower half, which begins behind the upper rows of all groups. */
void SaExpandFieldsTwoSources(u8 *dst, const u8 *first, u64 groups, const u8 *second)
{
    u8 *lower = dst + groups * 1024;

    do {
        dst = saInterleaveRows(dst, first, second);
        lower = saInterleaveRows(lower, first + 8 * 64, second + 8 * 64);
        first += 16 * 64;
        second += 16 * 64;
    } while (--groups != 0);
}

/* The same with every row doubled */
void SaExpandFieldsOneSource(u8 *dst, const u8 *src, u64 groups)
{
    SaExpandFieldsTwoSources(dst, src, groups, src);
}

#endif
