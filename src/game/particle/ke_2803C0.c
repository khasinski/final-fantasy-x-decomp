/* tu_306 0x2803c0-0x2856f0: low; ~KeThBP_Update (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/t6.h"
#include "ffx/v6.h"

void func_002803C0(LinkOwner *owner, int flags) {
    LinkNode *n;

    flags |= 8;
    for (n = owner->head; n != 0; n = n->next) {
        n->wC = 0;
        n->h3E |= flags;
    }
}

typedef struct KeThBP {
    struct KeThBP *next;
    struct KeThBP **pprev;
    u32 life;
    u32 age;
    struct KeThBP *self;
    u32 curLen;
    u32 prevLen;
    u16 segCount;
    u8 curIdx;
    u8 pad1F;
    u16 qwc;
    u8 pad22;
    u8 dmaTagId;
    u32 pad24;
    u32 vifCmd;
    u32 pad2C;
    u32 state;
    u16 headIdx;
    u8 tailIdx;
    u8 maxSegs;
    u16 activeTail;
    u16 pad3A;
    u16 activeHead;
    u16 flags;
    u8 pad40[0xC];
    float scale;
    u8 pad50[8];
    u32 param58;
    u32 param5C;
} KeThBP;

typedef struct KeThBPInitArg {
    KeThBP *bp;
    u8 maxSegs;
} KeThBPInitArg;

typedef struct KeThCp {
    KeThBP *head;
    u8 flags;
} KeThCp;

typedef struct KeThCpUpdateArg {
    KeThCp *cp;
    void *texData;
    void *sub;
    Pool *pool;
    void *pos;
    void *dir;
} KeThCpUpdateArg;

typedef struct KeThBPUpdateArg {
    u8 mat[0x40];
    KeThBP *bp;
    void *texData;
    Pool *pool;
    void *sub;
} KeThBPUpdateArg;

typedef struct KeThDrawArg {
    void *camMtx;
    KeThBP *bp;
    u8 *pktPtr;
    void *color;
    void *scale;
    u64 *gifTag;
    u64 alpha1;     /* 0x18: goes out with GS register 0x42 (ALPHA_1) */
    u64 test1;      /* 0x20: goes out with GS register 0x47 (TEST_1) */
    void *texData;
} KeThDrawArg;

/* One GS packet qword as two doublewords (data, register) or four words */
typedef union KeQw {
    u64 d[2];
    u32 w[4];
} KeQw;

extern KeQw D_00373010[3];      /* GIF tags: [0] setup, [1] strip body, [2] strip start / end */
extern u_long128 D_00373040;
extern u_long128 D_006F2D40;

/* Strip state shared by func_00281010 and its stages (0x40 bytes of scratch from func_002B3888) */
typedef struct KeStrip {
    KeQw *pkt;      /* 0x00: packet write pointer */
    u8 *cur;        /* 0x04: current segment (0x30 bytes each) */
    u8 pad8[0xC];
    s32 stride;     /* 0x14: 0x30, or -0x30 for a trail drawn backwards */
    u8 *start;      /* 0x18: packet pointer at entry */
    s32 left;       /* 0x1C: segments left in the current run */
    KeQw *tagAt;    /* 0x20 */
    s32 pad24;
    s32 count0;     /* 0x28: first run (up to the end of the ring) */
    s32 count1;     /* 0x2C: second run (from the other end of the ring) */
    u8 *src0;       /* 0x30 */
    u8 *src1;       /* 0x34 */
    s32 clip;       /* 0x38: clip flags of the last three points */
} KeStrip;

/*
 * Draws one trail as a triangle strip.  The five stages below are GNU C nested functions: each is entered with the
 * static chain in $v0 (`daddu $v0, $sp, $zero` in front of every call) and reaches the strip state `st`, which lives
 * in the frame of func_00281010, through it.  They also share the VU0 registers set up here ($vf1-$vf4 camera matrix,
 * $vf5/$vf6 colours and $vf8/$vf9 their steps, $vf7/$vf10 scale and clip constants, $vf11-$vf13 the last three points).
 *
 * DEBT(REG): in the original every stage body (and the setup block here) is one asm block with its registers named
 * outright.  Here it is one macro per instruction, with the variables bound to those registers by
 * `register ... __asm__`; integer instructions the compiler would move or widen (dsll/dsrl, the trapping addi/add, a
 * load or store that must keep its place) use the single-instruction macros of include/vu0.h.
 */
