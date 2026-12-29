/* tu_328 0x2b33f8-0x2b4630: low; ~op (config/tu_map.tsv) */
/* Low-level helpers of the effect scripts in op/. Main groups: a stack allocator for the scratchpad, also used by the
 * Sphere Grid and the movie player; random numbers from VU0; and the ring buffers of points from which opp_anim.c
 * draws trails. Most of the rest is for debugging: pad state, reading test files, memory dumps, text output and
 * drawing a spline on the screen. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_env.h"
#include "ffx/menu_to_ext.h" /* SCE_GIF_SET_TAG */
#include "ffx/assert_funcs.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ffx/op_pad.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_cd.h"
#include "op_vu0.h"

extern u32 g_OpFrameCounter;
extern char g_OpSprAllocErrMsg[];
extern char g_OpSprRevAllocErrMsg[];
extern char g_OpSprFreeErrMsg[];
extern char g_OpSprRevFreeErrMsg[];

/* A sprite of the spline drawing: a colored rectangle around a point */
typedef struct SplineMark {
    s32 rgba[4];
    Qword corner0;
    Qword corner1;
} SplineMark;

typedef struct SplinePacket {
    OpDmaTag dma;
    GifPacketTag gif;
    SplineMark marks[0];
} SplinePacket;

#define SPLINE_STEPS 50

/* Draws a spline for debugging: SPLINE_STEPS small marks that move along it with the frame counter, and a large mark at
 * each of its points, all pulsing in gray. The packet goes to the GS over PATH3. */
void op_spline_draw_path3(float *points, float *table, int pointCount, void *matrix, u8 *packet)
{
    float position[4];
    SplinePacket *head = (SplinePacket *)packet;
    SplineMark *mark;
    float phase;
    int pulse;
    int i;
    int steps = SPLINE_STEPS;
    float *point;

    /* Form EOP in the loop count before widening. The two doubleword
     * stores precede the frame counter load on EE. */
    u64 *tag = &head->gif.tag;
    u64 *regs = &head->gif.registers;
    *tag = SCE_GIF_SET_TAG((pointCount + steps) | GIF_TAG_EOP, 0, 1, GS_PRIM_SPRITE, 0, 3);
    *regs = GIF_REGS3(GIF_REG_RGBAQ, GIF_REG_XYZF2, GIF_REG_XYZF2);
    mark = head->marks;
    phase = (float)(g_OpFrameCounter & 0xF);
    phase = phase * (1.0f / 16.0f) / SPLINE_STEPS;
    pulse = g_OpFrameCounter & 0x1F;
    point = position;
    if (pulse >= 0x10) {
        pulse = (0x1F - pulse) << 3;
    } else {
        pulse <<= 3;
    }
    for (i = 0; i < steps; i++) {
        double step = (float)i;
        float t = step * 0.02 + phase; /* 1.0 / SPLINE_STEPS */

        op_spline_xyz(point, t, points, table, pointCount);
        point[3] = 1.0f;
        sceVu0RotTransPers(&mark->corner0, matrix, point, 0);
        MMI_COPY_VEC_V0_MEM(&mark->corner1, &mark->corner0);
        mark->corner0.ui32[0] -= 8;
        mark->corner0.ui32[1] -= 8;
        mark->corner1.ui32[0] += 8;
        mark->corner1.ui32[1] += 8;
        mark->rgba[0] = 0x80 - pulse;
        mark->rgba[1] = 0x80 - pulse;
        mark->rgba[2] = 0x80 - pulse;
        mark->rgba[3] = 0x80;
        mark++;
    }
    pulse = g_OpFrameCounter & 0x1F;
    point = points;
    if (pulse >= 0x10) {
        pulse = (0x1F - pulse) << 3;
    } else {
        pulse <<= 3;
    }
    for (i = 0; i < pointCount; i++) {
        point[3] = 1.0f;
        sceVu0RotTransPers(&mark->corner0, matrix, point, 0);
        MMI_COPY_VEC_V0_MEM(&mark->corner1, &mark->corner0);
        mark->corner0.ui32[0] -= 0x30;
        mark->corner0.ui32[1] -= 0x18;
        mark->corner1.ui32[0] += 0x30;
        mark->corner1.ui32[1] += 0x18;
        mark->rgba[0] = 0x80 - pulse;
        mark->rgba[1] = 0x80 - pulse;
        mark->rgba[2] = 0x80 - pulse;
        mark->rgba[3] = 0x80;
        mark++;
        point += 4;
    }
    i = (u8 *)mark - packet;
    i = i / 16 - 1; /* quadwords behind the DMA tag */
    MMI_SQ_ZERO(0x0, head);
    head->dma.tag = i + DMA_TAG_END(0);
    FlushCache(0);
    EE_PROTO(void (*)(int, int), sceGsSyncPath)(0, 0);
    sceDmaSend(g_OpDmaGif, packet);
    sceGsSyncPath(0, 0);
}


