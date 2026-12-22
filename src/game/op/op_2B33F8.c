/* tu_328 0x2b33f8-0x2b4630: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: EE kernel thread/semaphore wrappers (SDK) (see w10.h). */
#define op_spr_rev_alloc _hdr_op_spr_rev_alloc
#define op_spr_free _hdr_op_spr_free
#define op_spr_rev_free _hdr_op_spr_rev_free
#define op_debug_file_size_get _hdr_op_debug_file_size_get
#define op_dump_words _hdr_op_dump_words
#include "common.h"
#include "ffx/assert_funcs.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_cd.h"
#undef op_spr_rev_alloc
#undef op_spr_free
#undef op_spr_rev_free
#undef op_debug_file_size_get
#undef op_dump_words

extern u32 g_OpFrameCounter;
extern char g_OpSprAllocErrMsg[];
extern char g_OpSprRevAllocErrMsg[];
extern char g_OpSprFreeErrMsg[];
extern char g_OpSprRevFreeErrMsg[];
extern double D_00575B48;
double func_002EBC70(double, double);

typedef union SplQuad {
    u_long128 q;
    s32 w[4];
} SplQuad; /* DEBT(NAME) */

typedef struct SplVtx {
    s32 rgba[4];
    SplQuad a;
    SplQuad b;
} SplVtx; /* DEBT(NAME) */

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void op_spline_draw_path3(float *spl, float *table, int n, void *mtx, u8 *pkt)
{
    u_long128 r2_2_1;
    float v[4];
    u8 *head = pkt;
    SplVtx *p;
    float ph;
    int c;
    int i;
    float *pv;
    int dmaEnd;

    *(u64 *)(pkt + 0x10) = (u64)((n + 0x32) | 0x8000) | 0x3003400000000000ULL;
    *(u64 *)(pkt + 0x18) = 0x441;
    p = (SplVtx *)(pkt + 0x20);
    ph = (float)(g_OpFrameCounter & 0xF);
    ph = ph * 0.0625f / 50.0f;
    c = g_OpFrameCounter & 0x1F;
    pv = v;
    if (c >= 0x10) {
        c = (0x1F - c) << 3;
    } else {
        c <<= 3;
    }
    for (i = 0;;) {
        {
            double d;
            double e;
            double k;
            float tt;
            d = func_002ED038((float)i++);
            /* DEBT(FAKE): the original loads the literal 0.02 from its constant pool through $at (compare
             * rcAngle2D in op_2B4FF8.c); one instruction per statement */
            __asm__ volatile(".set noat\n\tlui $1, %%hi(D_00575B48)\n\t.set at" : : : "$1");
            __asm__ volatile(".set noat\n\tld %0, %%lo(D_00575B48)($1)\n\t.set at" : "=r"(k));
            e = func_002EBC70(d, k);
            tt = func_002EC440(func_002EBBB0(e, func_002ED038(ph)));
            {
                /* DEBT(REG)/DEBT(ORDER): integer argument registers loaded before the float one */
                float *r6 = table;
                register float *r4 __asm__("$4") = pv; /* DEBT(REG): place the output vector in a0 before passing the interpolation parameter */
                float *r5 = spl;
                int r7 = n;
                op_spline_xyz(r4, tt, r5, r6, r7);
            }
        }
        {
            float one = 1.0f;
            pv[3] = one;
        }
        sceVu0RotTransPers(&p->a, mtx, pv, 0);
        {
            r2_2_1 = p->a.q;
            p->b.q = r2_2_1;
        }
        {
            /* DEBT(ORDER): statement order of the original preserved */
            int more;
            s32 c80;
            s32 cc;
            s32 x0;
            s32 y0;
            s32 x1;
            s32 y1;
            __asm__("");
            x0 = p->a.w[0];
            c80 = 0x80;
            __asm__ volatile("" : "+r"(c80));
            y0 = p->a.w[1];
            cc = c80 - c;
            x1 = p->b.w[0];
            x0 -= 8;
            y1 = p->b.w[1];
            y0 -= 8;
            x1 += 8;
            __asm__("" :  : "r"(x1));
            p->a.w[0] = x0;
            y1 += 8;
            p->b.w[0] = x1;
            p->a.w[1] = y0;
            __asm__("" :  : "r"(y1));
            p->b.w[1] = y1;
            more = i < 0x32;
            p->rgba[2] = cc;
            __asm__("" : "+r"(cc) :  : "memory");
            p->rgba[3] = c80;
            p->rgba[0] = cc;
            __asm__("");
            p->rgba[1] = cc;
            p++;
            if (!more) {
                break;
            }
        }
    }
    dmaEnd = 0x70000000;
    c = g_OpFrameCounter & 0x1F;
    pv = spl;
    if (c >= 0x10) {
        c = (0x1F - c) << 3;
    } else {
        c <<= 3;
    }
    if (n > 0) {
        int c80 = 0x80;
        int cc = c80 - c;
        i = n;
        do {
            pv[3] = 1.0f;
            {
                void *r4 = &p->a;
                void *r5 = mtx;
                void *r6 = pv;
                sceVu0RotTransPers(r4, r5, r6, 0);
            }
            {
                r2_2_1 = p->a.q;
                p->b.q = r2_2_1;
            }
            {
                s32 x0;
                s32 y0;
                s32 x1;
                s32 y1;
                __asm__("");
                x0 = p->a.w[0];
                pv += 4;
                y0 = p->a.w[1];
                i--;
                x1 = p->b.w[0];
                x0 -= 0x30;
                y1 = p->b.w[1];
                y0 -= 0x18;
                x1 += 0x30;
                p->a.w[0] = x0;
                y1 += 0x18;
                p->a.w[1] = y0;
                p->b.w[0] = x1;
                p->b.w[1] = y1;
            }
            p->rgba[0] = cc;
            p->rgba[1] = cc;
            p->rgba[2] = cc;
            p->rgba[3] = c80;
            p++;
        } while (i != 0);
    }
    i = (u8 *)p - pkt;
    {
        register int q __asm__("$3") = i / 16;
        i = q - 1;
    }
    MMI_SQ_ZERO(0x0, head);
    *(u32 *)pkt = i + dmaEnd;
    FlushCache(0);
    ((void (*)(int, int))func_002DA610)(0, 0);
    sceDmaSend(g_OpDmaGif, pkt);
    ((void (*)(int, int))func_002DA610)(0, 0);
}