int func_00281010(KeThDrawArg *a)
{
    KeStrip *st;
    KeStrip *s;
    KeThBP *bp;
    u8 *start;
    u8 *p;

    /* first triangle of the strip: projects the points in $vf11/$vf12, loads the third */
    void func_002803F8(void)
    {
        register KeQw *tags __asm__("$4") = D_00373010;
        register KeStrip *s __asm__("$11") = st;
        register u32 f __asm__("$2");
        register u32 clip __asm__("$3");
        register s32 stride __asm__("$5");
        register u8 *src __asm__("$7");
        register u8 *pkt __asm__("$8");
        register u_long128 tag __asm__("$9");
        register s32 n __asm__("$10");

        f = 0x8000;
        VU0_CTC2_NI(5, f);
        stride = s->stride;
        src = s->cur;
        pkt = (u8 *)s->pkt;
        MMI_LQV(tag, 0x20, tags); /* DEBT(ORDER): a C load of the tag is scheduled in front of the other loads */
        VU0_LQC2(31, 0x10, src);
        VU0_OP("vmulz.w $vf31, $vf31, $vf10z");
        VU0_OP("vsubw.w $vf21, $vf0, $vf31w");
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf11x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf11y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf11z");
        VU0_OP("vmaddw.xyzw $vf11, $vf4, $vf11w");
        VU0_OP("vdiv Q, $vf0w, $vf11w");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vmulq.xyz $vf11, $vf11, Q");
        VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
        VU0_OP("vftoi4.xy $vf31, $vf11");
        VU0_OP("vftoi0.zw $vf31, $vf11");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf11, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf11");
        MMI_SQV(tag, 0x0, pkt);
        VU0_OP("vftoi0.xyz $vf26, $vf18");
        VU0_OP("vnop");
        VU0_SQC2(26, 0x10, pkt);
        VU0_OP("vnop");
        VU0_CFC2_NI(clip, 16);
        f = clip & 0xC0;
        if (f != 0) {
            MIPS_ASM_DSLL_TO(clip, f, 4);
        }
        VU0_SQC2(31, 0x20, pkt);
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf12x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf12y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf12z");
        VU0_OP("vmaddw.xyzw $vf12, $vf4, $vf12w");
        VU0_OP("vdiv Q, $vf0w, $vf12w");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vmulq.xyz $vf12, $vf12, Q");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf12, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf12");
        VU0_OP("vnop");
        VU0_OP("vaddq.y $vf21, $vf0, Q");
        VU0_OP("vnop");
        VU0_OP("vmove.xyzw $vf20, $vf12");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        VU0_OP("vsub.xy $vf31, $vf12, $vf11");
        VU0_OP("vmul.xy $vf30, $vf31, $vf31");
        VU0_OP("vaddy.x $vf30, $vf30, $vf30y");
        VU0_OP("vsqrt Q, $vf30x");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vaddq.x $vf30, $vf0, Q");
        VU0_OP("vdiv Q, $vf0w, $vf30x");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vmulq.xy $vf14, $vf31, Q");
        VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
        VU0_OP("vftoi0.xyzw $vf25, $vf18");
        VU0_OP("vadd.xyzw $vf31, $vf6, $vf9");
        VU0_OP("vmaxx.xyzw $vf31, $vf31, $vf0x");
        VU0_OP("vminiz.xyzw $vf6, $vf31, $vf7z");
        VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
        VU0_OP("vftoi0.xyzw $vf24, $vf18");
        VU0_LQC2(31, 0x0, src);
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf31x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf31y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf31z");
        VU0_OP("vmaddw.xyzw $vf13, $vf4, $vf31w");
        VU0_OP("vdiv Q, $vf0w, $vf13w");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vmulq.xyz $vf13, $vf13, Q");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf13, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf13");
        VU0_OP("vnop");
        VU0_OP("vaddq.z $vf21, $vf0, Q");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        MIPS_ASM_DSRL(f, 4);
        clip |= f;
        VU0_OP("vsub.xy $vf31, $vf13, $vf12");
        VU0_OP("vmul.xy $vf23, $vf31, $vf31");
        VU0_OP("vaddy.x $vf23, $vf23, $vf23y");
        VU0_OP("vsqrt Q, $vf23x");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vaddq.x $vf23, $vf0, Q");
        VU0_OP("vdiv Q, $vf0w, $vf23x");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vmulq.xy $vf29, $vf31, Q");
        VU0_OP("vaddw.x $vf31, $vf21, $vf16w");
        VU0_OP("vmaxx.x $vf21, $vf31, $vf0x");
        VU0_OP("vadd.xy $vf31, $vf14, $vf29");
        VU0_OP("vmul.xy $vf23, $vf31, $vf31");
        VU0_OP("vaddy.x $vf23, $vf23, $vf23y");
        VU0_OP("vsqrt Q, $vf23x");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vaddq.x $vf23, $vf0, Q");
        VU0_OP("vdiv Q, $vf0w, $vf23x");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vmulq.xy $vf31, $vf31, Q");
        VU0_OP("vmr32.xyzw $vf30, $vf31");
        VU0_OP("vmulx.y $vf30, $vf16, $vf31x");
        VU0_OP("vmulx.xy $vf30, $vf30, $vf21x");
        VU0_OP("vmulw.xy $vf30, $vf30, $vf21w");
        VU0_OP("vmuly.xy $vf30, $vf30, $vf21y");
        VU0_OP("vmulx.x $vf30, $vf30, $vf7x");
        VU0_OP("vmuly.y $vf30, $vf30, $vf7y");
        VU0_OP("vmove.xy $vf14, $vf29");
        VU0_OP("vaddz.y $vf21, $vf0, $vf21z");
        VU0_OP("vadd.xy $vf20, $vf12, $vf30");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_OP("vnop");
        VU0_OP("vmove.xyz $vf26, $vf24");
        VU0_SQC2(26, 0x30, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x40, pkt);
        VU0_OP("vmove.xy $vf15, $vf30");
        VU0_OP("vmulw.xy $vf27, $vf30, $vf7w");
        VU0_OP("vadd.xy $vf20, $vf12, $vf27");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_SQC2(24, 0x50, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x60, pkt);
        VU0_OP("vadd.xyzw $vf31, $vf5, $vf8");
        VU0_OP("vmaxx.xyzw $vf31, $vf31, $vf0x");
        VU0_OP("vminiz.xyzw $vf5, $vf31, $vf7z");
        VU0_OP("vmul.xyzw $vf18, $vf5, $vf17");
        VU0_OP("vftoi0.xyzw $vf29, $vf18");
        VU0_OP("vftoi4.xy $vf31, $vf12");
        VU0_OP("vftoi0.zw $vf31, $vf12");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf12, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf12");
        VU0_SQC2(29, 0x70, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x80, pkt);
        VU0_OP("vmuly.xyzw $vf27, $vf30, $vf16y");
        VU0_OP("vmulw.xyzw $vf29, $vf27, $vf7w");
        VU0_OP("vadd.xy $vf20, $vf12, $vf29");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_SQC2(24, 0x90, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0xA0, pkt);
        VU0_OP("vadd.xy $vf20, $vf12, $vf27");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_OP("vmove.xyz $vf26, $vf24");
        VU0_SQC2(26, 0xB0, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0xC0, pkt);
        VU0_OP("vmove.xyzw $vf11, $vf12");
        VU0_OP("vmove.xyzw $vf12, $vf13");
        MIPS_ADDI(pkt, 0xD0);
        MIPS_ADD(src, src, stride);
        s->clip = clip;
        s->cur = src;
        s->pkt = (KeQw *)pkt;
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): the count is read after the stores */
        n = s->left;
        n--;
        s->left = n;
    }
    /* strip body: one segment (two vertices) per pass */
    void func_00280860(void)
    {
        register KeQw *tags __asm__("$4") = D_00373010;
        register KeStrip *s __asm__("$10") = st;
        register u32 f __asm__("$2");
        register u32 clip __asm__("$3");
        register s32 stride __asm__("$5");
        register s32 n __asm__("$6");
        register u8 *src __asm__("$7");
        register u8 *pkt __asm__("$8");
        register u_long128 tag __asm__("$9");

        f = 0x8000;
        VU0_CTC2_NI(5, f);
        stride = s->stride;
        src = s->cur;
        MMI_LQV(tag, 0x10, tags);
        pkt = (u8 *)s->pkt;
        clip = s->clip;
        MIPS_ASM_LW(n, 0x1C, s); /* DEBT(ORDER): last of the loads, with the delay slot of the test left empty */
        if (n > 0) {
            /* DEBT(FAKE): a goto loop; the top of a loop statement is aligned to 8 bytes, which puts a nop here */
        next:
            {
                VU0_OP("vmove.xyzw $vf19, $vf11");
                VU0_OP("vmove.xyzw $vf20, $vf12");
                clip &= 0xCCC;
                MIPS_ASM_DSLL(clip, 4);
                VU0_LQC2(31, 0x10, src);
                VU0_OP("vmulz.w $vf31, $vf31, $vf10z");
                VU0_OP("vsubw.w $vf21, $vf0, $vf31w");
                VU0_LQC2(13, 0x0, src);
                VU0_OP("vmulax.xyzw ACC, $vf1, $vf13x");
                VU0_OP("vmadday.xyzw ACC, $vf2, $vf13y");
                VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf13z");
                VU0_OP("vmaddw.xyzw $vf13, $vf4, $vf13w");
                VU0_OP("vdiv Q, $vf0w, $vf13w");
                VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
                VU0_OP("vftoi0.xyzw $vf25, $vf18");
                VU0_OP("vadd.xyzw $vf31, $vf6, $vf9");
                VU0_OP("vmaxx.xyzw $vf31, $vf31, $vf0x");
                VU0_OP("vminiz.xyzw $vf6, $vf31, $vf7z");
                MMI_SQV(tag, 0x0, pkt);
                VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
                VU0_OP("vftoi0.xyzw $vf24, $vf18");
                VU0_OP("vmulq.xyz $vf13, $vf13, Q");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf13, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf13");
                VU0_OP("vaddq.z $vf21, $vf0, Q");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                MIPS_ASM_DSRL(f, 4);
                clip |= f;
                VU0_OP("vsub.xy $vf31, $vf13, $vf12");
                VU0_OP("vmul.xy $vf23, $vf31, $vf31");
                VU0_OP("vaddy.x $vf23, $vf23, $vf23y");
                VU0_OP("vsqrt Q, $vf23x");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vaddq.x $vf23, $vf0, Q");
                VU0_OP("vdiv Q, $vf0w, $vf23x");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vmulq.xy $vf29, $vf31, Q");
                VU0_OP("vadd.xy $vf31, $vf14, $vf29");
                VU0_OP("vmul.xy $vf23, $vf31, $vf31");
                VU0_OP("vaddy.x $vf23, $vf23, $vf23y");
                VU0_OP("vsqrt Q, $vf23x");
                VU0_OP("vmove.xy $vf14, $vf29");
                VU0_OP("vnop");
                VU0_OP("vmulx.xy $vf29, $vf7, $vf21x");
                VU0_OP("vnop");
                VU0_OP("vmulw.xy $vf29, $vf29, $vf21w");
                VU0_OP("vnop");
                VU0_OP("vaddq.x $vf23, $vf0, Q");
                VU0_OP("vdiv Q, $vf0w, $vf23x");
                VU0_OP("vmuly.xy $vf29, $vf29, $vf21y");
                VU0_OP("vaddz.y $vf21, $vf0, $vf21z");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vmulq.xy $vf31, $vf31, Q");
                VU0_OP("vmr32.xyzw $vf30, $vf31");
                VU0_OP("vmulx.y $vf30, $vf16, $vf31x");
                VU0_OP("vmul.xy $vf30, $vf30, $vf29");
                VU0_OP("vadd.xy $vf19, $vf11, $vf15");
                VU0_OP("vftoi4.xy $vf31, $vf19");
                VU0_OP("vftoi0.zw $vf31, $vf19");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf19, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf19");
                VU0_OP("vnop");
                VU0_OP("vmove.xyz $vf26, $vf25");
                VU0_OP("vnop");
                VU0_SQC2(26, 0x10, pkt);
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x20, pkt);
                VU0_OP("vadd.xy $vf20, $vf12, $vf30");
                VU0_OP("vftoi4.xy $vf31, $vf20");
                VU0_OP("vftoi0.zw $vf31, $vf20");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf20");
                VU0_OP("vnop");
                VU0_OP("vmove.xyz $vf26, $vf24");
                VU0_OP("vnop");
                VU0_SQC2(26, 0x30, pkt);
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x40, pkt);
                VU0_OP("vmulw.xy $vf29, $vf15, $vf7w");
                VU0_OP("vmuly.xy $vf28, $vf15, $vf16y");
                VU0_OP("vmove.xy $vf15, $vf30");
                VU0_OP("vmulw.xy $vf27, $vf30, $vf7w");
                VU0_OP("vadd.xy $vf19, $vf11, $vf29");
                VU0_OP("vftoi4.xy $vf31, $vf19");
                VU0_OP("vftoi0.zw $vf31, $vf19");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf19, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf19");
                VU0_OP("vnop");
                VU0_SQC2(25, 0x50, pkt);
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x60, pkt);
                VU0_OP("vadd.xy $vf20, $vf12, $vf27");
                VU0_OP("vftoi4.xy $vf31, $vf20");
                VU0_OP("vftoi0.zw $vf31, $vf20");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf20");
                VU0_OP("vnop");
                VU0_SQC2(24, 0x70, pkt);
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x80, pkt);
                VU0_OP("vmul.xyzw $vf18, $vf5, $vf17");
                VU0_OP("vftoi0.xyzw $vf27, $vf18");
                VU0_OP("vadd.xyzw $vf31, $vf5, $vf8");
                VU0_OP("vmaxx.xyzw $vf29, $vf31, $vf0x");
                VU0_OP("vminiz.xyzw $vf5, $vf29, $vf7z");
                VU0_OP("vmul.xyzw $vf18, $vf5, $vf17");
                VU0_OP("vftoi0.xyzw $vf29, $vf18");
                VU0_OP("vftoi4.xy $vf31, $vf11");
                VU0_OP("vftoi0.zw $vf31, $vf11");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf11, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf11");
                VU0_OP("vnop");
                VU0_SQC2(27, 0x90, pkt);
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0xA0, pkt);
                VU0_OP("vftoi4.xy $vf31, $vf12");
                VU0_OP("vftoi0.zw $vf31, $vf12");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf12, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf12");
                VU0_OP("vnop");
                VU0_SQC2(29, 0xB0, pkt);
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0xC0, pkt);
                VU0_OP("vmuly.xy $vf27, $vf30, $vf16y");
                VU0_OP("vmulw.xy $vf30, $vf28, $vf7w");
                VU0_OP("vmulw.xy $vf29, $vf27, $vf7w");
                VU0_OP("vadd.xy $vf19, $vf11, $vf30");
                VU0_OP("vftoi4.xy $vf31, $vf19");
                VU0_OP("vftoi0.zw $vf31, $vf19");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf19, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf19");
                VU0_OP("vnop");
                VU0_SQC2(25, 0xD0, pkt);
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0xE0, pkt);
                VU0_OP("vadd.xy $vf20, $vf12, $vf29");
                VU0_OP("vftoi4.xy $vf31, $vf20");
                VU0_OP("vftoi0.zw $vf31, $vf20");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf20");
                VU0_OP("vnop");
                VU0_SQC2(24, 0xF0, pkt);
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x100, pkt);
                VU0_OP("vadd.xy $vf19, $vf11, $vf28");
                VU0_OP("vftoi4.xy $vf31, $vf19");
                VU0_OP("vftoi0.zw $vf31, $vf19");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf19, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf19");
                VU0_OP("vnop");
                VU0_OP("vmove.xyz $vf26, $vf25");
                VU0_OP("vnop");
                VU0_SQC2(26, 0x110, pkt);
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x120, pkt);
                VU0_OP("vadd.xy $vf20, $vf12, $vf27");
                VU0_OP("vftoi4.xy $vf31, $vf20");
                VU0_OP("vftoi0.zw $vf31, $vf20");
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
                VU0_OP("vsub.xy $vf0, $vf10, $vf20");
                VU0_OP("vnop");
                VU0_OP("vmove.xyz $vf26, $vf24");
                VU0_OP("vnop");
                VU0_SQC2(26, 0x130, pkt);
                VU0_OP("vnop");
                VU0_CFC2_NI(f, 16);
                f &= 0xC0;
                clip |= f;
                if (clip != 0) {
                    VU0_OP("vnop");
                    VU0_OP("vmfir.w $vf31, $vi5");
                }
                VU0_SQC2(31, 0x140, pkt);
                VU0_OP("vmove.xyzw $vf11, $vf12");
                VU0_OP("vmove.xyzw $vf12, $vf13");
                MIPS_ADDI(pkt, 0x150);
                MIPS_ADD(src, src, stride);
                MIPS_ADDI(n, -0x1);
            }
            if (n > 0) {
                goto next;
            }
            VU0_OP("vnop");
        }
        MIPS_ASM_SW(clip, 0x38, s); /* DEBT(ORDER): first of the stores (a C store would move into the delay slot above) */
        s->left = n;
        s->cur = src;
        s->pkt = (KeQw *)pkt;
    }
    /* strip end */
    void func_00280D28(void)
    {
        register KeQw *tags __asm__("$11") = D_00373010;
        register KeStrip *s __asm__("$10");
        register u32 f __asm__("$2");
        register u32 clip __asm__("$3");
        register u8 *end __asm__("$4");
        register s32 stride __asm__("$5");
        register u8 *src __asm__("$7");
        register u8 *pkt __asm__("$8");
        register u_long128 tag __asm__("$9");

        st->tagAt = st->pkt;
        s = st;
        MIPS_ORI0_OUT(f, 0x8000); /* DEBT(ORDER): after the two reads of st (a C constant is hoisted above them) */
        VU0_CTC2_NI(5, f);
        MIPS_ASM_LW(stride, 0x14, s); /* not used by this strip end; the load is part of the block */
        src = s->cur;
        pkt = (u8 *)s->pkt;
        MMI_LQV(tag, 0x20, tags);
        clip = s->clip;
        VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
        VU0_OP("vftoi4.xy $vf31, $vf12");
        VU0_OP("vftoi0.zw $vf31, $vf12");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf12, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf12");
        MMI_SQV(tag, 0x0, pkt);
        VU0_OP("vftoi0.xyz $vf26, $vf18");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_SQC2(26, 0x10, pkt);
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        MIPS_ASM_OR_NR(clip, f);
        if (f != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x20, pkt);
        VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
        VU0_OP("vftoi0.xyzw $vf25, $vf18");
        VU0_OP("vadd.xyzw $vf31, $vf6, $vf9");
        VU0_OP("vmaxx.xyzw $vf31, $vf31, $vf0x");
        VU0_OP("vminiz.xyzw $vf6, $vf31, $vf7z");
        VU0_OP("vmul.xyzw $vf18, $vf6, $vf17");
        VU0_OP("vftoi0.xyzw $vf24, $vf18");
        VU0_OP("vaddw.x $vf31, $vf21, $vf16w");
        VU0_OP("vmaxx.x $vf21, $vf31, $vf0x");
        VU0_OP("vmove.xy $vf14, $vf29");
        VU0_OP("vaddz.y $vf21, $vf0, $vf21z");
        VU0_OP("vadd.xy $vf20, $vf11, $vf15");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_OP("vnop");
        VU0_OP("vmove.xyz $vf26, $vf24");
        VU0_OP("vnop");
        VU0_SQC2(26, 0x30, pkt);
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x40, pkt);
        VU0_OP("vmulw.xy $vf27, $vf15, $vf7w");
        VU0_OP("vadd.xy $vf20, $vf11, $vf27");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_SQC2(24, 0x50, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x60, pkt);
        VU0_OP("vadd.xyzw $vf31, $vf5, $vf8");
        VU0_OP("vmaxx.xyzw $vf31, $vf31, $vf0x");
        VU0_OP("vminiz.xyzw $vf5, $vf31, $vf7z");
        VU0_OP("vmul.xyzw $vf18, $vf5, $vf17");
        VU0_OP("vftoi0.xyzw $vf29, $vf18");
        VU0_OP("vftoi4.xy $vf31, $vf11");
        VU0_OP("vftoi0.zw $vf31, $vf11");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf11, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf11");
        VU0_SQC2(29, 0x70, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0x80, pkt);
        VU0_OP("vmuly.xy $vf27, $vf15, $vf16y");
        VU0_OP("vmulw.xy $vf29, $vf27, $vf7w");
        VU0_OP("vadd.xy $vf20, $vf11, $vf29");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_SQC2(24, 0x90, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0xA0, pkt);
        VU0_OP("vadd.xy $vf20, $vf11, $vf27");
        VU0_OP("vftoi4.xy $vf31, $vf20");
        VU0_OP("vftoi0.zw $vf31, $vf20");
        VU0_CTC2_NI_ZERO(16);
        VU0_OP("vsub.xyw $vf0, $vf20, $vf0");
        VU0_OP("vsub.xy $vf0, $vf10, $vf20");
        VU0_OP("vmove.xyz $vf26, $vf24");
        VU0_SQC2(26, 0xB0, pkt);
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_OP("vnop");
        VU0_CFC2_NI(f, 16);
        f &= 0xC0;
        clip |= f;
        if (clip != 0) {
            VU0_OP("vnop");
            VU0_OP("vmfir.w $vf31, $vi5");
        }
        VU0_SQC2(31, 0xC0, pkt);
        s->cur = src;
        s->pkt = (KeQw *)pkt;
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): the packet pointer is read back after the stores */
        end = (u8 *)s->pkt;
        end += 0xD0;
        s->pkt = (KeQw *)end;
    }
    /* next segment position into $vf11 */
    void func_00280F90(void)
    {
        KeStrip *s = st;
        u8 *cur = s->cur;

        VU0_LQC2(11, 0, cur);
        s->cur = cur + s->stride;
        st->left--;
    }
    /* next segment position into $vf12 */
    void func_00280FD0(void)
    {
        KeStrip *s = st;
        u8 *cur = s->cur;

        VU0_LQC2(12, 0, cur);
        s->cur = cur + s->stride;
        st->left--;
    }

    if (a->bp->activeTail + a->bp->activeHead < 3) {
        return 0;
    }
    st = func_002B3888(0x40);
    s = st;
    start = a->pktPtr;
    s->start = start;
    s->pkt = (KeQw *)start;
    s->stride = 0x30;
    {
        register u32 w __asm__("$2");
        register void *tex __asm__("$3");
        register u32 *scl __asm__("$4");
        register u32 *col __asm__("$5");
        register void *cam __asm__("$6");
        /* DEBT(FAKE): the tag table is an operand of the original block that the block does not use */
        register void *tags __asm__("$7") = D_00373010;

        cam = a->camMtx;
        col = a->color;
        scl = a->scale;
        tex = a->texData;

        VU0_LQC2_IN1(1, cam, tags);
        VU0_LQC2(2, 0x10, cam);
        VU0_LQC2(3, 0x20, cam);
        VU0_LQC2(4, 0x30, cam);
        VU0_OP("vsubw.w $vf26, $vf0, $vf0w");
        VU0_OP("vsubw.y $vf16, $vf0, $vf0w");
        w = 0x437F0000;
        VU0_QMTC2_NI(31, w);
        VU0_OP("vaddx.z $vf7, $vf0, $vf31x");
        w = 0x45800000;
        VU0_QMTC2_NI(31, w);
        VU0_OP("vaddx.xy $vf10, $vf0, $vf31x");
        w = 0x80000000;
        VU0_QMTC2_NI(31, w);
        VU0_OP("vaddx.w $vf10, $vf26, $vf31x");
        VU0_LQC2(31, 0x0, col);
        VU0_OP("vaddw.x $vf21, $vf0, $vf31w");
        w = col[0];
        MMI_OP2Z("pextlb", w, w);
        MMI_OP2Z("pextlh", w, w);
        VU0_QMTC2_NI(5, w);
        VU0_OP("vitof0.xyzw $vf5, $vf5");
        w = col[1];
        MMI_OP2Z("pextlb", w, w);
        MMI_OP2Z("pextlh", w, w);
        VU0_QMTC2_NI(6, w);
        VU0_OP("vitof0.xyzw $vf6, $vf6");
        VU0_LQC2(31, 0x10, col);
        VU0_OP("vaddw.w $vf16, $vf26, $vf31w");
        w = col[4];
        MMI_OP3_Z2("pextlb", w, w);
        MMI_OP3_Z2("pextlh", w, w);
        MMI_OPI("psraw", w, w, 24);
        VU0_QMTC2_NI(8, w);
        VU0_OP("vitof0.xyzw $vf8, $vf8");
        w = col[5];
        MMI_OP3_Z2("pextlb", w, w);
        MMI_OP3_Z2("pextlh", w, w);
        MMI_OPI("psraw", w, w, 24);
        VU0_QMTC2_NI(9, w);
        VU0_OP("vitof0.xyzw $vf9, $vf9");
        VU0_LQC2(31, 0x30, col);
        VU0_OP("vaddx.w $vf7, $vf26, $vf31x");
        VU0_OP("vaddz.z $vf10, $vf0, $vf31z");
        MIPS_ASM_LW(w, 0x0, scl);
        VU0_QMTC2_NI(31, w);
        VU0_OP("vaddx.x $vf7, $vf0, $vf31x");
        MIPS_ASM_LW(w, 0x4, scl);
        VU0_QMTC2_NI(31, w);
        VU0_OP("vaddx.y $vf7, $vf0, $vf31x");
        VU0_LQC2(17, 0x0, tex);
        VU0_OP("vminiw.xyzw $vf17, $vf17, $vf0w");
        VU0_OP("vmaxx.xyzw $vf17, $vf17, $vf0x");
    }
    bp = a->bp;
    if (!(bp->flags & 0x1000)) {
        VU0_LQC2(31, 0x30, bp);
        VU0_OP("vmulx.xyzw $vf30, $vf8, $vf31x");
        VU0_OP("vadd.xyzw $vf30, $vf30, $vf5");
        VU0_OP("vminiz.xyzw $vf30, $vf30, $vf7z");
        VU0_OP("vmaxx.xyzw $vf5, $vf30, $vf0x");
        VU0_OP("vmulx.xyzw $vf30, $vf9, $vf31x");
        VU0_OP("vadd.xyzw $vf30, $vf30, $vf6");
        VU0_OP("vminiz.xyzw $vf30, $vf30, $vf7z");
        VU0_OP("vmaxx.xyzw $vf6, $vf30, $vf0x");
        VU0_OP("vmulx.w $vf30, $vf16, $vf31x");
        VU0_OP("vaddw.x $vf30, $vf21, $vf30w");
        VU0_OP("vmaxx.x $vf21, $vf30, $vf0x");
        s->src1 = (u8 *)bp + 0x40;
        s->count0 = bp->activeTail;
        s->count1 = bp->activeHead;
        s->src0 = (u8 *)bp + (bp->headIdx * 0x30 + 0x40);
    } else {
        s->stride = -0x30;
        s->count1 = bp->activeTail;
        s->src0 = (u8 *)bp + bp->activeHead * 0x30 + 0x10;
        /* DEBT(CAST): index product first, then the base (operand order of the original sum) */
        s->src1 = (u8 *)(bp->headIdx * 0x30 + (u32)((u8 *)bp + bp->activeTail * 0x30)) + 0x10;
        s->count0 = bp->activeHead;
    }
    st->tagAt = st->pkt;
    *st->pkt = D_00373010[0];
    st->pkt++;
    st->pkt->d[0] = a->test1;
    st->pkt->d[1] = 0x47;
    st->pkt++;
    st->pkt->d[0] = a->alpha1;
    st->pkt->d[1] = 0x42;
    st->pkt++;
    if (st->count0 != 0) {
        st->left = st->count0;
        st->cur = st->src0;
        func_00280F90();
        if (st->left == 0) {
            st->cur = st->src1;
            st->left = st->count1;
            goto second;
        }
        func_00280FD0();
        if (st->left == 0) {
            st->cur = st->src1;
            st->left = st->count1;
            goto third;
        }
        func_002803F8();
        st->count0--;
        func_00280860();
        if (st->count1 == 0) {
            func_00280D28();
            goto done;
        }
        st->left = st->count1;
        st->cur = st->src1;
        goto rest;
    } else {
        st->cur = st->src1;
        st->left = st->count1;
        func_00280F90();
    second:
        func_00280FD0();
    third:
        func_002803F8();
    rest:
        func_00280860();
        func_00280D28();
    }