void op_view_screen_set(void)
{
    sceVu0ViewScreenMatrix(g_OpViewScreenMatrix, 512.0f, 0.8f, 0.87285f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
}

int op_gif_dma_wait(void)
{
    if (GIF_CHCR & DMA_CHCR_STR) {
        op_gif_dma_wait();
    }
    NO_RESULT;
}

void func_002B37A0(void) {
}

void func_002B37A8(void) {
}

void func_002B37B0(void) {
}

void func_002B37B8(void) {
}

void ops_init_spr(void)
{
    g_OpScratchStack.address[0] = OP_SPR_BASE;
    g_OpSprTailStack.address[0] = OP_SPR_END;
    g_OpScratchStackIdx = 0;
    g_OpSprTailTop = 0;
}

void func_002B37F0(void) {
}

extern OpPadState g_OpPadState[];

/* Buttons of a pad for the debug functions; repeat gives a held button again after 12 calls, then at each call. */
void op_pad_set(int pad, int unused_arg, u16 buttons)
{
    u8 unused_stack[0x20]; /* DEBT(PADDING): the original frame has 32 unused bytes here */
    OpDebugControls *debug = &g_OpDebugControls;
    OpPadState *state;

    if (g_OpDebugMode != 0) {
        state = &g_OpPadState[pad];
        if (debug->padEnabled == 0) {
            buttons = 0;
        }
        state->last = state->now;
        if (buttons != state->now) {
            state->repeat = buttons;
            state->timer = 12;
        } else if (--state->timer != 0) {
            state->repeat = 0;
        } else {
            state->repeat = buttons;
            state->timer = 1;
        }
        state->now = buttons;
        state->pressed = (buttons ^ state->last) & buttons;
    }
}

/* libgcc exit, a reserved builtin in the name map. */
void func_002EA328(int status) __attribute__((noreturn));

/* Takes size bytes from the lower end of the scratchpad. The blocks form a stack: op_spr_free needs the same size. */
void *op_spr_alloc(s32 size) {
    s32 level = g_OpScratchStackIdx;
    sptr address;
    sptr end;
    if (level < OP_SCRATCH_DEPTH - 1) {
        address = g_OpScratchStack.address[level];
        end = address + size;
        if (end <= (sptr)g_OpSprTailStack.address[g_OpSprTailTop]) {
            level++;
            g_OpScratchStackIdx = level;
            g_OpScratchStack.address[level] = end;
            return (void *)address;
        }
    }
    OP_SPR_DUMP->size = size;
    MIPS_STORE_RA_SPR(0x3FF0);
    OpDebugPrintf(g_OpSprAllocErrMsg);
    func_002EA328(1);
}

/* The same from the upper end. It reserves nothing: the new entry gets the old top, not the address of the block. The
 * lower limit is read with the level of this stack, not that of the other one. */
sptr op_spr_rev_alloc(s32 size) {
    s32 level = g_OpSprTailTop;
    sptr top;
    sptr address;
    if (level < OP_SCRATCH_DEPTH - 1) {
        top = g_OpSprTailStack.address[level];
        address = top - size;
        if (address >= (sptr)g_OpScratchStack.address[level]) {
            level++;
            g_OpSprTailTop = level;
            g_OpSprTailStack.address[level] = top;
            return address;
        }
    }
    OpDebugPrintf(g_OpSprRevAllocErrMsg);
    *(s32 *)0 = 0;
    NO_RESULT;
}

void op_spr_free(s32 size) {
    s32 level = g_OpScratchStackIdx;
    s32 prev;
    if (level > 0) {
        prev = level - 1;
        if ((s32)(g_OpScratchStack.address[level] - g_OpScratchStack.address[prev]) == size) {
            g_OpScratchStackIdx = prev;
            return;
        }
    }
    OP_SPR_DUMP->size = size;
    MIPS_STORE_RA_SPR(0x3FF0);
    OpDebugPrintf(g_OpSprFreeErrMsg);
    func_002EA328(1);
}

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-managed return address. */
void op_spr_rev_free(s32 size) {
    s32 level = g_OpSprTailTop;
    s32 prev;
    if (level > 0) {
        prev = level - 1;
        if ((s32)(g_OpSprTailStack.address[prev] - g_OpSprTailStack.address[level]) == size) {
            g_OpSprTailTop = prev;
            return;
        }
    }
    MIPS_STORE_RA_NOP(0x70003F00);
    OpDebugPrintf(g_OpSprRevFreeErrMsg);
    *(s32 *)0 = 0;
}

s32 op_spr_rev_check(s32 size) {
    if (size + (sptr)&g_OpScratchStack > (sptr)g_OpSprTailStack.address[g_OpSprTailTop + 1]) {
        return -1;
    }
    return 0;
}

s32 op_spr_check(s32 size) {
    if ((sptr)&g_OpSprTailStack - size < (sptr)g_OpScratchStack.address[g_OpScratchStackIdx + 1]) {
        return -1;
    }
    return 0;
}

void op_file_read_forced(const char *path, void *buffer)
{
    s8 saved;
    saved = g_OpRuntimeState.fileReadEnabled;
    g_OpRuntimeState.fileReadEnabled = 1;
    op_file_read(path, buffer);
    g_OpRuntimeState.fileReadEnabled = saved;
}

extern char g_OpFileOpenErrFmt[];
extern char g_OpFileReadFmt[];

/* Reads a whole file from the host; returns its size, or 0. Only for debugging. */
int op_file_read(const char *path, void *buffer)
{
    char msg[0x400];
    int fd;
    int size;

    if (g_OpRuntimeState.mirror == 0 || g_OpRuntimeState.fileReadEnabled == 0) {
        return 0;
    }
    fd = sceOpen(path, 1);
    if (fd < 0) {
        OpDebugPrintf(g_OpFileOpenErrFmt, path);
        func_002EA328(1);
    }
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    sprintf(msg, g_OpFileReadFmt, path, buffer, size);
    OpDebugPrintf(msg);
    if (size != sceRead(fd, buffer, size)) {
        size = 0;
    }
    sceClose(fd);
    FlushCache(0);
    return size;
}

/* Size of a file on the host, 0 if there is none or outside debug mode */
int op_debug_file_size_get(const char *path)
{
    u8 unused[0x400]; /* DEBT(PADDING): the original frame has 1024 unused bytes, perhaps a path buffer */
    int fd;
    int size;

    if (g_OpDebugMode == 0) {
        return 0;
    }
    fd = sceOpen(path, 1);
    if (fd < 0) {
        OpDebugPrintf(g_OpFileOpenErrFmt, path);
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    return size;
}

int op_irandom(int range)
{
    int value;

    OP_RAND_INT(value, range);
    return value;
}

int op_irandom_p(int range)
{
    int value;

    OP_RAND_INT_POSITIVE(value, range);
    return value;
}

static inline float scaledOpRandom(float range, int signedRange)
{
    u32 bits;
    float result;

    if (signedRange) {
        OP_RAND_FLOAT(result, bits, range);
    } else {
        OP_RAND_FLOAT_POSITIVE(result, bits, range);
    }
    return result;
}

float op_random(float range)
{
    return scaledOpRandom(range, 1);
}

float op_random_p(float range)
{
    return scaledOpRandom(range, 0);
}

float op_random_min_ratio(float range, float minimum);
#if VU0_ASM
INCLUDE_HASM("game/op/op_scratch", op_random_min_ratio);
#else
/* A random number whose size is between minimum * range and range, with a random sign */
float op_random_min_ratio(float range, float minimum)
{
    float value = vu0m_rand_reseed() * 2.0f - 3.0f; /* -1..1 */
    float scaled = (1.0f - minimum) * value;

    return (value < 0.0f ? scaled - minimum : scaled + minimum) * range;
}
#endif



void op_mfifo_init(OpPointFifo *fifo, u16 type, u16 flags, s32 capacity)
{
    MMI_SQ_ZERO(0, fifo);
    fifo->type = type;
    fifo->flags = flags;
    fifo->capacity = capacity;
    fifo->head = 0xFFFF;
}

int op_mfifo_reset_data(OpPointFifo *fifo, const float *point, u16 parameter)
{
    int i;

    for (i = 0; i < fifo->capacity; i++) {
        op_mfifo_set(fifo, point, 0, parameter);
    }
    NO_RESULT;
}

void op_mfifo_set(OpPointFifo *fifo, const float *position, int prepend, u16 parameter)
{
    u8 *points = (u8 *)fifo->points;
    u16 value; /* first the byte offset of the point, then the new count */
    u32 count;

    if (!prepend) {
        value = ++fifo->head;
        value = value % fifo->capacity * sizeof(OpFifoPoint);
        *(u_long128 *)(points + value) = *(const u_long128 *)position;
        value = fifo->count + 1;
        if (value <= fifo->capacity) {
            fifo->count = value;
        }
        if (parameter) {
            fifo->parameter = parameter;
        }
    } else {
        count = fifo->count;
        if ((u16)count < fifo->capacity) {
            if ((u16)count == 0) {
                value = 0;
                fifo->head++;
            } else {
                value = fifo->head - count;
                value = value % fifo->capacity * sizeof(OpFifoPoint);
            }
            *(u_long128 *)(points + value) = *(const u_long128 *)position;
            fifo->count = count + 1;
        }
    }
    if (fifo->flags & OP_FIFO_TRACK_DISTANCE) {
        /* Store in every point its distance along the trail, from the newest to the oldest. */
        u32 capacity;
        u32 index;
        u32 slot;
        int length;
        int i;
        int hasOlder;
        /* DEBT(REG): without t1 and t3 the point base moves out of t2.
         * Keep v0 for the store of the initial distance in the delay slot. */
        register u32 offset __asm__("$9");
        register OpFifoPoint *newest __asm__("$2");

        OP_FIFO_LENGTH_BEGIN();
        capacity = fifo->capacity;
        index = fifo->head;
        slot = index % capacity;
        length = fifo->count;
        i = 1;
        hasOlder = i < length;
        offset = slot * sizeof(OpFifoPoint);
        newest = (OpFifoPoint *)(points + offset);
        __asm__("" : : "r"(slot), "r"(newest)); /* DEBT(ORDER): Keep slot live here before the update of offset. */
        newest->point.distance.bits = 0;
        if (hasOlder) {
            for (; i < length; i++) {
                u32 currentSlot = index % capacity;
                u32 previousIndex = (u16)(index - 1);
                /* DEBT(REG): freeing a1 swaps the head and capacity registers. */
                register u32 previousSlot __asm__("$5") = previousIndex % capacity;
                register u32 previousOffset __asm__("$11");

                offset = currentSlot * sizeof(OpFifoPoint);
                __asm__("" : : "r"(currentSlot)); /* DEBT(ORDER): Keep currentSlot live here before the update of currentOffset. */
                previousOffset = previousSlot * sizeof(OpFifoPoint);
                OP_FIFO_LENGTH_ADD(points, offset, previousOffset);
                index = previousIndex;
            }
        }
    }
}

extern char g_OpDumpWordsHeaderFmt[];
extern char g_OpDumpWordsRowFmt[];
/* Prints size bytes as words, eight in a line. */
void op_dump_words(const int *p, const char *label, int size)
{
    int n = size / 32;

    OpDebugPrintf(g_OpDumpWordsHeaderFmt, size, label, p);
    for (; n > 0; n--, p += 8) {
        OpDebugPrintf(g_OpDumpWordsRowFmt, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
    }
}

void op_dump_words_256(const void *data, const char *label) {
    op_dump_words(data, label, 0x100);
}

void op_dump_words_128(const void *data, const char *label) {
    op_dump_words(data, label, 0x80);
}

void op_dump_words_64(const void *data, const char *label) {
    op_dump_words(data, label, 0x40);
}

void op_dump_words_32(const void *data, const char *label) {
    op_dump_words(data, label, 0x20);
}

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, hand-managed return address, hand-managed stack pointer. */
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
#define OP_PRIMARY_ENABLED 0
#if VU0_ASM
extern u8 g_OpNumEnabled __asm__("g_OpRuntimeState+16");
#endif
#else
#define OP_PRIMARY_ENABLED g_OpRuntimeState.primary
#endif
void op_num(const char *fmt, ...)
{
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
#if VU0_ASM
    u8 enabled;
    __asm__ volatile("" : : "m"(g_OpNumEnabled) : "memory"); /* DEBT(ORDER): save variadic arguments before testing the flag. */
    enabled = *(volatile u8 *)&g_OpNumEnabled;
#else
    u8 enabled = g_OpRuntimeState.mirror;
#endif
    if (enabled) {
        OP_NUM_FORWARD_SINGLE(fmt);
    }
#else
    OP_NUM_FORWARD(&g_OpRuntimeState, fmt);
#endif
}

/* These debug text calls go outside the resident image. With both outputs
 * enabled each call is issued twice, even when the arguments are identical. */
void func_002B4220(s32 address) {
    if (OP_PRIMARY_ENABLED) {
        func_20662E8(address);
    }
    if (g_OpRuntimeState.mirror) {
        func_20662E8(address);
    }
}

void func_002B4280(s32 address) {
    if (OP_PRIMARY_ENABLED) {
        func_20663D0(address);
    }
    if (g_OpRuntimeState.mirror) {
        func_20663D0(address);
    }
}

void func_002B42E0(s32 a) {
    if (OP_PRIMARY_ENABLED) {
        func_2066450(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2066450(a);
    }
}

void func_002B4340(void) {
    if (OP_PRIMARY_ENABLED) {
        func_2066460();
    }
    if (g_OpRuntimeState.mirror) {
        func_2066460();
    }
}

void op_num_xy_set(s32 x, s32 y) {
    if (OP_PRIMARY_ENABLED) {
        func_20675D8(x, y);
    }
    if (g_OpRuntimeState.mirror) {
        func_20675D8(x, y);
    }
}

void func_002B4400(s32 a) {
    if (OP_PRIMARY_ENABLED) {
        func_2067610(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2067610(a);
    }
}

void func_002B4460(s32 a) {
    if (OP_PRIMARY_ENABLED) {
        func_2067700(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2067700(a);
    }
}

void func_002B44C0(s32 a) {
    if (OP_PRIMARY_ENABLED) {
        func_2067808(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2067808(a);
    }
}

void func_002B4520(s32 a) {
    if (OP_PRIMARY_ENABLED) {
        func_20679D8(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_20679D8(a);
    }
}

void func_002B4580(s8 a) {
    if (OP_PRIMARY_ENABLED) {
        func_20675F0(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_20675F0(a);
    }
}

void func_002B45E0(void)
{
    if (OP_PRIMARY_ENABLED) {
        func_2067600();
    }
    if (g_OpRuntimeState.mirror) {
        func_2067600();
    }
}

#ifndef FFX_PARTIAL_EE
/* Scratchpad allocation advances the two stack indices independently. */
s8 g_OpScratchStackIdx PAL_DATA("op_stack_index") = 0;
s8 g_OpSprTailTop PAL_DATA("op_tail_index") = 0;
u8 g_OpViewScreenMatrix[4 * sizeof(Vec4)] PAL_DATA("op_view_screen") __attribute__((aligned(16))) = { 0 };

/* The frame loop calls op_pad_set for pads 0 and 1. The debug commands
 * also read the second pad directly through g_OpPad1State. */
OpPadState g_OpPadState[2] PAL_DATA("op_pads") = { 0 };
#endif