void op_view_screen_set(void)
{
    sceVu0ViewScreenMatrix(g_OpViewScreenMatrix, 512.0f, 0.8f, 0.87285f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
}

void op_gif_dma_wait(void)
{
    if (GIF_CHCR & 0x100) {
        op_gif_dma_wait();
    }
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
    g_OpScratchStack.address[0] = 0x70000000;
    g_OpSprTailStack.address[0] = 0x70004000;
    g_OpScratchStackIdx = 0;
    g_OpSprTailTop = 0;
}

void func_002B37F0(void) {
}

typedef struct OpPadState {
    int now;
    int last;
    int pressed;
    int repeat;
    int timer;
} OpPadState;


extern OpPadState g_OpPadState[];

void op_pad_set(int pad, int unused_arg, u16 in)
{
    u8 unused_stack[0x20];
    HwRegs2008250 *hw = &D_2008250;
    OpPadState *p;

    if (g_OpDebugMode != 0) {
        p = &g_OpPadState[pad];
        if (hw->b8 == 0) {
            in = 0;
        }
        p->last = p->now;
        if (in != p->now) {
            p->repeat = in;
            p->timer = 12;
        } else if (--p->timer != 0) {
            p->repeat = 0;
        } else {
            p->repeat = in;
            p->timer = 1;
        }
        p->now = in;
        p->pressed = (in ^ p->last) & in;
    }
}

void func_002EA328(int) __attribute__((noreturn));

void *op_spr_alloc(s32 a) {
    s32 idx = g_OpScratchStackIdx;
    sptr v6;
    sptr v7;
    if (idx < OP_SCRATCH_DEPTH - 1) {
        v6 = g_OpScratchStack.address[idx];
        v7 = v6 + a;
        if (v7 <= (sptr)g_OpSprTailStack.address[g_OpSprTailTop]) {
            idx++;
            g_OpScratchStackIdx = idx;
            g_OpScratchStack.address[idx] = v7;
            return (void *)v6;
        }
    }
    *(s32 *)0x70003FE0 = a;
    __asm__ volatile("lui $2, 0x7000\n\tori $2, $2, 0x3ff0\n\tsw $31, 0x0($2)" : : : "$2", "memory");
    DebugPrintf(g_OpSprAllocErrMsg);
    func_002EA328(1);
}

sptr op_spr_rev_alloc(s32 arg0) {
    s32 idx = g_OpSprTailTop;
    sptr v6;
    sptr v4;
    if (idx < OP_SCRATCH_DEPTH - 1) {
        v6 = g_OpSprTailStack.address[idx];
        v4 = v6 - arg0;
        if (v4 >= (sptr)g_OpScratchStack.address[idx]) {
            idx++;
            g_OpSprTailTop = idx;
            g_OpSprTailStack.address[idx] = v6;
            return v4;
        }
    }
    DebugPrintf(g_OpSprRevAllocErrMsg);
    *(s32 *)0 = 0;
}

void op_spr_free(s32 n) {
    s32 idx = g_OpScratchStackIdx;
    s32 prev;
    if (idx > 0) {
        prev = idx - 1;
        if ((s32)(g_OpScratchStack.address[idx] - g_OpScratchStack.address[prev]) == n) {
            g_OpScratchStackIdx = prev;
            return;
        }
    }
    *(s32 *)0x70003FE0 = n;
    __asm__ volatile("lui $2, 0x7000\n\tori $2, $2, 0x3ff0\n\tsw $31, 0x0($2)" : : : "$2", "memory");
    DebugPrintf(g_OpSprFreeErrMsg);
    func_002EA328(1);
}

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-managed return address. */
void op_spr_rev_free(s32 n) {
    s32 idx = g_OpSprTailTop;
    s32 prev;
    if (idx > 0) {
        prev = idx - 1;
        if ((s32)(g_OpSprTailStack.address[prev] - g_OpSprTailStack.address[idx]) == n) {
            g_OpSprTailTop = prev;
            return;
        }
    }
    __asm__ volatile("sw $31, 0x0(%0)\n\tnop" : : "r"(0x70003F00));
    DebugPrintf(g_OpSprRevFreeErrMsg);
    *(s32 *)0 = 0;
}

s32 op_spr_rev_check(s32 arg0) {
    if (arg0 + (sptr)&g_OpScratchStack > (sptr)g_OpSprTailStack.address[g_OpSprTailTop + 1]) {
        return -1;
    }
    return 0;
}

s32 op_spr_check(s32 arg0) {
    if ((sptr)&g_OpSprTailStack - arg0 < (sptr)g_OpScratchStack.address[g_OpScratchStackIdx + 1]) {
        return -1;
    }
    return 0;
}

void op_file_read_forced(const char *path, void *buffer)
{
    s8 saved;
    saved = g_OpRuntimeState.mode15;
    g_OpRuntimeState.mode15 = 1;
    op_file_read(path, buffer);
    g_OpRuntimeState.mode15 = saved;
}

extern char g_OpFileOpenErrFmt[];
extern char g_OpFileReadFmt[];

int op_file_read(const char *path, void *buffer)
{
    char msg[0x400];
    int fd;
    int size;

    if (g_OpRuntimeState.mirror == 0 || g_OpRuntimeState.mode15 == 0) {
        return 0;
    }
    fd = sceOpen(path, 1);
    if (fd < 0) {
        DebugPrintf(g_OpFileOpenErrFmt, path);
        func_002EA328(1);
    }
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    func_002F0008(msg, g_OpFileReadFmt, path, buffer, size);
    DebugPrintf(msg);
    if (size != sceRead(fd, buffer, size)) {
        size = 0;
    }
    sceClose(fd);
    FlushCache(0);
    return size;
}
int op_debug_file_size_get(const char *a)
{
    u8 unused[0x400];
    int fd;
    int size;

    if (g_OpDebugMode == 0) {
        return 0;
    }
    fd = sceOpen(a, 1);
    if (fd < 0) {
        DebugPrintf(g_OpFileOpenErrFmt, a);
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    return size;
}

enum OpRandomScale { OP_RANDOM_UNIT, OP_RANDOM_FLOAT, OP_RANDOM_INT };

static inline void advanceOpRandom(int signedRange, enum OpRandomScale scale, u32 scaleBits)
{
    if (signedRange) {
        if (scale == OP_RANDOM_INT) {
            __asm__ volatile(
                "lui      $3, 0x4000\n"
                "lui      $4, 0x4040\n"
                "lui      $5, 0x3ff1\n"
                "ori      $5, $5, 0x9120\n"
                "vrnext.xyzw $vf31, R\n"
                "vitof0.xyzw $vf30, $vf30\n"
                "qmtc2.ni $3, $vf29\n"
                "qmtc2.ni $4, $vf28\n"
                "qmtc2.ni $5, $vf27\n"
                "vmul.x   $vf31, $vf31, $vf29\n"
                "vsubx.w  $vf25, $vf31, $vf27x\n"
                "vsub.x   $vf31, $vf31, $vf28"
                :
                :
                : "$3", "$4", "$5");
        } else {
            __asm__ volatile(
                "lui      $3, 0x4000\n"
                "lui      $4, 0x4040\n"
                "lui      $5, 0x3ff1\n"
                "ori      $5, $5, 0x9120\n"
                "vrnext.xyzw $vf31, R\n"
                "qmtc2.ni %0, $vf30\n"
                "qmtc2.ni $3, $vf29\n"
                "qmtc2.ni $4, $vf28\n"
                "qmtc2.ni $5, $vf27\n"
                "vmul.x   $vf31, $vf31, $vf29\n"
                "vsubx.w  $vf25, $vf31, $vf27x\n"
                "vsub.x   $vf31, $vf31, $vf28"
                :
                : "r"(scaleBits)
                : "$3", "$4", "$5");
        }
    } else {
        if (scale == OP_RANDOM_INT) {
            __asm__ volatile(
                "lui      $3, 0x3f80\n"
                "lui      $5, 0x3ff1\n"
                "ori      $5, $5, 0x9120\n"
                "vrnext.xyzw $vf31, R\n"
                "vitof0.x $vf30, $vf30\n"
                "qmtc2.ni $3, $vf29\n"
                "qmtc2.ni $5, $vf27\n"
                "vsub.x   $vf31, $vf31, $vf29\n"
                "vsubx.w  $vf25, $vf31, $vf27x"
                :
                :
                : "$3", "$5");
        } else {
            __asm__ volatile(
                "lui      $3, 0x3f80\n"
                "lui      $5, 0x3ff1\n"
                "ori      $5, $5, 0x9120\n"
                "vrnext.xyzw $vf31, R\n"
                "qmtc2.ni %0, $vf30\n"
                "qmtc2.ni $3, $vf29\n"
                "qmtc2.ni $5, $vf27\n"
                "vsub.x   $vf31, $vf31, $vf29\n"
                "vsubx.w  $vf25, $vf31, $vf27x"
                :
                : "r"(scaleBits)
                : "$3", "$5");
        }
    }
}

static inline int opRandomInteger(int range, int signedRange)
{
    register s32 input __asm__("$6") = range; /* DEBT(REG): input in $6 holds the integer range transferred to the VU before scaling. */
    register s64 result __asm__("$7"); /* DEBT(REG): result in $7 holds the vector-unit result before narrowing it to a scalar integer. */
    s32 integer;
    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(input));
    advanceOpRandom(signedRange, OP_RANDOM_INT, 0);
    __asm__ volatile("vmul.x   $vf30, $vf31, $vf30\n"
                     "vftoi0.x $vf30, $vf30\n"
                     "qmfc2.ni %0, $vf30\n"
                     "vrinit   R, $vf25w"
                     : "=r"(result));
    if (signedRange) {
        result = (s32)result;
    }
    __asm__("" : "=r"(integer) : "0"(result)); /* DEBT(FAKE): Narrow s64 result to s32 without re-sign-extending. */
    return integer;
}

int op_irandom(int range)
{
    return opRandomInteger(range, 1);
}

int op_irandom_p(int range)
{
    return opRandomInteger(range, 0);
}

static inline float scaledOpRandom(float range, int signedRange)
{
    u32 bits;
    float result;
    union { float f; u32 u; } _u;
    _u.f = range;
    advanceOpRandom(signedRange, OP_RANDOM_FLOAT, _u.u);
    __asm__ volatile("vmul.x   $vf31, $vf31, $vf30\n"
                     "qmfc2.ni %0, $vf31\n"
                     "mtc1     %0, %1\n"
                     "vrinit   R, $vf25w"
                     : "=r"(bits), "=f"(result));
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
INCLUDE_HASM("game/op/op_2B33F8", op_random_min_ratio);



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
}

void op_mfifo_set(OpPointFifo *fifo, const float *position, int prepend, u16 parameter)
{
    register uptr r2_2_1 __asm__("$2");
    register u32 r2_3_1 __asm__("$3");
    register u32 r2_4_1 __asm__("$4");
    const u_long128 *point = (const u_long128 *)position;

    u16 offset;
    register u8 *points __asm__("$10") = (u8 *)fifo->points; /* DEBT(REG): points in $10 holds the base of the point ring. */

    if (!prepend) {
        u_long128 data;
        u_long128 *output;
        r2_3_1 = ((volatile OpPointFifo *)fifo)->capacity; /* DEBT(FAKE): keeps the load in place */
        r2_4_1 = ++fifo->head;
        r2_4_1 = r2_4_1 % r2_3_1;
        data = *point;
        r2_4_1 *= sizeof(OpFifoPoint);
        offset = r2_4_1;
        output = (u_long128 *)(points + offset);
        r2_4_1 = (u16)(fifo->count + 1);
        *output = data;
        if (r2_4_1 <= r2_3_1)
            fifo->count = r2_4_1;
        if (parameter)
            fifo->parameter = parameter;
    } else {
        unsigned used = fifo->count;
        unsigned capLimit = fifo->capacity;
        unsigned shortUsed;
        u_long128 *output;
        shortUsed = (u16)used;
        if (shortUsed < capLimit) {
            r2_2_1 = fifo->head;
            if (!shortUsed) {
                r2_4_1 = 0;
                __asm__(""); /* DEBT(ORDER): Keep head, off live here before the store to fifo->head. */
                fifo->head = r2_2_1 + 1;
            } else {
                unsigned cap = ((volatile OpPointFifo *)fifo)->capacity;
                __asm__("" : "+r"(cap) : "r"(r2_4_1)); /* DEBT(ORDER): Keep cap, off live here before the update of slot. */
                r2_4_1 = (u16)(r2_2_1 - used);
                r2_2_1 = r2_4_1 % cap;
                r2_2_1 *= sizeof(OpFifoPoint);
                __asm__("" : "+r"(r2_2_1)); /* DEBT(ORDER): Keep slot live here before the update of off. */
                r2_4_1 = (u16)r2_2_1;
            }
            output = (u_long128 *)(points + r2_4_1);
            *output = *point;
            {
                r2_4_1 = used + 1;
                fifo->count = r2_4_1;
            }
        }
    }
    if (fifo->flags & 0x8000) {
        u32 index;
        u32 capacity;
        int remaining;
        __asm__ volatile("vmove.xyzw $vf28, $vf0");
        capacity = fifo->capacity;
        index = fifo->head;
        {
            unsigned slot = index % capacity;
            register unsigned offset __asm__("$9"); /* DEBT(REG): offset in $9 holds the byte displacement of a point in the ring. */
            int length = fifo->count;
            int more;
            remaining = 1;
            more = remaining < length;
            offset = slot * sizeof(OpFifoPoint);
            r2_2_1 = (uptr)(points + offset);
            __asm__("" :  : "r"(slot), "r"(r2_2_1)); /* DEBT(ORDER): Keep slot live here before the update of offset. */
            ((OpFifoPoint *)r2_2_1)->point.distance.bits = 0;
            if (more) {
                remaining = length - 1;
                do {
                    u32 currentSlot = index % capacity;
                    u32 previousIndex = (u16)(index - 1);
                    register u32 previousSlot __asm__("$5") = previousIndex % capacity; /* DEBT(REG): previousSlot in $5 holds the slot index selecting a point in the circular buffer. */
                    register u32 previousOffset __asm__("$11"); /* DEBT(REG): previousOffset in $11 holds the byte displacement of a point in the ring. */
                    offset = currentSlot * sizeof(OpFifoPoint);
                    __asm__("" :  : "r"(currentSlot)); /* DEBT(ORDER): Keep currentSlot live here before the update of currentOffset. */
                    previousOffset = previousSlot * sizeof(OpFifoPoint);
                    __asm__ volatile(
                        "add      $2, %0, %1\n\t"
                        "add      $3, %0, %2\n\t"
                        "lqc2     $vf31, 0($2)\n\t"
                        "lqc2     $vf30, 0($3)\n\t"
                        "vsub.xyz $vf31, $vf31, $vf30\n\t"
                        "vmul.xyz $vf31, $vf31, $vf31\n\t"
                        "vaddy.x  $vf31, $vf31, $vf31y\n\t"
                        "vaddz.x  $vf31, $vf31, $vf31z\n\t"
                        "vsqrt    Q, $vf31x\n\t"
                        "vwaitq\n\t"
                        "vaddq.x  $vf28, $vf28, Q\n\t"
                        "qmfc2.ni $2, $vf28\n\t"
                        "sw       $2, 12($3)"
                        :
                        : "r"(points), "r"(offset), "r"(previousOffset)
                        : "$2", "$3", "memory");
                    index = previousIndex;
                } while (--remaining);
            }
        }
    }
}

extern char g_OpDumpWordsHeaderFmt[];
extern char g_OpDumpWordsRowFmt[];
void op_dump_words(const int *p, const char *label, int size)
{
    int n = size / 32;

    DebugPrintf(g_OpDumpWordsHeaderFmt, size, label, p);
    for (; n > 0; n--, p += 8) {
        DebugPrintf(g_OpDumpWordsRowFmt, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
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
void op_num(const char *fmt, ...)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lb $2, 0x14(%0)\n\t"
        "bne $0, $2, 1f\n\t"
        " nop\n\t"
        "nop\n\t"
        "lb $2, 0x10(%0)\n\t"
        "beq $0, $2, 2f\n\t"
        " nop\n\t"
        "nop\n"
        "1:\n\t"
        "addiu $29, $29, -0x10\n\t"
        "sd $31, 0x0($29)\n\t"
        "jal func_20673A0\n\t"
        " nop\n\t"
        "nop\n\t"
        "ld $31, 0x0($29)\n\t"
        "addiu $29, $29, 0x10\n"
        "2:\n\t"
        ".set reorder"
        : : "r"(&g_OpRuntimeState) : "$2", "memory");
}

void func_002B4220(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_20662E8(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_20662E8(a);
    }
}

void func_002B4280(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_20663D0(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_20663D0(a);
    }
}

void func_002B42E0(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_2066450(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2066450(a);
    }
}

void func_002B4340(void) {
    if (g_OpRuntimeState.primary) {
        func_2066460();
    }
    if (g_OpRuntimeState.mirror) {
        func_2066460();
    }
}

void op_num_xy_set(s32 a, s32 b) {
    if (g_OpRuntimeState.primary) {
        func_20675D8(a, b);
    }
    if (g_OpRuntimeState.mirror) {
        func_20675D8(a, b);
    }
}

void func_002B4400(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_2067610(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2067610(a);
    }
}

void func_002B4460(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_2067700(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2067700(a);
    }
}

void func_002B44C0(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_2067808(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_2067808(a);
    }
}

void func_002B4520(s32 a) {
    if (g_OpRuntimeState.primary) {
        func_20679D8(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_20679D8(a);
    }
}

void func_002B4580(s8 a) {
    if (g_OpRuntimeState.primary) {
        func_20675F0(a);
    }
    if (g_OpRuntimeState.mirror) {
        func_20675F0(a);
    }
}

void func_002B45E0(void)
{
    if (g_OpRuntimeState.primary) {
        func_2067600();
    }
    if (g_OpRuntimeState.mirror) {
        func_2067600();
    }
}