done:
    p = (u8 *)st->pkt;
    *(u_long128 *)p = D_00373040;
    a->pktPtr = p + 0x20;
    a->gifTag = (u64 *)p;
    *(u_long128 *)(p + 0x10) = D_006F2D40;
    func_002B39C0(0x40);
    return 1;
}

/*
 * Adapted from the kh1 decompilation (third-party code; notice below).
 *
 * KeThBP_Update is adapted from the kh1 decompilation's src/ppp/keth.nostrict.c
 * (func_001a7c50): renamed to this project's names and written with this unit's
 * declarations, with FFX's own flag 0x2000 and jitter scale.
 * The notice applies to these parts only; it does not relicense the rest of
 * this file or the repository.
 *
 * Source: https://github.com/ShayVD/kh1-decomp.git, commit 0f7498619c3832aced0e7526da4934f95fa99658,
 * LICENSE sha256 35c985989e3712042671e4a12e0070e83100e7f076527329b3fa749afbbfa0ad
 *
 * MIT License
 *
 * Copyright (c) 2026 kh1-decomp contributors
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
struct KeThBPUpdateArg;
struct KeThBPInitArg;
void func_00281ED0(struct KeThBPInitArg *a);
void func_002DCFF8(Vec4 *dst, Vec4 *a, Vec4 *b, float t); /* DEBT(NAME): sceVu0InterVector in kh1 */
/* DEBT(NAME): {sceVu0RotMatrixX, sceVu0RotMatrixY, sceVu0RotMatrixZ, 0} in kh1; the layout fits, the identities
 * are not confirmed here */
extern void (*D_00373000[])(Vec4 *dst, void *src, float angle);

/*
 * DEBT(NAME): local views for KeThBP_Update. Offsets follow its accesses; field names describe that use and
 * are provisional. The unit's KeThBP and KeThBPUpdateArg typedefs (defined below the function) type
 * 0x08-0x0F, 0x14, 0x18 and 0x30 of the node, and 0x44 and 0x4C of the argument, differently; where offset
 * and type agree, their names are used here.
 */
typedef struct KeThPath {
    float pos[3];
    float k;                    /* 0x0C */
    float r1;                   /* 0x10 */
    float dw;                   /* 0x14 */
    float r0;                   /* 0x18 */
    struct KeThPath *next;      /* 0x1C */
} KeThPath;

struct KeThNode;

typedef struct KeThVtx {
    float pos[3];
    float w;                    /* 0x0C */
    u8 pad10[8];
    struct KeThNode *chain;     /* 0x18 */
    float f1c;                  /* 0x1C */
    Vec4 dir;                   /* 0x20 */
} KeThVtx;

typedef struct KeThLink {
    struct KeThNode *next;
    struct KeThNode **pprev;
} KeThLink;

typedef struct KeThNode {
    struct KeThNode *next;      /* 0x00 */
    struct KeThNode **pprev;    /* 0x04 */
    KeThLink link;              /* 0x08: chain link (next/pprev in V6LinkObj) */
    u8 pad10[4];
    KeThPath *path;             /* 0x14 */
    float t;                    /* 0x18 */
    u16 pos;                    /* 0x1C */
    u8 depth;                   /* 0x1E */
    u8 pad1F[0x11];
    float f30;                  /* 0x30 */
    u16 headIdx;                /* 0x34 */
    u8 tailIdx;                 /* 0x36 */
    u8 maxSegs;                 /* 0x37 */
    u16 activeTail;             /* 0x38 */
    u16 pad3A;
    u16 activeHead;             /* 0x3C */
    u16 flags;                  /* 0x3E */
    KeThVtx v[1];               /* 0x40 */
} KeThNode;

typedef struct KeThCfg {
    u8 pad0[0x20];
    float scl;                  /* 0x20 */
    float lerp;                 /* 0x24 */
    float angle;                /* 0x28 */
    float w0;                   /* 0x2C */
    u8 pad30[4];
    float speed;                /* 0x34 */
    u8 pad38[4];
    float jitter;               /* 0x3C */
    u8 depthMax;                /* 0x40 */
    u8 mask;                    /* 0x41 */
    u8 limit;                   /* 0x42 */
} KeThCfg;

typedef struct KeThArg {
    u8 mat[0x40];
    KeThNode *bp;               /* 0x40 */
    KeThPath *paths;            /* 0x44 */
    Pool *pool;                 /* 0x48 */
    KeThCfg *cfg;               /* 0x4C */
} KeThArg;

typedef struct KeThMsg {
    KeThNode *bp;
    u8 maxSegs;
} KeThMsg;

typedef struct KeThQ {
    float scl;
    float dist;
    float w;
    float w0;
    float r1;
    float r0;
    float dw;
    float k;
} KeThQ;

void KeThBP_Update(struct KeThBPUpdateArg *arg)
{
    KeThArg *a = (KeThArg *)arg; /* DEBT(CAST): KeThBPUpdateArg is defined below; see the view note */
    Vec4 m[4];
    Vec4 d;
    Vec4 dir;
    Vec4 cur;
    Vec4 tgt;
    KeThQ q;
    Vec4 sA0;
    Vec4 sB0;
    Vec4 sC0;
    KeThMsg msg;
    KeThNode *o;
    int fl;
    KeThVtx *base;
    int pos;
    int ti;
    int extra; /* DEBT(ORDER): declared after ti: stack slots follow declaration order */
    int rem;
    int lim2;
    int size;
    int lim;
    int ok;
    int nrm;
    float t;
    float nt;
    KeThCfg *cfg;
    int ni;
    int k;
    int adv;
    int s0;
    KeThPath *p;
    int head;
    KeThVtx *v;
    KeThVtx *prev;
    int i;
    int r;
    float f;
    KeThNode *no;
    KeThNode *ch;
    KeThVtx *cv;

    o = a->bp;
    fl = o->flags;
    if (fl & 0x800) {
        fl |= 0x40;
        fl &= 0xF7FF;
    }
    if (fl & 8) {
        if (!(fl & 0x20)) {
            fl |= 0x10;
            o->flags = fl;
            return;
        }
        fl &= ~8;
        fl |= 0x100;
    }
    base = o->v;
    t = o->t;
    cfg = a->cfg;
    ti = t;
    ok = 0;
    lim = cfg->mask;
    pos = o->pos;
    size = o->maxSegs;
    if (lim != 255) {
        ok = o->depth < cfg->depthMax;
    }
    nt = t + cfg->speed;
    nrm = (u16)(o->flags & 0x400);
    ni = nt;
    i = ni - ti;
    adv = i;
    if (!(fl & 2)) {
        t = nt;
        if (!(fl & 4)) {
            k = cfg->limit;
            if (ni >= k) {
                if (fl & 0x80) {
                    fl |= 0x20;
                }
                if (!(fl & 0x20)) {
                    adv = ni - k;
                    t = k;
                    i -= adv;
                } else {
                    adv = ni - k;
                    fl |= 4;
                    fl &= ~0x200;
                }
            }
        }
        extra = i;
    } else {
        extra = 0;
    }
    s0 = fl & 0x20;
    if (!s0) {
        adv = 0;
        if (fl & 0x100) {
            p = a->paths;
            o->path = p;
        } else {
            p = o->path;
        }
    } else {
        p = o->path;
        pos += adv;
        if (!p) {
            o->flags |= 0x10;
            return;
        }
        if (pos >= ti) {
            o->flags |= 0x10;
            return;
        }
    }
    head = o->headIdx;
    v = base + head;
    for (i = adv; i > 0; i--) {
        func_002803C0((LinkOwner *)v, s0); /* DEBT(CAST): a vertex starts with the LinkOwner layout */
        if (++head == size) {
            head = 0;
            v = base;
        } else {
            v++;
        }
    }
    o->headIdx = head;
    o->f30 += (float)adv;
    i = 0;
    q.scl = a->cfg->scl;
    q.w0 = a->cfg->w0;
    q.r1 = p->r1;
    q.r0 = p->r0;
    q.dw = p->dw;
    q.k = p->k;
    func_002DD0B0(&tgt, p->pos);
    func_00282798(&dir, &v->dir);
    dir.w = 0.0f;
    func_002DD0B0(&cur, v->pos);
    /* DEBT(ORDER): after the three vector copies; this order fixes reload's round-robin choice of spill regs */
    rem = ti - pos;
    lim2 = rem + extra;
    if ((fl & 0x120) == 0x100) {
        func_002DD038(&d, &tgt, &cur);
        q.dist = KeVu0VecLen(&d);
        q.w = q.w0;
        if (q.dist < q.r1) {
            q.w = q.w0 + (q.dw - q.dw * (q.dist - q.r0) / (q.r1 - q.r0));
        }
        func_002DCEC8(&d, &d);
        func_002DCFF8(&dir, &d, &dir, q.w);
        if (nrm) {
            func_002DCEC8(&dir, &dir);
        }
        r = func_00282628();
        D_00373000[r % 3](m, a->mat, a->cfg->angle * (float)(r % 1001 - 500) / 500.0f);
        func_002DCE08(&dir, m, &dir);
        func_002DCFF8(&dir, &dir, &v->dir, a->cfg->lerp);
        if (nrm) {
            func_002DCEC8(&dir, &dir);
        }
    }
    for (;;) {
        func_002DD038(&d, &tgt, &cur);
        q.dist = KeVu0VecLen(&d);
        if ((q.k != 0.0f && p->r0 < q.dist) || (q.k == 0.0f && q.dist < p->r0)) {
            if (!p->next) {
                t = pos + i;
                i++;
                fl |= 0x800;
                o->tailIdx = head; /* DEBT(ORDER): after the flag update, for the schedule */
                for (; i <= rem; i++) {
                    if (++head == size) {
                        head = 0;
                        v = base;
                    } else {
                        v++;
                    }
                    func_002803C0((LinkOwner *)v, fl & 0x20); /* DEBT(CAST): as above */
                }
                if (fl & 0x80) {
                    fl |= 0x20;
                }
                /* DEBT(GOTO): a break here makes ee-gcc rotate the loop (stmt.c expand_end_loop) */
                goto done;
            }
            p = p->next;
            func_002DD0B0(&tgt, p->pos);
            if (i == 0) {
                o->path = p;
            }
            q.r1 = p->r1;
            q.r0 = p->r0;
            q.dw = p->dw;
            q.k = p->k;
        }
        i++;
        if (lim2 < i) {
            o->tailIdx = head;
            /* DEBT(GOTO): as above */
            goto done;
        }
        prev = v;
        if (++head == size) {
            head = 0;
            v = base;
        } else {
            v++;
        }
        func_002DD0B0(&sB0, &cur);
        func_00282798(&sA0, &dir);
        func_002DD068(&sC0, &dir, q.scl);
        func_002DD020(&cur, &cur, &sC0);
        func_00282798(v->pos, &cur);
        q.w = q.w0;
        if (q.dist < q.r1) {
            q.w = q.w0 + (q.dw - q.dw * (q.dist - q.r0) / (q.r1 - q.r0));
            fl |= 0x2000;
        } else {
            fl &= ~0x2000;
        }
        func_002DCEC8(&d, &d);
        func_002DCFF8(&dir, &d, &dir, q.w);
        if (nrm) {
            func_002DCEC8(&dir, &dir);
        }
        r = func_00282628();
        D_00373000[r % 3](m, a->mat, a->cfg->angle * (float)(r % 1001 - 500) / 500.0f);
        func_002DCE08(&dir, m, &dir);
        if (i <= rem) {
            func_002DCFF8(&dir, &dir, &v->dir, a->cfg->lerp);
            if (nrm) {
                func_002DCEC8(&dir, &dir);
            }
            f = (2.0f * ((float)r * (1.0f / 32768.0f)) + -1.0f) * a->cfg->jitter;
            f += prev->f1c;
            if (f > 1.0f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            v->f1c += (f - v->f1c) * a->cfg->lerp;
            for (ch = v->chain; ch; ch = ch->link.next) {
                cv = &ch->v[ch->headIdx];
                func_00282798(cv->pos, &sB0);
                func_00282798(&cv->dir, &sA0);
                cv->f1c = v->f1c;
                ch->path = p;
            }
        } else {
            v->chain = 0;
            v->w = 1.0f;
            f = (2.0f * ((float)r * (1.0f / 32768.0f)) + -1.0f) * a->cfg->jitter;
            f += prev->f1c;
            if (f > 1.0f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            v->f1c = f;
            if (ok && !(r & lim)) {
                no = func_00282040(a->pool);
                if (no) {
                    o->depth++;
                    msg.bp = no;
                    msg.maxSegs = a->pool->size;
                    func_00281ED0((struct KeThBPInitArg *)&msg); /* DEBT(CAST): KeThMsg has KeThBPInitArg's layout */
                    no->flags |= o->flags & 0x1400;
                    no->path = p;
                    no->depth = o->depth;
                    no->f30 = o->f30 + (float)ti + (float)i - (float)rem;
                    func_00282798(no->v[0].pos, &sB0);
                    func_00282798(&no->v[0].dir, &sA0);
                    no->v[0].f1c = prev->f1c;
                    if (o->next) {
                        o->next->pprev = &no->next;
                    }
                    no->next = o->next;
                    no->pprev = &o->next;
                    o->next = no;
                    {
                        KeThLink *ln = &no->link;
                        if (v->chain) {
                            v->chain->link.pprev = &ln->next;
                        }
                        ln->next = v->chain;
                        ln->pprev = &v->chain;
                    }
                    v->chain = no;
                } else {
                    ok = 0;
                }
                if (o->depth >= a->cfg->depthMax) {
                    ok = 0;
                }
            }
        }
        func_00282798(&v->dir, &dir);
    }
done:
    i = o->headIdx;
    head = o->tailIdx;
    if (i < head) {
        o->activeHead = 0;
        o->activeTail = head - i + 1;
    } else if (head < i) {
        o->activeHead = head + 1;
        o->activeTail = o->maxSegs - i;
    } else {
        o->activeTail = 0;
        o->activeHead = 0;
    }
    o->t = t;
    o->pos = pos;
    o->flags = fl;
}

typedef struct KeTh4138Ev {
    int frameId;
    u32 memIdx;
    int memOfs;
    u8 enable;
} KeTh4138Ev;

void KeThBP_Update(KeThBPUpdateArg *a);
int func_00281010(KeThDrawArg *a);

typedef union {
    u32 w[4];
    u8 b[16];
} KeThTailTag;

void func_00281ED0(KeThBPInitArg *a)
{
    KeThBP *o = a->bp;
    KeThTailTag *tail;

    o->flags = 0;
    o->self = o;
    o->maxSegs = a->maxSegs;
    o->scale = 1.0f;
    o->qwc = ((u32)o->maxSegs * 0x30 >> 4) + 2;
    o->dmaTagId = 0x70;
    o->vifCmd = 0x040000B0;
    o->segCount = 0;
    o->prevLen = 0;
    o->headIdx = 0;
    o->tailIdx = 0;
    o->activeHead = 0;
    o->activeTail = 0;
    o->curIdx = 0;
    o->curLen = 0;
    o->pprev = 0;
    o->next = 0;
    o->age = 0;
    o->life = 0;
    o->param58 = 0;
    tail = (KeThTailTag *)((u8 *)o + (o->maxSegs * 0x30 + 0x40));
    tail->w[0] = 0;
    tail->w[1] = 0x11000000;
    tail->w[2] = 0x14000000;
    tail->w[3] = 0x11000000;
}

void KeThBP_Quit(PoolNode *n)
{
    V6LinkObj *o = (V6LinkObj *)n; /* DEBT(CAST): the pool hands out untyped nodes */
    V6Link30 *p = o->ent;
    int f = o->h3E & 0x20;
    int i;

    for (i = o->h3C; i > 0; i--, p++) {
        func_002803C0(&p->o, f);
    }
    p = &o->ent[o->h34];
    for (i = o->h38; i > 0; i--, p++) {
        func_002803C0(&p->o, f);
    }
    if (o->pprev != 0) {
        if (o->next != 0) {
            o->next->pprev = o->pprev;
        }
        *o->pprev = o->next;
    }
}

void *func_00282040(Pool *pool) {
    PoolNode *node = pool->free;

    if (node == 0) {
        return 0;
    }
    pool->free = node->next;
    return node;
}

void func_00282060(Pool *pool, u8 count, u8 size) {
    PoolNode *node;
    int stride;
    int i;

    pool->count = count;
    pool->size = size;
    node = (PoolNode *)(pool + 1);
    pool->free = node;
    stride = (u8)(size - 1) * 0x30 + 0x80;
    pool->stride = stride;
    for (i = count - 1; i > 0; i--) {
        PoolNode *cur = node;
        node = (PoolNode *)((char *)node + stride);
        cur->next = node;
    }
    node->next = 0;
}

void func_002820C0(PoolNode **list, Pool *pool)
{
    PoolNode *n = *list;
    PoolNode *cur;

    while (n != 0) {
        cur = n;
        n = n->next;
        KeThBP_Quit(cur);
        cur->next = pool->free;
        ((PoolNode *)&pool->free)->next = cur; /* DEBT(CAST): the free-list head acts as a node (aliases cur->next) */
    }
    *list = 0;
}

void func_00282128(KeThCp *cp, Pool *pool, void *a2, void *a3)
{
    KeThBPInitArg init;
    KeThBP *o = (KeThBP *)func_00282040(pool);
    int flg;

    if (o == 0) {
        return;
    }
    init.bp = o;
    init.maxSegs = pool->size;
    flg = 0x100;
    func_00281ED0(&init);
    o->param5C = 0;
    o->state = 0;
    if (cp->flags & 4) {
        flg = 0x180;
    }
    if (cp->flags & 0x10) {
        flg |= 0x200;
    }
    if (cp->flags & 8) {
        flg |= 0x400;
    }
    if (cp->flags & 0x20) {
        flg |= 0x1000;
    }
    o->flags |= flg;
    func_00282798((u8 *)o + 0x40, a2);
    func_00282798((u8 *)o + 0x60, a3);
    if (cp->head != 0) {
        cp->head->pprev = &o->next;
    }
    o->next = cp->head;
    cp->head = o;
    __asm__ volatile("" ::: "memory"); /* DEBT(ORDER): keep pprev store after head store */
    o->pprev = &cp->head;
}

void KeThCp_Update(KeThCpUpdateArg *a)
{
    KeThCp *cp = a->cp;
    KeThBPUpdateArg u;
    KeThBP *o;
    int f = 0;

    if (cp->flags & 2) {
        cp->flags &= ~2;
        f = 0x20;
    }
    func_002DD128(&u);
    u.texData = a->texData;
    u.pool = a->pool;
    u.sub = a->sub;
    o = cp->head;
    while (o != 0) {
        if (o->flags & 0x200) {
            func_00282798((u8 *)o + (o->headIdx * 0x30 + 0x40), a->pos);
            func_00282798((u8 *)o + o->headIdx * 0x30 + 0x60, a->dir);
        }
        if (o->flags & 0x100) {
            o->flags |= f;
        }
        u.bp = o;
        KeThBP_Update(&u);
        if (o->flags & 0x10) {
            KeThBP *cur = o;
            PoolNode *pn = (PoolNode *)cur;
            o = o->next;
            if (cur->next != 0) {
                cur->next->pprev = cur->pprev;
            }
            *cur->pprev = cur->next;
            KeThBP_Quit(pn);
            pn->next = a->pool->free;
            ((PoolNode *)&a->pool->free)->next = pn; /* DEBT(CAST): free-list head acts as a node (aliases pn->next) */
        } else {
            o = o->next;
        }
    }
}

void func_00282358(KeThCp *cp, void *a1, void *a2, void *a3, u8 **pbuf, u64 a5, u64 a6, void *a7)
{
    KeThDrawArg d;
    u8 *cur = *pbuf;
    u8 *prev = cur;
    KeThBP *o = cp->head;

    d.color = a3;
    d.camMtx = a1;
    d.scale = a2;
    d.alpha1 = a5;
    d.test1 = a6;
    d.texData = a7;
    d.pktPtr = cur + 0x10;
    while (o != 0) {
        d.bp = o;
        if (func_00281010(&d) != 0) {
            prev = cur;
            cur = d.pktPtr;
            *(u_long128 *)prev = 0; /* DEBT(TYPE): 128-bit zero store via TI mode */
            prev[3] = 0x10;
            *(u16 *)prev = ((u32)(cur - prev) >> 4) - 1;
            d.pktPtr += 0x10;
        }
        o = o->next;
    }
    if (cur != *pbuf) {
        u32 *ch = func_002DB6D8(2);
        *d.gifTag |= 0x8000;
        prev[3] = 0x70;
        func_002DA610(0, 0);
        func_002F8660(0);
        func_002DBA28(ch, (int)*pbuf);
        *pbuf = cur;
    }
}

void func_00282478(Pair *p) {
    p->ptr = 0;
    p->flag = 0;
}

int func_00282488(float *v, float *out)
{
    float x = v[0];
    float y = v[1];
    float a;
    double t;

    a = x * y; /* DEBT(FAKE): the product shares the result variable (register steering) */
    if (a > 0.0f) {
        a = -3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
        t = func_002E76D0(func_002ED038(y / x));
        a = func_002EC440(func_002EBBB0(func_002ED038(a), t));
    } else if (a < 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
        t = func_002E76D0(func_002ED038(x / y));
        a = func_002EC440(func_002EBC08(func_002ED038(a), t));
    } else if (x != 0.0f) {
        a = 3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
    } else if (y != 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
    } else {
        return 0;
    }
    *out = a;
    return 1;
}

/* NAME guess: LCG random step */
void func_00282608(void) {
    D_00373050 = (D_00373050 * 0x80D + 7) & 0xFFFF;
}

int func_00282628(void) {
    float a;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    return (int)(a * 32768.0f);
}

float func_00282A58(float x);

typedef struct BallLine {
    Vec4 p;
    Vec4 d;
    float r;
    float t;
} BallLine;

int KeVu0ItrsBallLine(BallLine *bl) {
    float a;
    float b;
    float c;
    float d;

    a = bl->d.x * bl->d.x;
    a += bl->d.y * bl->d.y;
    a += bl->d.z * bl->d.z;
    b = bl->d.x * bl->p.x;
    b += bl->d.y * bl->p.y;
    b += bl->d.z * bl->p.z;
    b *= 2.0f;
    c = bl->p.x * bl->p.x;
    c += bl->p.y * bl->p.y;
    c += bl->p.z * bl->p.z;
    c -= bl->r * bl->r;
    d = b * b - 4.0f * a * c;
    c = -b;
    b = 2.0f * a;
    if (d < 0.0f) {
        return 0;
    }
    bl->t = (c - func_00282A58(d)) / b;
    return 1;
}

float func_00282758(float x, float y) {
    union {
        u_long128 q;
        float f[4];
    } v;

    v.f[0] = x;
    v.f[1] = y;
    VU0_LQC2(1, 0, &v);
    VU0_OP("vmaxy.x $vf1, $vf1, $vf1y");
    VU0_SQC2(1, 0, &v);
    return v.f[0];
}

/* lui d, imm as an instruction of its own: the first step of the 0x4580_0000_4580_0000 pair built below */
/* The leaves below keep the original's `sqc2; jr $ra; nop` ending.  The original source wrote each body as a single
 * multi-instruction asm block, which gcc never moves into a delay slot; with one statement per instruction gcc would
 * fill the jr delay slot with the last store, so every leaf ends in an explicit MIPS_NOP() that takes the slot. */
#define KE_ASM_LUI(d, imm) __asm__ volatile("lui %0, " #imm : "=r"(d))

void func_00282780(Vec4 *dst, const Vec4 *src)
{
    VU0_LQC2(1, 0, dst);
    VU0_LQC2(2, 0, src);
    VU0_OP("vmove.xy $vf1, $vf2");
    /* the original stores $vf31, not the merged $vf1 */
    VU0_SQC2(31, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_00282798(void *dst, void *src)
{
    VU0_LQC2(1, 0, dst);
    VU0_LQC2(4, 0, src);
    VU0_OP("vmove.xyz $vf1, $vf4");
    VU0_SQC2(1, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_002827B0(Vec4 *dst, const Vec4 *src, float scale)
{
    MIPS_ASM_SWC1(scale, 0, dst);
    VU0_LQC2(1, 0, dst);
    VU0_LQC2(2, 0, src);
    VU0_OP("vmulx.xyz $vf2, $vf2, $vf1x");
    VU0_SQC2(2, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_002827D0(Vec4 *dst, const Vec4 *src, float scale)
{
    MIPS_ASM_SWC1(scale, 0, dst);
    VU0_LQC2(1, 0, dst);
    VU0_LQC2(2, 0, src);
    VU0_OP("vmulx.xy $vf2, $vf2, $vf1x");
    VU0_SQC2(2, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

#define KE_VEC_OP3(op) do { \
    VU0_LQC2(1, 0, lhs); \
    VU0_LQC2(2, 0, rhs); \
    VU0_LQC2(3, 0, dst); \
    VU0_OP(op " $vf3, $vf1, $vf2"); \
    VU0_SQC2(3, 0, dst); \
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */ \
} while (0)

void func_002827F0(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_VEC_OP3("vadd.xy");
}

void func_00282810(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_VEC_OP3("vsub.xyz");
}

void func_00282830(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_VEC_OP3("vadd.xyz");
}

void func_00282850(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_VEC_OP3("vsub.xy");
}

/* Clip test of $vf<in> against [0, 4096) in x/y (0x4580_0000 = 4096.0f in both words of $vf29): when it falls outside,
 * the GS ADC bit (0x8000) goes into w of the packed screen vertex $vf<out>. */
/* a plain statement list (no do/while: its loop notes would align the label after the if below) */
#define KE_CLIP_XY(in, out, flag) \
    KE_ASM_LUI(flag, 0x4580); \
    MIPS_ASM_DSLL(flag, 16); \
    MIPS_ASM_ORI(flag, 0x4580); \
    MIPS_ASM_DSLL(flag, 16); \
    VU0_QMTC2_NI(29, flag); \
    VU0_CTC2_NI_ZERO(16); \
    VU0_OP("vsub.xyw $vf0, $vf" #in ", $vf0"); \
    VU0_OP("vsub.xy $vf0, $vf29, $vf" #in); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_CFC2_NI(flag, 16); \
    MIPS_ASM_ANDI(flag, 0xC0)

void func_00282870(void *dst, const void *pos, const void *offset)
{
    u64 flag;

    VU0_LQC2(1, 0, pos);
    VU0_LQC2(2, 0, offset);
    VU0_OP("vadd.xy $vf1, $vf1, $vf2");
    VU0_OP("vftoi4.xy $vf31, $vf1");
    VU0_OP("vftoi0.zw $vf31, $vf1");
    KE_CLIP_XY(1, 31, flag);
    if (flag != 0) {
        MIPS_ADDIU0(flag, 0x0);
        MIPS_ORI0(flag, 0x8000);
        VU0_CTC2_NI(1, flag);
        VU0_OP("vmfir.w $vf31, $vi1");
    }
    VU0_SQC2(31, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_002828E0(void *dst, const void *pos)
{
    u64 flag;

    VU0_LQC2(1, 0, pos);
    VU0_OP("vftoi4.xy $vf2, $vf1");
    VU0_OP("vftoi0.zw $vf2, $vf1");
    KE_CLIP_XY(1, 2, flag);
    if (flag != 0) {
        MIPS_ADDIU0(flag, 0x0);
        MIPS_ORI0(flag, 0x8000);
        VU0_CTC2_NI(1, flag);
        VU0_OP("vmfir.w $vf2, $vi1");
    }
    VU0_SQC2(2, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

void func_00282948(Vec4 *dst, const Vec4 *src)
{
    VU0_LQC2(1, 0, src);
    VU0_OP("vmul.xy $vf31, $vf1, $vf1");
    VU0_OP("vaddy.x $vf31, $vf31, $vf31y");
    VU0_OP(".word 0x4A1F03BD"); /* vsqrt Q, $vf31x */
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf31, $vf0, Q");
    VU0_OP("vdiv Q, $vf0w, $vf31x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xy $vf31, $vf1, Q");
    VU0_SQC2(31, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

int func_00282978(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    int flag;

    VU0_LQC2(1, 0x0, matrix);
    VU0_LQC2(2, 0x10, matrix);
    VU0_LQC2(3, 0x20, matrix);
    VU0_LQC2(4, 0x30, matrix);
    VU0_LQC2(5, 0x0, src);
    VU0_OP("vmulax.xyzw ACC, $vf1, $vf5x");
    VU0_OP("vmadday.xyzw ACC, $vf2, $vf5y");
    VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf5z");
    VU0_OP("vmaddw.xyzw $vf5, $vf4, $vf5w");
    VU0_OP("vdiv Q, $vf0w, $vf5w");
    KE_ASM_LUI(flag, 0x4580);
    MIPS_ASM_DSLL(flag, 16);
    MIPS_ASM_ORI(flag, 0x4580);
    MIPS_ASM_DSLL(flag, 16);
    VU0_QMTC2_NI(29, flag);
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf5, $vf5, Q");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CTC2_NI_ZERO(16);
    VU0_OP("vsub.xyw $vf0, $vf5, $vf0");
    VU0_OP("vsub.xy $vf0, $vf29, $vf5");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(flag, 16);
    MIPS_ASM_ANDI(flag, 0xC0);
    VU0_SQC2(5, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
    return flag;
}

void func_002829F8(Vec4 *dst, const Vec4 *src)
{
    VU0_LQC2(10, 0, src);
    VU0_OP("vdiv Q, $vf0w, $vf10w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf9, $vf10, Q");
    VU0_OP("vftoi4.xy $vf9, $vf9");
    VU0_OP("vftoi0.z $vf9, $vf9");
    VU0_OP("vftoi0.w $vf9, $vf10");
    VU0_SQC2(9, 0, dst);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
}

float func_00282A20(int n, float x)
{
    float r = 1.0f;
    int i;

    for (i = 0; i < n; i++) {
        r *= x;
    }
    return r;
}

float func_00282A58(float x) {
    union {
        u_long128 q;
        float f[4];
    } v;
    float r;

    v.f[1] = x;
    VU0_LQC2(10, 0, &v);
    VU0_OP("vsqrt Q, $vf10y");
    VU0_OP("vwaitq");
    VU0_CFC2_NI(r, 22);
    return r;
}

float KeVu0VecLen(Vec4 *v) {
    union {
        u_long128 q;
        float f[4];
    } o;

    VU0_LQC2(10, 0, v);
    VU0_OP("vmul.xyz $vf10, $vf10, $vf10");
    VU0_OP("vmove.xyz $vf9, $vf10");
    VU0_OP("vaddx.y $vf9, $vf9, $vf9x");
    VU0_OP("vaddy.z $vf9, $vf9, $vf9y");
    VU0_OP("vsqrt Q, $vf9z");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf10, $vf0, Q");
    VU0_SQC2(10, 0, &o);
    return o.f[0];
}

float KeVu0VecLenXY(Vec4 *v) {
    float r;

    VU0_LQC2(10, 0, v);
    VU0_OP("vmul.xy $vf10, $vf10, $vf10");
    VU0_OP("vaddx.y $vf10, $vf10, $vf10x");
    VU0_OP("vsqrt Q, $vf10y");
    VU0_OP("vwaitq");
    VU0_CFC2_NI(r, 22);
    return r;
}

/* NAME guess: length of difference vector (result discarded by this wrapper) */
void func_00282AE0(Vec4 *a, Vec4 *b) {
    Vec4 d;

    func_002DD038(&d, a, b);
    KeVu0VecLen(&d);
}

u16 func_00282B10(IdPool *pool) {
    u16 head;

    if (pool->head == 0xFFFF) {
        return 0xFFFF;
    }
    head = pool->head;
    pool->head = pool->next[head];
    return head;
}

void func_00282B40(IdPool *pool, u16 *next, u16 count) {
    u16 i;

    pool->next = next;
    pool->head = 0;
    pool->count = count;
    for (i = 1; i < count; i++) {
        *next++ = i;
    }
    *next = 0xFFFF;
}

extern u_long128 D_00373060[2];
extern s8 D_00373080[32];
void func_002DCFB8(Vec4 *dst, Vec4 *src, float s);

void func_00282B88(u32 c0, u32 c1, u32 *dst, float f)
{
    Vec4 step_col;
    Vec4 cur_col;
    u32 col1 = c1;
    u32 col0 = c0;
    s8 *step;
    s32 n;
    s32 i;
    u32 *p;
    float cnt;
    u8 *p1;
    u8 *p0;

    n = (s32)f;
    {
        register u_long128 *s __asm__("$4");
        step = (s8 *)func_002B3888(0x20);
        s = D_00373060;
        ((u_long128 *)step)[0] = s[0];
        ((u_long128 *)step)[1] = s[1];
    }
    if (n < 0) {
        if (n < -0x100) {
            n = -0x100;
        }
        n += 0x100;
        p = dst + (n & 0xE0) + D_00373080[n & 0x1F];
        for (i = n; i < 0x100; i++) {
            *p = col0;
            p += step[i & 0x1F];
        }
        cnt = (float)n;
        p = dst;
        i = 0;
    } else {
        if (n >= 0x100) {
            n = 0xFF;
        }
        p = dst;
        for (i = 0; i < n; i++) {
            *p = col1;
            p += step[i & 0x1F];
        }
        cnt = 256.0f - (float)n;
        n = 0x100;
    }
    p1 = (u8 *)&col1;
    p0 = (u8 *)&col0;
    cur_col.x = p1[0];
    cur_col.y = p1[1];
    cur_col.z = p1[2];
    cur_col.w = p1[3];
    step_col.x = p0[0];
    step_col.y = p0[1];
    step_col.z = p0[2];
    step_col.w = p0[3];
    func_002DD038(&step_col, &step_col, &cur_col);
    func_002DCFB8(&step_col, &step_col, cnt);
    for (; i < n; i++) {
        u32 c = ((u32)cur_col.w << 24) | (u32)cur_col.x;
        c |= ((u32)cur_col.y << 8) | ((u32)cur_col.z << 16);
        *p = c;
        func_002DD020(&cur_col, &cur_col, &step_col);
        p += step[i & 0x1F];
    }
    func_002B39C0(0x20);
}

extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];
extern u8 D_006A39B0[];
extern u8 *op1_md_draw(void *, void *);

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 x04;
    /* 0x08 */ u16 x08;
    /* 0x0A */ u8 x0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ u16 x0C;
    /* 0x0E */ u16 x0E;
    /* 0x10 */ s32 x10;
    /* 0x14 */ s32 x14;
    /* 0x18 */ u8 col[4];
    /* 0x1C */ s32 x1C;
    /* 0x20 */ void *x20;
    /* 0x24 */ void *x24;
    /* 0x28 */ void *x28;
    /* 0x2C */ void *x2C;
    /* 0x30 */ void *x30;
    /* 0x34 */ u8 *x34;
    /* 0x38 */ u32 x38;
    /* 0x3C */ u32 x3C;
    /* 0x40 */ u32 x40;
    /* 0x44 */ void *x44;
    /* 0x48 */ u8 pad48[0x20];
} MdDrawParam282E;

#define KE_MUL_COL(dst_p, src_p, mng_p) { \
        void *_s = (src_p); \
        register void *_m __asm__("$4") = (mng_p); \
        register void *_d __asm__("$2") = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(_s), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m), "r"(_s) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d), "r"(_s), "r"(_m) : "memory"); \
    }

void func_00282E68(u8 *base, s32 mdl_idx, void *col_src, s32 arg3, s32 u_off, s32 v_off, u8 flags_in, void *arg7, u16 *arg8, s32 arg9)
{
    float mat[4][4];
    MdDrawParam282E draw;
    u8 *mdl;

    (void)arg8;
    KE_MUL_COL(draw.col, col_src, (u8 *)ppvMng + 0x70);
    {
        register int alpha __asm__("$3") = draw.col[3];
        __asm__("" : "+r"(alpha));
        if (alpha == 0) {
            return;
        }
    }
    draw.flags = 0;
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (mdl_idx << 5) + 0x1C);
    if (flags_in & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (flags_in & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (flags_in & 4) {
        draw.flags |= 0x200;
    }
    if (flags_in & 8) {
        draw.flags |= 0x100;
    }
    if (flags_in & 0x10) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    }
    if (flags_in & 0x20) {
        draw.x44 = arg7;
    } else {
        draw.x44 = 0;
    }
    draw.x08 = *(u16 *)(mdl + 0x16);
    draw.x1C = arg9;
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x0E = arg3;
    draw.x10 = u_off << 16;
    draw.x14 = v_off << 16;
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x40 = 0;
    draw.x0A = 0;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

typedef struct KeHazeArg {
    float pos[4];       /* 0x00 */
    float col[4];       /* 0x10 */
    void *tbl;          /* 0x20 */
    u8 *pkt;            /* 0x24 */
    void *mtx;          /* 0x28 */
    s32 z;              /* 0x2C */
    float size[3];      /* 0x30 */
    s32 flags;          /* 0x3C */
    u64 tex0;           /* 0x40 */
    u64 scissor;        /* 0x48 */
    u64 xyoffset;       /* 0x50 */
    float f58;
    float f5C;
} KeHazeArg;

/* Builds the GS setup packet of the haze sprite in scratch memory and loads it, with the constants of
 * func_002832F0, into VU0 registers. */
void func_002830A0(KeHazeArg *a)
{
    u64 *buf = func_002B3888(0x90);
    u64 sc;
    u64 ofs;
    s32 x, y;

    buf[0] = 0x4000000000000001;
    buf[1] = 0xEEEE;
    buf[2] = (a->tex0 & ~(0xFFULL << 26)) | (0xAAULL << 26);
    buf[3] = 6;
    if (a->flags & 4) {
        buf[4] = 0x31001;
    } else {
        buf[4] = 0x71001;
    }
    buf[5] = 0x47;
    buf[6] = 0x44;
    buf[7] = 0x42;
    sc = a->scissor;
    buf[8] = 0xA | ((sc & 0x7FF) << 4) | ((((sc >> 16) & 0x7FF) - 1) << 14) | (((sc >> 32) & 0x7FF) << 24)
             | ((((sc >> 48) & 0x7FF) - 1) << 34);
    buf[9] = 8;
    buf[10] = 0x302EC0000000000A;
    buf[11] = 0x412;
    buf[12] = 0x1000000000008001;
    buf[13] = 0xE;
    buf[15] = 0x47;
    ofs = a->xyoffset;
    ((u32 *)buf)[0x1C] = ((u32 *)&D_006F2D40)[0];
    ((u32 *)buf)[0x1D] = ((u32 *)&D_006F2D40)[1];
    y = ((ofs >> 32) & 0xFFFF) - 8;
    x = (ofs & 0xFFFF) - 8;
    ((s32 *)buf)[0x20] = x;
    ((s32 *)buf)[0x21] = y;
    {
        /* DEBT(REG): the original block names its registers ($a0, $v1, scratch $v0) */
        register void *mtx __asm__("$4") = a->mtx;
        register void *tbl __asm__("$3") = a->tbl;
        register u64 k __asm__("$2");

        VU0_LQC2(25, 0x0, buf);
        VU0_LQC2(27, 0x10, buf);
        VU0_LQC2(29, 0x20, buf);
        VU0_LQC2(21, 0x30, buf);
        VU0_LQC2(14, 0x40, buf);
        VU0_LQC2(20, 0x50, buf);
        VU0_LQC2(9, 0x60, buf);
        VU0_LQC2(3, 0x70, buf);
        VU0_LQC2(2, 0x0, tbl);
        VU0_LQC2(31, 0x10, tbl);
        VU0_OP("vadd.y $vf2, $vf0, $vf31");
        k = 0x3A800000;
        VU0_QMTC2_NI(24, k);
        VU0_LQC2(4, 0x0, mtx);
        VU0_LQC2(5, 0x10, mtx);
        VU0_LQC2(6, 0x20, mtx);
        VU0_LQC2(7, 0x30, mtx);
        VU0_LQC2(11, 0x80, buf);
        VU0_OP("vitof4.xyzw $vf11, $vf11");
        VU0_LQC2(31, 0x50, a);
        VU0_OP("vmove.x $vf15, $vf0");
        VU0_OP("vaddw.y $vf15, $vf0, $vf31w");
        VU0_OP("vaddz.x $vf17, $vf0, $vf31z");
        VU0_OP("vmove.y $vf17, $vf0");
        k = 0x3F3504F33F3504F3;
        VU0_QMTC2_NI(16, k);
        VU0_OP("vmul.xy $vf16, $vf16, $vf2");
        VU0_LQC2(1, 0x30, a);
        VU0_OP("vmul.xy $vf1, $vf2, $vf1");
        VU0_OP("vmulz.xy $vf18, $vf2, $vf1z");
        VU0_OP("vmulz.xy $vf19, $vf16, $vf1z");
        VU0_OP("vmul.x $vf16, $vf16, $vf17");
        VU0_OP("vmul.y $vf16, $vf16, $vf15");
        VU0_OP("vmul.y $vf15, $vf15, $vf2");
        VU0_OP("vmul.x $vf17, $vf17, $vf2");
        k = 0x45800000;
        VU0_QMTC2_NI(28, k);
        VU0_OP("vaddx.y $vf28, $vf0, $vf28x");
        VU0_OP("vaddw.z $vf26, $vf0, $vf0w");
        VU0_OP("vsubw.w $vf30, $vf0, $vf0w");
    }
    func_002B39C0(0x90);
}


typedef struct {
    /* 0x00 */ float pos[4];
    /* 0x10 */ float col[4];
    /* 0x20 */ s32 pad20;
    /* 0x24 */ u8 *out;
    /* 0x28 */ s32 pad28;
    /* 0x2C */ s32 depth;
    /* 0x30 */ s32 pad30[3];
    /* 0x3C */ s8 flags;
} Ke2832F0Arg;

/* Tier 1: the VU0 block is one macro per instruction with its branches written as C control flow. */
/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for explicit nop padding. */
int func_002832F0(void *arg)
{
    s32 pos[4];
    /* DEBT(REG): $a2 (input), $a1/$a0 (results) and $v0 (scratch) are the registers the original VU0 block names */
    register Ke2832F0Arg *p __asm__("$6") = (Ke2832F0Arg *)arg;
    u8 *out = p->out;
    register s32 clip __asm__("$5");
    register s32 rejected __asm__("$4");
    register s32 flags __asm__("$2");
    /* DEBT(FAKE): $0 as a variable, for the block's hand-written `add $a1, $zero, $zero` */
    register s32 zero __asm__("$0");

    VU0_LQC2(8, 0x0, p);
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
    VU0_OP("vmaddw.xyzw $vf12, $vf7, $vf8w");
    VU0_OP("vdiv Q, $vf0w, $vf12w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf12, $vf12, Q");
    VU0_OP("vmulq.y $vf15, $vf15, Q");
    VU0_OP("vmulq.xy $vf16, $vf16, Q");
    VU0_OP("vmulq.x $vf17, $vf17, Q");
    VU0_OP("vmove.zw $vf10, $vf12");
    VU0_OP("vsub.x $vf10, $vf12, $vf17");
    VU0_OP("vsub.y $vf10, $vf12, $vf15");
    VU0_OP("vadd.x $vf13, $vf17, $vf17");
    VU0_OP("vadd.y $vf13, $vf15, $vf15");
    VU0_OP("vsub.xy $vf13, $vf28, $vf13");
    VU0_CTC2_NI_ZERO(16);
    VU0_OP("vsub.xyw $vf0, $vf10, $vf0");
    VU0_OP("vsub.xy $vf0, $vf13, $vf10");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(clip, 16);
    MIPS_ASM_ANDI(clip, 0x80);
    if (clip == 0) {
        VU0_OP("vnop");
        VU0_OP("vmulq.xy $vf22, $vf18, Q");
        VU0_OP("vmulq.xy $vf23, $vf19, Q");
        VU0_OP("vmulq.xy $vf31, $vf1, Q");
        VU0_OP("vadd.xy $vf11, $vf11, $vf31");
        VU0_LQC2(31, 0x10, p);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_SQC2(31, 0x70, out);
        MIPS_ASM_LB(flags, 0x3C, p);
        MIPS_ASM_ANDI(flags, 0x1);
        if (flags == 0) {
            MIPS_NOP();
            VU0_OP("vsub.w $vf31, $vf0, $vf0");
        }
        VU0_SQC2(25, 0x0, out);
        VU0_SQC2(27, 0x10, out);
        VU0_SQC2(29, 0x20, out);
        VU0_SQC2(21, 0x30, out);
        VU0_SQC2(14, 0x40, out);
        VU0_SQC2(20, 0x50, out);
        VU0_SQC2(31, 0xA0, out);
        VU0_SQC2(31, 0xD0, out);
        VU0_SQC2(31, 0x100, out);
        VU0_SQC2(31, 0x130, out);
        VU0_SQC2(31, 0x160, out);
        VU0_SQC2(31, 0x190, out);
        VU0_SQC2(31, 0x1C0, out);
        VU0_SQC2(31, 0x1F0, out);
        VU0_SQC2(31, 0x220, out);
        VU0_SQC2(9, 0x240, out);
        VU0_SQC2(3, 0x250, out);
        VU0_OP("vftoi4.xyz $vf30, $vf12");
        VU0_SQC2(30, 0x80, out);
        VU0_OP("vsub.xy $vf30, $vf12, $vf11");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x60, out);
        VU0_OP("vadd.xy $vf10, $vf12, $vf15");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0xB0, out);
        VU0_SQC2(30, 0x230, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vadd.y $vf30, $vf30, $vf22");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x90, out);
        VU0_SQC2(26, 0x210, out);
        VU0_OP("vadd.xy $vf10, $vf12, $vf16");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0xE0, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vadd.xy $vf30, $vf30, $vf23");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0xC0, out);
        VU0_OP("vadd.xy $vf10, $vf12, $vf17");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0x110, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vadd.x $vf30, $vf30, $vf22");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0xF0, out);
        VU0_OP("vadd.x $vf10, $vf12, $vf16");
        VU0_OP("vsub.y $vf10, $vf12, $vf16");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0x140, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vadd.x $vf30, $vf30, $vf23");
        VU0_OP("vsub.y $vf30, $vf30, $vf23");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x120, out);
        VU0_OP("vsub.xy $vf10, $vf12, $vf15");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0x170, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vsub.y $vf30, $vf30, $vf22");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x150, out);
        VU0_OP("vsub.xy $vf10, $vf12, $vf16");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0x1A0, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vsub.xy $vf30, $vf30, $vf23");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x180, out);
        VU0_OP("vsub.xy $vf10, $vf12, $vf17");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0x1D0, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vsub.x $vf30, $vf30, $vf22");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x1B0, out);
        VU0_OP("vsub.x $vf10, $vf12, $vf16");
        VU0_OP("vadd.y $vf10, $vf12, $vf16");
        VU0_OP("vftoi4.xyz $vf30, $vf10");
        VU0_SQC2(30, 0x200, out);
        VU0_OP("vsub.xy $vf30, $vf10, $vf11");
        VU0_OP("vsub.x $vf30, $vf30, $vf23");
        VU0_OP("vadd.y $vf30, $vf30, $vf23");
        VU0_OP("vmulx.xy $vf26, $vf30, $vf24x");
        VU0_SQC2(26, 0x1E0, out);
        VU0_SQC2(12, 0x0, pos);
        MIPS_ADD(clip, zero, zero);
    }
    MIPS_ADDIU0(rejected, 0x80);
    if (clip != rejected) {
        p->out = out + 0x260;
        p->depth = pos[2];
        return 1;
    }
    return 0;
}


typedef struct KeThEv {
    s32 w00;
    u32 w04;
    s32 w08;
    s32 pad0C;
    u16 h10[16];
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    u16 h54;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 b5A;
    u8 b5B;
    u8 b5C;
} KeThEv;

typedef struct KeThSub {
    u8 b00[8];
    u8 pad08[4];
    float f0C;
    u8 b10[8];
    u8 pad18[4];
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 b40;
    u8 b41;
    u8 b42;
    u8 pad43;
} KeThSub;

typedef struct KeThWork {
    KeThCp cp;
    u8 pad08[8];
    KeThSub sub;
    u8 pad54[0xC];
    Pool *p60;
    void *p64;
    float f68;
    float f6C;
    u16 h70[16];
} KeThWork;

extern double D_005743E8;
extern double D_005743F0;

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void pppKeTh(u8 *base, KeThEv *ev, ScriptCtx *ctx)
{
    u8 mat[0x40];
    Vec4 dir;
    Vec4 pos;
    KeThCpUpdateArg upd;
    KeThWork *w = SLOT_WORK(KeThWork, base, ctx, 0);
    KeThSub *sub = &w->sub;
    Vec4 *v_in = SLOT_WORK(Vec4, base, ctx, 2);

    if (D_006A3BC4 != 0) {
        return;
    }
    func_002DD0C0(mat, base + 0x10);
    *(u_long128 *)(mat + 0x30) = 0;
    *(float *)(mat + 0x3C) = 1.0f;
    func_002DCE08(&dir, mat, v_in);
    func_002DCEC8(&dir, &dir);
    func_002DD0B0(&pos, (Vec4 *)(base + 0x40));
    if (*(s32 *)(base + 0xC) == ev->w00) {
        if (*(s32 *)(base + 0xC) == 0) {
            Pool *pool = SLOT_WORK(Pool, base, ctx, 1);
            void *src = (ev->w04 != 0xFFFFFFFFU) ? (void *)(ppvMng->p3C[ev->w04].base + (ev->w08 + 0xA0)) : (void *)D_006EA450;
            if (w->p64 == D_006EA450) {
                return;
            }
            w->p64 = src;
            w->p60 = pool;
            if (ev->b5A == 0) {
                w->cp.flags |= 8;
            }
            if (ev->b59 != 0) {
                w->cp.flags |= 4;
            }
            if (ev->b5C != 0) {
                w->cp.flags |= 0x10;
            }
            if (ev->b5B != 0) {
                w->cp.flags |= 0x20;
            }
            func_00282128(&w->cp, w->p60, &pos, &dir);
        }
        w->h70[0] += ev->h10[0];
        w->h70[1] += ev->h10[1];
        w->h70[2] += ev->h10[2];
        w->h70[3] += ev->h10[3];
        w->h70[4] += ev->h10[4];
        w->h70[5] += ev->h10[5];
        w->h70[6] += ev->h10[6];
        w->h70[7] += ev->h10[7];
        w->h70[8] += ev->h10[8];
        w->h70[9] += ev->h10[9];
        w->h70[10] += ev->h10[10];
        w->h70[11] += ev->h10[11];
        w->h70[12] += ev->h10[12];
        w->h70[13] += ev->h10[13];
        w->h70[14] += ev->h10[14];
        w->h70[15] += ev->h10[15];
        w->f68 = ev->f30;
        w->f6C += ev->f4C;
        sub->b42 = w->p60->size - 1;
        sub->f0C += ev->f34;
        sub->f30 = ev->f3C;
        sub->f38 = ev->f40;
        sub->f3C = ev->f44;
        sub->f24 += ev->f48;
        sub->f2C += ev->f50;
        {
            register double x __asm__("$2") = (double)(s32)ev->h54;
            register double d __asm__("$5");
            __asm__ volatile(".set noat\nlui $1, %hi(D_005743E8)\n.set at");
            __asm__ volatile(".set noat\nld %0, %%lo(D_005743E8)($1)\n.set at" : "=r"(d));
            x = func_002EBC70(x, d);
            __asm__ volatile(".set noat\nlui $1, %hi(D_005743F0)\n.set at");
            __asm__ volatile(".set noat\nld %0, %%lo(D_005743F0)($1)\n.set at" : "=r"(d));
            sub->f28 = func_002EC440(func_002EBC70(x, d));
        }
        sub->b40 = ev->b56;
        sub->b41 = ev->b57;
        sub->f1C = -(sub->f0C - sub->f0C * ev->f38) / (float)sub->b42;
    }
    sub->f20 = w->f68 / (float)sub->b42;
    sub->f34 = w->f6C / sub->f20;
    sub->b00[0] = w->h70[0] >> 7;
    sub->b00[1] = w->h70[1] >> 7;
    sub->b00[2] = w->h70[2] >> 7;
    sub->b00[3] = w->h70[3] >> 7;
    sub->b00[4] = w->h70[4] >> 7;
    sub->b00[5] = w->h70[5] >> 7;
    sub->b00[6] = w->h70[6] >> 7;
    sub->b00[7] = w->h70[7] >> 7;
    sub->b10[0] = w->h70[8] >> 7;
    sub->b10[1] = w->h70[9] >> 7;
    sub->b10[2] = w->h70[10] >> 7;
    sub->b10[3] = w->h70[11] >> 7;
    sub->b10[4] = w->h70[12] >> 7;
    sub->b10[5] = w->h70[13] >> 7;
    sub->b10[6] = w->h70[14] >> 7;
    sub->b10[7] = w->h70[15] >> 7;
    upd.sub = sub;
    upd.pos = &pos;
    upd.dir = &dir;
    upd.pool = w->p60;
    upd.texData = w->p64;
    upd.cp = &w->cp;
    KeThCp_Update(&upd);
}

extern u8 D_006A3AB0[];

void func_002839F8(char *base, u8 *ev, ScriptCtx *ctx)
{
    KeThCp *cp = SLOT_WORK(KeThCp, base, ctx, 0);
    float col[4];
    float sc[4];
    u64 a5;
    u64 a6;
    float inv = 1.0f / 4096.0f;

    sc[0] = ((float *)ppvMng->m60)[0];
    sc[1] = ((float *)ppvMng->m60)[1] * (13.0f / 12.0f);
    switch (ev[0x58]) {
    case 0:
        a5 = 0x48;
        a6 = 0x51801;
        break;
    case 1:
        a5 = 0x42;
        a6 = 0x51801;
        break;
    default:
        a5 = (0x80ULL << 32) | 0xA8;
        a6 = 0x70000;
        break;
    }
    col[0] = ppvMng->scale[0] * inv;
    col[1] = ppvMng->scale[1] * inv;
    col[2] = ppvMng->scale[2] * inv;
    col[3] = ppvMng->scale[3] * inv;
    func_00282358(cp, D_006A3AB0, sc, (u8 *)cp + 0x10, &D_006A3BCC, a5, a6, col);
}

void func_00283B00(char *base, ScriptCtx *ctx)
{
    V6Wk *w = SLOT_WORK(V6Wk, base, ctx, 0);
    V6Sub *s = &w->s;

    func_00282478(&w->p);
    w->d70 = 0;
    w->d78 = 0;
    w->d80 = 0;
    w->d88 = 0;
    w->w6C = 0;
    s->wC = 0;
    s->w24 = 0;
    s->w2C = 0;
}

void func_00283B60(char *base, ScriptCtx *ctx)
{
    V6Wk *w = SLOT_WORK(V6Wk, base, ctx, 0);
    V6Sub *s = &w->s;

    w->d70 = 0;
    w->d78 = 0;
    w->d80 = 0;
    w->d88 = 0;
    w->w6C = 0;
    s->wC = 0;
    s->w24 = 0;
    s->w2C = 0;
}

void func_00283B98(void) {
}

typedef struct Ke3BA0Key {
    int owner;
    float f4;
    float f8;
    float fC;
    u32 idx;
    int ofs;
} Ke3BA0Key;

typedef struct Ke3BA0Work {
    u8 pad0[0x10];
    float f10;
    float f14;
    float f18;
    void *src;
} Ke3BA0Work;

void func_00283BA0(ScriptWork *base, Ke3BA0Key *k, ScriptCtx *ctx)
{
    Ke3BA0Work *w = SLOT_WORK(Ke3BA0Work, base, ctx, 0);

    if (base->owner == k->owner) {
        w->f10 = k->f8;
        w->f18 = k->f4;
        w->f14 = k->fC;
        w->src = (k->idx != 0xFFFFFFFF) ? (void *)(ppvMng->p3C[k->idx].base + (k->ofs + 0xA0)) : (void *)D_006EA450;
        if (w->src == D_006EA450) {
            w->src = 0;
        }
    }
    if (D_006A3BC4 == 0) {
        func_00282798(w, (char *)base + 0x40);
    }
}

void func_00283C50(char *base, ScriptCtx *ctx) {
    WkwCw1C *w = SLOT_WORK(WkwCw1C, base, ctx, 0);

    w->w1C = 0;
    w->wC = 0;
}

void func_00283C70(char *base, ScriptCtx *ctx)
{
    WkfCw1C *w = SLOT_WORK(WkfCw1C, base, ctx, 0);

    w->fC = 1.0f;
    w->w1C = 0;
}

void func_00283C98(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 3);
}

void func_00283CB8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 8);
}

void func_00283CD8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 8);
}

void func_00283CF8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 128, 8);
}

void func_00283D18(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 16);
}

void func_00283D38(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 16);
}

void func_00283D58(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 64, 16);
}

void func_00283D78(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 24);
}

void func_00283D98(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 24);
}

void func_00283DB8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 32);
}

void func_00283DD8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 32);
}

void func_00283DF8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 32, 32);
}

void func_00283E18(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 40);
}

void func_00283E38(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 40);
}

void func_00283E58(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 48);
}

void func_00283E78(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 48);
}

void func_00283E98(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 64);
}

void func_00283EB8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 64);
}

void func_00283ED8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 16, 64);
}

void func_00283EF8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 128);
}

void func_00283F18(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 128);
}

void func_00283F38(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 128);
}

void func_00283F58(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 1, 255);
}

void func_00283F78(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 4, 255);
}

void func_00283F98(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 16);
}

void func_00283FB8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 16, 16);
}

void func_00283FD8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 24, 16);
}

void func_00283FF8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 24);
}

void func_00284018(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 16, 24);
}

void func_00284038(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 32);
}

void func_00284058(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 16, 32);
}

void func_00284078(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 24, 32);
}

void func_00284098(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 40);
}

void func_002840B8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 16, 40);
}

void func_002840D8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 48);
}

void func_002840F8(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 16, 48);
}

void func_00284118(char *base, ScriptCtx *ctx) {
    func_00282060(SLOT_WORK(Pool, base, ctx, 0), 8, 64);
}

void func_00284138(T6TransformFrame *frame, KeTh4138Ev *ev, ScriptCtx *ctx)
{
    u8 *flag = SLOT_WORK(u8, frame, ctx, 1);
    KeThBP *o;

    if (frame->idC == ev->frameId) {
        if (ev->enable != 0) {
            *flag |= 2;
        } else {
            *flag &= ~2;
        }
    }
    if (D_006A3BC4 != 0) {
        return;
    }
    if (ev->memIdx == 0xFFFFFFFFU) {
        return;
    }
    o = *SLOT_WORK(KeThBP *, frame, ctx, 0);
    if (*flag & 2) {
        while (o != 0) {
            if (o->flags & 0x800) {
                T6_MemEnt *e = &ppvMng->p3C[ev->memIdx];
                T6_Mem *m;
                if (e != 0) {
                    m = func_00267320(ppvMng, e);
                    if (m == 0) {
                        return;
                    }
                    m->user = (ScriptWork *)frame;
                } else {
                    m = 0;
                }
                func_00282798((u8 *)m + (ev->memOfs + 0xA0), (u8 *)o + (o->tailIdx * 0x30 + 0x40));
            }
            o = o->next;
        }
    } else {
        while (o != 0) {
            if ((*(u64 *)&o->activeTail & 0x0840000000000000ULL) == 0x0800000000000000ULL) { /* DEBT(TYPE): 64-bit mask on activeTail..flags (bits 0x0840 of flags) */
                T6_MemEnt *e = &ppvMng->p3C[ev->memIdx];
                T6_Mem *m;
                if (e != 0) {
                    m = func_00267320(ppvMng, e);
                    if (m == 0) {
                        return;
                    }
                    m->user = (ScriptWork *)frame;
                } else {
                    m = 0;
                }
                func_00282798((u8 *)m + (ev->memOfs + 0xA0), (u8 *)o + (o->tailIdx * 0x30 + 0x40));
            }
            o = o->next;
        }
    }
}

void func_00284310(char *base, ScriptCtx *ctx) {
    Wkb0b1b2b3 *w = SLOT_WORK(Wkb0b1b2b3, base, ctx, 1);

    w->b0 = 0;
}

void func_00284328(T6TransformFrame *frame, T6AttributeDelta *delta, T6TransformInput *input)
{
    T6AttributeValues *values;
    T6AttributeOutput *output;
    T6AttributeVectors *vectors;
    int *offsets;

    if (D_006A3BC4 != 0)
        return;
    offsets = input->offsets;
    /* DEBT(CAST): payload offsets select these typed attribute blocks. */
    output = (T6AttributeOutput *)(frame->payload + offsets[1]);
    vectors = &output->vectors;
    values = (T6AttributeValues *)(frame->payload + offsets[0]);
    if (frame->idC == delta->id)
    {
        output->enabled = (u8) delta->enabled;
        values->channels[0] = (u16) (values->channels[0] + delta->channels[0]);
        values->channels[1] = (u16) (values->channels[1] + delta->channels[1]);
        values->values[2] = (float) (values->values[2] + delta->values[2]);
        values->channels[2] = (u16) (values->channels[2] + delta->channels[2]);
        values->values[0] = (float) (values->values[0] + delta->values[0]);
        /* DEBT(ORDER): this independent float update precedes channel 3. */
        values->values[1] = (float) (values->values[1] + delta->values[1]);
        values->channels[3] = (u16) (values->channels[3] + delta->channels[3]);
        values->channels[4] = (u16) (values->channels[4] + delta->channels[4]);
        values->channels[5] = (u16) (values->channels[5] + delta->channels[5]);
        values->values[3] = (float) (values->values[3] + delta->values[3]);
        values->channels[6] = (u16) (values->channels[6] + delta->channels[6]);
        values->channels[7] = (u16) (values->channels[7] + delta->channels[7]);
        values->channels[8] = (u16) (values->channels[8] + delta->channels[8]);
        values->channels[9] = (u16) (values->channels[9] + delta->channels[9]);
        values->channels[10] = (u16) (values->channels[10] + delta->channels[10]);
        values->channels[11] = (u16) (values->channels[11] + delta->channels[11]);
        values->channels[12] = (u16) (values->channels[12] + delta->channels[12]);
        values->channels[13] = (u16) (values->channels[13] + delta->channels[13]);
        values->channels[14] = (u16) (values->channels[14] + delta->channels[14]);
        values->channels[15] = (u16) (values->channels[15] + delta->channels[15]);
        if (frame->idC == 0)
            return;
    }

    output->channels[0] = (u16) (output->channels[0] + values->channels[0]);
    output->channels[1] = (u16) (output->channels[1] + values->channels[1]);
    output->value6C = (float) (output->value6C + values->values[2]);
    output->channels[2] = (u16) (output->channels[2] + values->channels[2]);
    output->channels[3] = (u16) (output->channels[3] + values->channels[3]);
    vectors->value0C = (float) (vectors->value0C + values->values[0]);
    output->channels[4] = (u16) (output->channels[4] + values->channels[4]);
    output->channels[5] = (u16) (output->channels[5] + values->channels[5]);
    vectors->value24 = (float) (vectors->value24 + values->values[1]);
    output->channels[6] = (u16) (output->channels[6] + values->channels[6]);
    vectors->value2C = (float) (vectors->value2C + values->values[3]);
    output->channels[7] = (u16) (output->channels[7] + values->channels[7]);
    output->channels[8] = (u16) (output->channels[8] + values->channels[8]);
    output->channels[9] = (u16) (output->channels[9] + values->channels[9]);
    output->channels[10] = (u16) (output->channels[10] + values->channels[10]);
    output->channels[11] = (u16) (output->channels[11] + values->channels[11]);
    output->channels[12] = (u16) (output->channels[12] + values->channels[12]);
    output->channels[13] = (u16) (output->channels[13] + values->channels[13]);
    output->channels[14] = (u16) (output->channels[14] + values->channels[14]);
    output->channels[15] = (u16) (output->channels[15] + values->channels[15]);
}

void func_00284600(char *base, ScriptCtx *ctx) {
    Wkq0q8q10q18w20w24w28w2C *w = SLOT_WORK(Wkq0q8q10q18w20w24w28w2C, base, ctx, 0);

    w->w28 = 0;
    w->w20 = 0;
    w->w24 = 0;
    w->w2C = 0;
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
}

typedef struct Ke4638Ev {
    s32 w00;
    s16 h04;
    s16 h06;
    u8 b08;
    u8 b09;
    u8 b0A;
    u8 pad0B;
    u32 w0C;
    s32 w10;
    u32 w14;
    s32 w18;
} Ke4638Ev;

typedef struct Ke4638Ent {
    s16 h00;
    s16 h02;
    u16 *p04;
} Ke4638Ent;

typedef struct Ke4638Tbl20 {
    u8 pad00[0x14];
    void *p14;
    u8 pad18[0x8];
} Ke4638Tbl20;

typedef struct Ke4638Res {
    u8 pad00[0x20];
    Ke4638Tbl20 *tbl20;
    u8 pad24[0x4];
    Ke4638Ent *tbl28;
} Ke4638Res;

void func_00284638(u8 *base, Ke4638Ev *ev, ScriptCtx *ctx)
{
    u8 mat[0x40];
    Vec4 v;
    u16 *wk;
    u8 *ptrA;
    u32 mode;
    void *base10;
    Ke4638Res *res;
    Ke4638Ent *entA;
    Ke4638Ent *entB;
    u8 *ptrB;
    s32 r;
    s32 idx;
    s32 cnt;

    if (D_006A3BC4 != 0) {
        return;
    }
    r = func_00282628();
    if (ev->b09 == 0xFF) {
        return;
    }
    if ((r >> 8) & ev->b09) {
        return;
    }
    if (ev->w0C == 0xFFFFFFFFU || ev->w14 == 0xFFFFFFFFU) {
        return;
    }
    res = (Ke4638Res *)D_006A3924;
    entA = (Ke4638Ent *)((s32)(ev->h06 << 3) + (s32)res->tbl28);
    wk = SLOT_WORK(u16, base, ctx, 0);
    ptrA = (u8 *)res->tbl20[entA->h00].p14;
    entB = &res->tbl28[ev->h04];
    ptrB = *(u8 **)(base + 0x90);
    if (entB->h02 != entA->h02) {
        return;
    }
    if (ptrB == 0) {
        ptrB = (u8 *)res->tbl20[entB->h00].p14;
    }
    base10 = base + 0x10;
    mode = ev->b0A;
    v.w = 1.0f;
    func_002DD0C0(mat, base10);
    if (mode != 0) {
        idx = r % entB->h02;
    } else {
        idx = *wk;
    }
    cnt = ev->b08;
    for (; cnt > 0; cnt--) {
        T6_MemEnt *e = &ppvMng->p3C[ev->w0C];
        u16 vi = entB->p04[idx];
        T6_Mem *m;
        void *dst1;

        if (e == 0) {
            m = 0;
        } else {
            m = func_00267320(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = (ScriptWork *)base;
        }
        {
            s32 off = vi * 6;
            void *dst0 = (u8 *)m + (ev->w10 + 0xA0);
            s16 *vp = (s16 *)(ptrB + off);
            dst1 = (u8 *)m + (ev->w18 + 0xA0);
            v.x = vp[0];
            v.y = vp[1];
            v.z = vp[2];
            func_002DCE08(dst0, base10, &v);
            vp = (s16 *)(ptrA + off);
            v.x = vp[0];
            v.y = vp[1];
            v.z = vp[2];
        }
        func_002DCE08(&v, mat, &v);
        func_00282810((s32)dst1, (s32)&v, (s32)(base + 0x40));
        if (mode != 0) {
            idx = func_00282628() % entB->h02;
        } else {
            idx++;
            if (idx >= entB->h02) {
                idx = 0;
            }
        }
    }
    *wk = idx;
}

void func_00284920(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = 0;
}

void func_00284938(char *base, void *p, void *entry, int *out)
{
    T6_EvA *ev = p;
    s16 *pos = entry;
    T6_Mem **mp = (T6_Mem **)out; /* DEBT(CAST): EvFrameCb declares the out slot as int * */
    T6_MemEnt *e = &ppvMng->p3C[ev->idx];
    T6_Mem *m;
    char *dir;
    char *at;
    Vec4 v;

    if (e == 0) {
        *mp = 0;
    } else {
        m = func_00267320(ppvMng, e);
        *mp = m;
        if (m == 0) {
            return;
        }
        m->user = (ScriptWork *)base;
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    at = (char *)*mp + (ev->ofs14 + 0xA0);
    dir = (char *)*mp + (ev->ofs1C + 0xA0);
    func_002DCE08(&v, base + 0x10, &v);
    func_00282798(at, &v);
    func_002DD038(&v, &v, (Vec4 *)(base + 0x40)); /* DEBT(CAST): position inside the script memory header */
    func_002DCEC8(&v, &v);
    func_002DD068(&v, &v, ev->f8);
    func_00282798(dir, &v);
}

int func_00284A60(char *base, EvMsgA *ev, ScriptCtx *ctx) {
    if (D_006A3BC4 == 0) {
        if (ev->bD != 0xFF) {
            if (!((func_00282628() >> 8) & ev->bD)) {
                if (ev->w10 != 0xFFFFFFFF && ev->w18 != 0xFFFFFFFF) {
                    return func_0027F180(base, ev, func_00284938, &SLOT_WORK(Wkh0h2, base, ctx, 0)->h0, ev->h4, ev->bE, ev->bC);
                }
            }
        }
    }
}

void func_00284B20(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = 0;
}

typedef struct KeEvB {
    u8 pad0[0xC];
    int idx;
    int ofs10;
    u8 pad14[4];
    int ofs18;
} KeEvB;

void func_00284B38(char *base, void *p, void *entry, int *out)
{
    KeEvB *ev = p;
    s16 *pos = entry;
    T6_Mem **mp = (T6_Mem **)out;
    T6_MemEnt *e = &ppvMng->p3C[ev->idx];
    T6_Mem *m;
    char *dir;
    char *at;
    Vec4 v;

    if (e == 0) {
        *mp = 0;
    } else {
        m = func_00267320(ppvMng, e);
        *mp = m;
        if (m == 0) {
            return;
        }
        m->user = (ScriptWork *)base;
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    at = (char *)*mp + (ev->ofs10 + 0xA0);
    dir = (char *)*mp + (ev->ofs18 + 0xA0);
    func_002DCE08(&v, base + 0x10, &v);
    func_00282798(at, &v);
    func_002DD038(&v, &v, (Vec4 *)(base + 0x40));
    func_002DCEC8(&v, &v);
    func_00282798(dir, &v);
}

int func_00284C50(char *base, EvMsgB *ev, ScriptCtx *ctx) {
    if (D_006A3BC4 == 0) {
        if (ev->b7 != 0xFF) {
            if (!((func_00282628() >> 8) & ev->b7)) {
                if (ev->wC != 0xFFFFFFFF && ev->w14 != 0xFFFFFFFF) {
                    return func_0027F180(base, ev, func_00284B38, &SLOT_WORK(Wkh0h2, base, ctx, 0)->h0, ev->h4, ev->b8, ev->b6);
                }
            }
        }
    }
}

void func_00284D10(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = 0;
}

typedef struct KeEvC {
    u8 pad0[8];
    float f8;
    u8 padC[4];
    int idx;
    int ofs14;
    u8 pad18[4];
    int ofs1C;
    u8 pad20[4];
    int ofs24;
} KeEvC;

void func_00284D28(char *base, void *p, void *entry, int *out)
{
    KeEvC *ev = p;
    s16 *pos = entry;
    T6_Mem **mp = (T6_Mem **)out;
    T6_MemEnt *e = &ppvMng->p3C[ev->idx];
    T6_Mem *m;
    char *dir;
    char *at;
    char *norm;
    Vec4 v;

    if (e == 0) {
        *mp = 0;
    } else {
        m = func_00267320(ppvMng, e);
        *mp = m;
        if (m == 0) {
            return;
        }
        m->user = (ScriptWork *)base;
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    at = (char *)*mp + (ev->ofs14 + 0xA0);
    dir = (char *)*mp + (ev->ofs1C + 0xA0);
    norm = (char *)*mp + (ev->ofs24 + 0xA0);
    func_002DCE08(&v, base + 0x10, &v);
    func_00282798(at, &v);
    func_002DD038(&v, &v, (Vec4 *)(base + 0x40));
    func_002DCEC8(&v, &v);
    func_00282798(norm, &v);
    func_002DD068(&v, &v, ev->f8);
    func_00282798(dir, &v);
}

typedef struct Ke4E70Ev {
    s32 w00;
    s16 h04;
    s16 pad06;
    float f08;
    u8 b0C;
    u8 b0D;
    u8 b0E;
    u8 pad0F;
    u32 w10;
    s32 w14;
    u32 w18;
    s32 w1C;
    u32 w20;
    s32 w24;
} Ke4E70Ev;

void func_00284E70(u8 *base, Ke4E70Ev *ev, ScriptCtx *ctx)
{
    Vec4 v;
    u16 *wk;
    u32 mode;
    Ke4638Res *res;
    Ke4638Ent *ent;
    void *ptr;
    s32 r;
    s32 idx;
    s32 cnt;

    if (D_006A3BC4 == 0) {
        if (ev->b0D != 0xFF) {
            if (!((func_00282628() >> 8) & ev->b0D)) {
                if (ev->w10 == 0xFFFFFFFFU || ev->w18 == 0xFFFFFFFFU || ev->w20 == 0xFFFFFFFFU) {
                    return;
                }
                if (func_0027F180((char *)base, ev, func_00284D28, &SLOT_WORK(Wkh0h2, base, ctx, 0)->h0, ev->h04, ev->b0E, ev->b0C) == 0) {
                    return;
                }
            }
        }
        if (D_006A3BC4 != 0) {
            return;
        }
        r = func_00282628();
        if (ev->b0D == 0xFF) {
            return;
        }
        if ((r >> 8) & ev->b0D) {
            return;
        }
        if (ev->w10 == 0xFFFFFFFFU || ev->w18 == 0xFFFFFFFFU || ev->w20 == 0xFFFFFFFFU) {
            return;
        }
        res = (Ke4638Res *)D_006A3924;
        wk = SLOT_WORK(u16, base, ctx, 0);
        ent = &res->tbl28[ev->h04];
        ptr = *(void **)(base + 0x90);
        if (ptr == 0) {
            ptr = res->tbl20[ent->h00].p14;
        }
        mode = ev->b0E;
        if (mode != 0) {
            idx = r % ent->h02;
        } else {
            idx = *wk;
        }
        cnt = ev->b0C;
        for (; cnt > 0; cnt--) {
            T6_MemEnt *e = &ppvMng->p3C[ev->w10];
            T6_Mem *m;
            u16 vi;
            s16 *vp;
            void *at;
            void *dir;
            void *norm;

            if (e == 0) {
                m = 0;
            } else {
                m = func_00267320(ppvMng, e);
                if (m == 0) {
                    return;
                }
                m->user = (ScriptWork *)base;
            }
            vi = ent->p04[idx];
            at = (u8 *)m + (ev->w14 + 0xA0);
            dir = (u8 *)m + (ev->w1C + 0xA0);
            norm = (u8 *)m + (ev->w24 + 0xA0);
            vp = (s16 *)((u8 *)ptr + vi * 6);
            v.x = vp[0];
            v.y = vp[1];
            v.z = vp[2];
            v.w = 1.0f;
            func_002DCE08(&v, base + 0x10, &v);
            func_00282798(at, &v);
            func_002DD038(&v, &v, (Vec4 *)(base + 0x40));
            func_002DCEC8(&v, &v);
            func_00282798(norm, &v);
            func_002DD068(&v, &v, ev->f08);
            func_00282798(dir, &v);
            if (mode != 0) {
                idx = func_00282628() % ent->h02;
            } else {
                idx++;
                if (idx >= ent->h02) {
                    idx = 0;
                }
            }
        }
        *wk = idx;
    }
}

void func_002851C0(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = 0;
}

void func_002851D8(char *base, void *p, void *entry, int *out)
{
    T6_EvA *ev = p;
    s16 *pos = entry;
    T6_Mem **mp = (T6_Mem **)out; /* DEBT(CAST): EvFrameCb declares the out slot as int * */
    T6_MemEnt *e = &ppvMng->p3C[ev->idx];
    T6_Mem *m;
    char *dir;
    char *at;
    Vec4 v;

    if (e == 0) {
        *mp = 0;
    } else {
        m = func_00267320(ppvMng, e);
        *mp = m;
        if (m == 0) {
            return;
        }
        m->user = (ScriptWork *)base;
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    at = (char *)*mp + (ev->ofs14 + 0xA0);
    dir = (char *)*mp + (ev->ofs1C + 0xA0);
    func_002DCE08(&v, base + 0x10, &v);
    func_00282798(at, &v);
    func_002DD038(&v, &v, (Vec4 *)(base + 0x40)); /* DEBT(CAST): position inside the script memory header */
    func_002DCEC8(&v, &v);
    func_002DD068(&v, &v, ev->f8);
    func_00282798(dir, &v);
}

void func_00285300(char *base, EvMsgA *ev, ScriptCtx *ctx) {
    Wkh0b2 *w;
    int cnt;

    if (D_006A3BC4 == 0) {
        cnt = ev->bD;
        if (cnt != 0) {
            w = SLOT_WORK(Wkh0b2, base, ctx, 0);
            if (w->b2 != 0) {
                w->b2--;
            } else {
                w->b2 = cnt;
                if (ev->w10 != 0xFFFFFFFF && ev->w18 != 0xFFFFFFFF) {
                    if (func_0027F180(base, ev, func_002851D8, &w->h0, ev->h4, ev->bE, ev->bC)) {
                        w->b2--;
                    }
                }
            }
        }
    }
}

void func_002853A0(char *base, ScriptCtx *ctx) {
    Wkh0b2 *w = SLOT_WORK(Wkh0b2, base, ctx, 0);

    w->h0 = 0;
    w->b2 = 0;
}

int func_002853C0(float *v, float *out)
{
    float x = v[0];
    float y = v[1];
    float a;
    double t;

    a = x * y; /* DEBT(FAKE): the product shares the result variable (register steering) */
    if (a > 0.0f) {
        a = -3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
        t = func_002E76D0(func_002ED038(y / x));
        a = func_002EC440(func_002EBBB0(func_002ED038(a), t));
    } else if (a < 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
        t = func_002E76D0(func_002ED038(x / y));
        a = func_002EC440(func_002EBC08(func_002ED038(a), t));
    } else if (x != 0.0f) {
        a = 3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
    } else if (y != 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
    } else {
        return 0;
    }
    *out = a;
    return 1;
}

extern double D_005743F8;
extern double D_00574400;
double func_002EBF18(double a, double b);
int func_002EC2A0(double a);

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void func_00285540(char *base, void *p, void *entry, int *out)
{
    KeEvB *ev = p;
    s16 *pos = entry;
    T6_Mem **mp = (T6_Mem **)out;
    T6_MemEnt *e = &ppvMng->p3C[ev->idx];
    T6_Mem *m;
    int *rot;
    char *at;
    Vec4 v;
    float ang;
    float vx;
    float vy;

    if (e == 0) {
        *mp = 0;
    } else {
        m = func_00267320(ppvMng, e);
        *mp = m;
        if (m == 0) {
            return;
        }
        m->user = (ScriptWork *)base;
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 1.0f;
    at = (char *)*mp + (ev->ofs10 + 0xA0);
    func_00282798(at, &v);
    vy = v.y;
    rot = (int *)((char *)*mp + (ev->ofs18 + 0xA0));
    vx = v.x;
    v.y = vx;
    v.x = -vy;
    if (func_002853C0((float *)&v, &ang) != 0) {
        register double x __asm__("$2") = func_002ED038(ang * 32768.0f);
        register double d __asm__("$5");
        __asm__ volatile(".set noat; lui $1, %%hi(D_005743F8); ld %0, %%lo(D_005743F8)($1); .set at" : "=r"(d));
        rot[2] = func_002EC2A0(func_002EBF18(x, d));
    }
    v.x = func_00282A58(vy * vy + vx * vx);
    v.y = -v.z;
    if (func_002853C0((float *)&v, &ang) != 0) {
        register double x __asm__("$2") = func_002ED038(ang * 32768.0f);
        register double d __asm__("$5");
        __asm__ volatile(".set noat; lui $1, %%hi(D_00574400); ld %0, %%lo(D_00574400)($1); .set at" : "=r"(d));
        rot[0] = func_002EC2A0(func_002EBF18(x, d));
    }
    rot[1] = 0;
}
