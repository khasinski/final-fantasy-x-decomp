#ifndef FFX_KE_VU0_H
#define FFX_KE_VU0_H

/* VU0 helpers of keTrail.c: the ribbon of KeThBP_MkGifPk, the haze sprite and the KeVu0* vector functions, with the
 * structures that they read and write. */

#include "vu0.h"
#include "ffx/haze.h"
#include "ffx/particle_vector.h"

/* ---- ribbon (KeThBP_MkGifPk) ---- */

/* Field names are inferred from KeThBP_Update and the ribbon code below. */
typedef struct KeThPath {
    float pos[3];
    float untilOutside;         /* 0x0C: 0 = the point is passed inside reachRadius, else outside of it */
    float pullRadius;           /* 0x10: the point pulls harder from here on */
    float pullWeight;           /* 0x14: added to KeThCfg.baseWeight at reachRadius */
    float reachRadius;          /* 0x18 */
    struct KeThPath *next;      /* 0x1C */
} KeThPath;

typedef struct KeThCfg {
    u8 colors[8];               /* centre line, inner edges */
    u8 pad08[4];
    float width;                /* 0x0C */
    u8 colorSteps[8];           /* 0x10: signed change of the colours per point */
    u8 pad18[4];
    float widthStep;            /* 0x1C */
    float stepLength;           /* 0x20 */
    float lerp;                 /* 0x24 */
    float wobbleAngle;          /* 0x28 */
    float baseWeight;           /* 0x2C */
    float inner;                /* 0x30: distance of the inner edge from the centre line, 1 = the outer edge */
    float speed;                /* 0x34 */
    float narrow;               /* 0x38: how much KeThVtx.thinning takes from the width */
    float jitter;               /* 0x3C: change of the thinning */
    u8 depthMax;                /* 0x40 */
    u8 branchMask;              /* 0x41: a branch starts if these random bits are 0; 255 = never */
    u8 limit;                   /* 0x42 */
    u8 pad43;
} KeThCfg;

struct KeThVtx {
    float pos[3];
    float w;                    /* 0x0C */
    u8 pad10[8];
    KeThBP *chain;              /* 0x18 */
    float thinning;             /* 0x1C: 0..1 */
    Vec4 dir;                   /* 0x20 */
};

typedef struct KeThLink {
    KeThBP *next;
    KeThBP **pprev;
} KeThLink;

/* KeThBP.flags */
enum {
    KE_TH_STOPPED = 2,          /* the head does not move; nothing sets it here */
    KE_TH_FULL = 4,             /* the trail has its full length and the tail follows the head */
    KE_TH_DETACHED = 8,         /* the vertex of the parent is gone */
    KE_TH_FINISHED = 0x10,      /* give the entry back to the pool */
    KE_TH_RETRACT = 0x20,       /* the tail moves on */
    KE_TH_END_SEEN = 0x40,      /* KE_TH_END was already set in the last frame */
    KE_TH_RETRACT_AT_END = 0x80,
    KE_TH_ROOT = 0x100,
    KE_TH_FOLLOW = 0x200,       /* the first vertex stays at the source */
    KE_TH_NORMALIZE = 0x400,
    KE_TH_END = 0x800,          /* past the last point of the path */
    KE_TH_REVERSED = 0x1000,    /* drawn from the other end */
    KE_TH_PULLED = 0x2000       /* inside KeThPath.pullRadius */
};

/* Each pool entry has a 0x40-byte header followed by maxSegs vertices (0x30
 * bytes each) and a 0x10-byte DMA tail. The first list links all active
 * nodes. A second link attaches a child to a vertex of its parent. */
struct KeThBP {
    KeThBP *next;               /* 0x00 */
    KeThBP **pprev;             /* 0x04 */
    KeThLink link;              /* 0x08: chain on the parent vertex */
    KeThBP *self;               /* 0x10 */
    KeThPath *path;             /* 0x14 */
    float t;                    /* 0x18 */
    u16 pos;                    /* 0x1C */
    u8 depth;                   /* 0x1E */
    u8 pad1F;
    u16 qwc;                    /* 0x20 */
    u8 pad22;
    u8 dmaTagId;
    u32 pad24;
    u32 vifCmd;                 /* 0x28 */
    u32 pad2C;
    float age;                  /* 0x30: points that the tail has moved on */
    u16 headIdx;                /* 0x34 */
    u8 tailIdx;                 /* 0x36 */
    u8 maxSegs;                 /* 0x37 */
    u16 activeTail;             /* 0x38 */
    u16 pad3A;
    u16 activeHead;             /* 0x3C */
    u16 flags;                  /* 0x3E: KE_TH_* */
    KeThVtx v[1];               /* 0x40 */
} __attribute__((aligned(16)));

/* One GS packet qword as two doublewords (data, register) or four words */
typedef union KeQw {
    u64 d[2];
    u32 w[4];
} KeQw;

/* Strip state shared by KeThBP_MkGifPk and its stages (0x40 bytes of scratch from op_spr_alloc) */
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

VU0_CHECK_OFFSET(KeThCfg, colorSteps, 0x10);
VU0_CHECK_OFFSET(KeThCfg, widthStep, 0x1C);
VU0_CHECK_OFFSET(KeThCfg, inner, 0x30);
VU0_CHECK_OFFSET(KeThCfg, narrow, 0x38);
VU0_CHECK_OFFSET(KeThVtx, thinning, 0x1C);
VU0_CHECK_OFFSET(KeThBP, age, 0x30);
VU0_CHECK_OFFSET(KeStrip, cur, 4);
VU0_CHECK_OFFSET(KeStrip, stride, 0x14);
VU0_CHECK_OFFSET(KeStrip, left, 0x1C);
VU0_CHECK_OFFSET(KeStrip, clip, 0x38);

/* A ribbon is five vertices wide: the outer edge with alpha 0, an inner edge, the centre line, and the same two on the other
 * side. The stages below share the VU0 registers (a KeRibbon in the C version):
 *   KE_STRIP_SETUP(cam, cfg, size, tint, tags)  cam = 4x4 screen matrix, cfg = KeThCfg with the colours and their change per
 *                                           point, size = factors for x and y of the width, tint = four colour factors
 *   KE_STRIP_AGE_COLORS(bp)                 start colours and width as they are bp->age points further on
 *   KE_STRIP_LOAD_FIRST(p), _SECOND(p)      the first two points of the ribbon
 *   KE_STRIP_START(s, tags)                 the pointed start: 6 vertices, 0xD0 bytes at s->pkt. Projects the first two points and the
 *                                           one at s->cur, and moves both pointers on
 *   KE_STRIP_BODY(s, tags)                  one segment of 10 vertices, 0x150 bytes, for each of the s->left points at s->cur
 *   KE_STRIP_END(s, tags)                   the pointed end: 6 vertices. The caller moves s->pkt
 * tags[1] is the GIF tag of a segment, tags[2] that of both ends. A vertex is a colour and a position (GS packed mode); ADC, the bit
 * that stops drawing, is set while one of the last points is off the screen (s->clip holds four flag bits per point). */
#if VU0_ASM
#define KE_STRIP_SETUP(cam, col, scl, tex, tags) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "lqc2     $vf2, 0x10(%0)\n" \
                     "lqc2     $vf3, 0x20(%0)\n" \
                     "lqc2     $vf4, 0x30(%0)\n" \
                     "vsubw.w  $vf26, $vf0, $vf0w\n" \
                     "vsubw.y  $vf16, $vf0, $vf0w\n" \
                     "lui      $2, 0x437f\n" \
                     "qmtc2.ni $2, $vf31\n" \
                     "vaddx.z  $vf7, $vf0, $vf31x\n" \
                     "lui      $2, 0x4580\n" \
                     "qmtc2.ni $2, $vf31\n" \
                     "vaddx.xy $vf10, $vf0, $vf31x\n" \
                     "lui      $2, 0x8000\n" \
                     "qmtc2.ni $2, $vf31\n" \
                     "vaddx.w  $vf10, $vf26, $vf31x\n" \
                     "lqc2     $vf31, 0x0(%1)\n" \
                     "vaddw.x  $vf21, $vf0, $vf31w\n" \
                     "lw       $2, 0x0(%1)\n" \
                     "pextlb   $2, $0, $2\n" \
                     "pextlh   $2, $0, $2\n" \
                     "qmtc2.ni $2, $vf5\n" \
                     "vitof0.xyzw $vf5, $vf5\n" \
                     "lw       $2, 0x4(%1)\n" \
                     "pextlb   $2, $0, $2\n" \
                     "pextlh   $2, $0, $2\n" \
                     "qmtc2.ni $2, $vf6\n" \
                     "vitof0.xyzw $vf6, $vf6\n" \
                     "lqc2     $vf31, 0x10(%1)\n" \
                     "vaddw.w  $vf16, $vf26, $vf31w\n" \
                     "lw       $2, 0x10(%1)\n" \
                     "pextlb   $2, $2, $0\n" \
                     "pextlh   $2, $2, $0\n" \
                     "psraw    $2, $2, 24\n" \
                     "qmtc2.ni $2, $vf8\n" \
                     "vitof0.xyzw $vf8, $vf8\n" \
                     "lw       $2, 0x14(%1)\n" \
                     "pextlb   $2, $2, $0\n" \
                     "pextlh   $2, $2, $0\n" \
                     "psraw    $2, $2, 24\n" \
                     "qmtc2.ni $2, $vf9\n" \
                     "vitof0.xyzw $vf9, $vf9\n" \
                     "lqc2     $vf31, 0x30(%1)\n" \
                     "vaddx.w  $vf7, $vf26, $vf31x\n" \
                     "vaddz.z  $vf10, $vf0, $vf31z\n" \
                     "lw       $2, 0x0(%2)\n" \
                     "qmtc2.ni $2, $vf31\n" \
                     "vaddx.x  $vf7, $vf0, $vf31x\n" \
                     "lw       $2, 0x4(%2)\n" \
                     "qmtc2.ni $2, $vf31\n" \
                     "vaddx.y  $vf7, $vf0, $vf31x\n" \
                     "lqc2     $vf17, 0x0(%3)\n" \
                     "vminiw.xyzw $vf17, $vf17, $vf0w\n" \
                     "vmaxx.xyzw $vf17, $vf17, $vf0x" \
                     : \
                     : "r"(cam), "r"(col), "r"(scl), "r"(tex), "r"(tags) \
                     : "$2", "memory")
#define KE_STRIP_AGE_COLORS(bp) \
    __asm__ volatile("lqc2     $vf31, 0x30(%0)\n" \
                     "vmulx.xyzw $vf30, $vf8, $vf31x\n" \
                     "vadd.xyzw $vf30, $vf30, $vf5\n" \
                     "vminiz.xyzw $vf30, $vf30, $vf7z\n" \
                     "vmaxx.xyzw $vf5, $vf30, $vf0x\n" \
                     "vmulx.xyzw $vf30, $vf9, $vf31x\n" \
                     "vadd.xyzw $vf30, $vf30, $vf6\n" \
                     "vminiz.xyzw $vf30, $vf30, $vf7z\n" \
                     "vmaxx.xyzw $vf6, $vf30, $vf0x\n" \
                     "vmulx.w  $vf30, $vf16, $vf31x\n" \
                     "vaddw.x  $vf30, $vf21, $vf30w\n" \
                     "vmaxx.x  $vf21, $vf30, $vf0x" \
                     : \
                     : "r"(bp) \
                     : "memory")
/* No "memory" clobber: the blocks write no memory, and the original does not load s->cur again after them. */
#define KE_STRIP_LOAD_FIRST(cur) \
    __asm__ volatile("lqc2 $vf11, 0(%0)" : : "r"(cur))
#define KE_STRIP_LOAD_SECOND(cur) \
    __asm__ volatile("lqc2 $vf12, 0(%0)" : : "r"(cur))
/* DEBT(REG): clobbers beyond the text: $6, proved by KeThBP_MkGifPkStripStart (10 off without it); KE_STRIP_BODY uses $6 */
#define KE_STRIP_START(s, tags) \
    __asm__ volatile("ori      $2, $0, 0x8000\n" \
                     "ctc2.ni  $2, $vi5\n" \
                     "lw       $5, 0x14(%1)\n" \
                     "lw       $7, 0x4(%1)\n" \
                     "lw       $8, 0x0(%1)\n" \
                     "lq       $9, 0x20(%0)\n" \
                     "lqc2     $vf31, 0x10($7)\n" \
                     "vmulz.w  $vf31, $vf31, $vf10z\n" \
                     "vsubw.w  $vf21, $vf0, $vf31w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf11x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf11y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf11z\n" \
                     "vmaddw.xyzw $vf11, $vf4, $vf11w\n" \
                     "vdiv     Q, $vf0w, $vf11w\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xyz $vf11, $vf11, Q\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi4.xy $vf31, $vf11\n" \
                     "vftoi0.zw $vf31, $vf11\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf11, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf11\n" \
                     "sq       $9, 0x0($8)\n" \
                     "vftoi0.xyz $vf26, $vf18\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x10($8)\n" \
                     "vnop\n" \
                     "cfc2.ni  $3, $vi16\n" \
                     "andi     $2, $3, 0xc0\n" \
                     "beqz     $2, 1f\n" \
                     "dsll     $3, $2, 4\n" \
                     "1:\n" \
                     "sqc2     $vf31, 0x20($8)\n" \
                     "vmulax.xyzw ACC, $vf1, $vf12x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf12y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf12z\n" \
                     "vmaddw.xyzw $vf12, $vf4, $vf12w\n" \
                     "vdiv     Q, $vf0w, $vf12w\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xyz $vf12, $vf12, Q\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf12, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf12\n" \
                     "vnop\n" \
                     "vaddq.y  $vf21, $vf0, Q\n" \
                     "vnop\n" \
                     "vmove.xyzw $vf20, $vf12\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "vsub.xy  $vf31, $vf12, $vf11\n" \
                     "vmul.xy  $vf30, $vf31, $vf31\n" \
                     "vaddy.x  $vf30, $vf30, $vf30y\n" \
                     "vsqrt    Q, $vf30x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vaddq.x  $vf30, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf30x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xy $vf14, $vf31, Q\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi0.xyzw $vf25, $vf18\n" \
                     "vadd.xyzw $vf31, $vf6, $vf9\n" \
                     "vmaxx.xyzw $vf31, $vf31, $vf0x\n" \
                     "vminiz.xyzw $vf6, $vf31, $vf7z\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi0.xyzw $vf24, $vf18\n" \
                     "lqc2     $vf31, 0x0($7)\n" \
                     "vmulax.xyzw ACC, $vf1, $vf31x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf31y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf31z\n" \
                     "vmaddw.xyzw $vf13, $vf4, $vf31w\n" \
                     "vdiv     Q, $vf0w, $vf13w\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xyz $vf13, $vf13, Q\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf13, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf13\n" \
                     "vnop\n" \
                     "vaddq.z  $vf21, $vf0, Q\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "dsrl     $2, $2, 4\n" \
                     "or       $3, $3, $2\n" \
                     "vsub.xy  $vf31, $vf13, $vf12\n" \
                     "vmul.xy  $vf23, $vf31, $vf31\n" \
                     "vaddy.x  $vf23, $vf23, $vf23y\n" \
                     "vsqrt    Q, $vf23x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vaddq.x  $vf23, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf23x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xy $vf29, $vf31, Q\n" \
                     "vaddw.x  $vf31, $vf21, $vf16w\n" \
                     "vmaxx.x  $vf21, $vf31, $vf0x\n" \
                     "vadd.xy  $vf31, $vf14, $vf29\n" \
                     "vmul.xy  $vf23, $vf31, $vf31\n" \
                     "vaddy.x  $vf23, $vf23, $vf23y\n" \
                     "vsqrt    Q, $vf23x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vaddq.x  $vf23, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf23x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xy $vf31, $vf31, Q\n" \
                     "vmr32.xyzw $vf30, $vf31\n" \
                     "vmulx.y  $vf30, $vf16, $vf31x\n" \
                     "vmulx.xy $vf30, $vf30, $vf21x\n" \
                     "vmulw.xy $vf30, $vf30, $vf21w\n" \
                     "vmuly.xy $vf30, $vf30, $vf21y\n" \
                     "vmulx.x  $vf30, $vf30, $vf7x\n" \
                     "vmuly.y  $vf30, $vf30, $vf7y\n" \
                     "vmove.xy $vf14, $vf29\n" \
                     "vaddz.y  $vf21, $vf0, $vf21z\n" \
                     "vadd.xy  $vf20, $vf12, $vf30\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vnop\n" \
                     "vmove.xyz $vf26, $vf24\n" \
                     "sqc2     $vf26, 0x30($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 2f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "2:\n" \
                     "sqc2     $vf31, 0x40($8)\n" \
                     "vmove.xy $vf15, $vf30\n" \
                     "vmulw.xy $vf27, $vf30, $vf7w\n" \
                     "vadd.xy  $vf20, $vf12, $vf27\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "sqc2     $vf24, 0x50($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 3f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "3:\n" \
                     "sqc2     $vf31, 0x60($8)\n" \
                     "vadd.xyzw $vf31, $vf5, $vf8\n" \
                     "vmaxx.xyzw $vf31, $vf31, $vf0x\n" \
                     "vminiz.xyzw $vf5, $vf31, $vf7z\n" \
                     "vmul.xyzw $vf18, $vf5, $vf17\n" \
                     "vftoi0.xyzw $vf29, $vf18\n" \
                     "vftoi4.xy $vf31, $vf12\n" \
                     "vftoi0.zw $vf31, $vf12\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf12, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf12\n" \
                     "sqc2     $vf29, 0x70($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 4f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "4:\n" \
                     "sqc2     $vf31, 0x80($8)\n" \
                     "vmuly.xyzw $vf27, $vf30, $vf16y\n" \
                     "vmulw.xyzw $vf29, $vf27, $vf7w\n" \
                     "vadd.xy  $vf20, $vf12, $vf29\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "sqc2     $vf24, 0x90($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 5f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "5:\n" \
                     "sqc2     $vf31, 0xA0($8)\n" \
                     "vadd.xy  $vf20, $vf12, $vf27\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vmove.xyz $vf26, $vf24\n" \
                     "sqc2     $vf26, 0xB0($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 6f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "6:\n" \
                     "sqc2     $vf31, 0xC0($8)\n" \
                     "vmove.xyzw $vf11, $vf12\n" \
                     "vmove.xyzw $vf12, $vf13\n" \
                     "addi     $8, $8, 0xD0\n" \
                     "add      $7, $7, $5\n" \
                     "sw       $3, 0x38(%1)\n" \
                     "sw       $7, 0x4(%1)\n" \
                     "sw       $8, 0x0(%1)" \
                     : \
                     : "r"(tags), "r"(s) \
                     : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "memory")
#define KE_STRIP_BODY(s, tags) \
    __asm__ volatile("ori      $2, $0, 0x8000\n" \
                     "ctc2.ni  $2, $vi5\n" \
                     "lw       $5, 0x14(%1)\n" \
                     "lw       $7, 0x4(%1)\n" \
                     "lq       $9, 0x10(%0)\n" \
                     "lw       $8, 0x0(%1)\n" \
                     "lw       $3, 0x38(%1)\n" \
                     "lw       $6, 0x1C(%1)\n" \
                     "blez     $6, 20f\n" \
                     "1:\n" \
                     "vmove.xyzw $vf19, $vf11\n" \
                     "vmove.xyzw $vf20, $vf12\n" \
                     "andi     $3, $3, 0xccc\n" \
                     "dsll     $3, $3, 4\n" \
                     "lqc2     $vf31, 0x10($7)\n" \
                     "vmulz.w  $vf31, $vf31, $vf10z\n" \
                     "vsubw.w  $vf21, $vf0, $vf31w\n" \
                     "lqc2     $vf13, 0x0($7)\n" \
                     "vmulax.xyzw ACC, $vf1, $vf13x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf13y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf13z\n" \
                     "vmaddw.xyzw $vf13, $vf4, $vf13w\n" \
                     "vdiv     Q, $vf0w, $vf13w\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi0.xyzw $vf25, $vf18\n" \
                     "vadd.xyzw $vf31, $vf6, $vf9\n" \
                     "vmaxx.xyzw $vf31, $vf31, $vf0x\n" \
                     "vminiz.xyzw $vf6, $vf31, $vf7z\n" \
                     "sq       $9, 0x0($8)\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi0.xyzw $vf24, $vf18\n" \
                     "vmulq.xyz $vf13, $vf13, Q\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf13, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf13\n" \
                     "vaddq.z  $vf21, $vf0, Q\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "dsrl     $2, $2, 4\n" \
                     "or       $3, $3, $2\n" \
                     "vsub.xy  $vf31, $vf13, $vf12\n" \
                     "vmul.xy  $vf23, $vf31, $vf31\n" \
                     "vaddy.x  $vf23, $vf23, $vf23y\n" \
                     "vsqrt    Q, $vf23x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vaddq.x  $vf23, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf23x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xy $vf29, $vf31, Q\n" \
                     "vadd.xy  $vf31, $vf14, $vf29\n" \
                     "vmul.xy  $vf23, $vf31, $vf31\n" \
                     "vaddy.x  $vf23, $vf23, $vf23y\n" \
                     "vsqrt    Q, $vf23x\n" \
                     "vmove.xy $vf14, $vf29\n" \
                     "vnop\n" \
                     "vmulx.xy $vf29, $vf7, $vf21x\n" \
                     "vnop\n" \
                     "vmulw.xy $vf29, $vf29, $vf21w\n" \
                     "vnop\n" \
                     "vaddq.x  $vf23, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf23x\n" \
                     "vmuly.xy $vf29, $vf29, $vf21y\n" \
                     "vaddz.y  $vf21, $vf0, $vf21z\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmulq.xy $vf31, $vf31, Q\n" \
                     "vmr32.xyzw $vf30, $vf31\n" \
                     "vmulx.y  $vf30, $vf16, $vf31x\n" \
                     "vmul.xy  $vf30, $vf30, $vf29\n" \
                     "vadd.xy  $vf19, $vf11, $vf15\n" \
                     "vftoi4.xy $vf31, $vf19\n" \
                     "vftoi0.zw $vf31, $vf19\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf19, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf19\n" \
                     "vnop\n" \
                     "vmove.xyz $vf26, $vf25\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x10($8)\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 2f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "2:\n" \
                     "sqc2     $vf31, 0x20($8)\n" \
                     "vadd.xy  $vf20, $vf12, $vf30\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vnop\n" \
                     "vmove.xyz $vf26, $vf24\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x30($8)\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 3f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "3:\n" \
                     "sqc2     $vf31, 0x40($8)\n" \
                     "vmulw.xy $vf29, $vf15, $vf7w\n" \
                     "vmuly.xy $vf28, $vf15, $vf16y\n" \
                     "vmove.xy $vf15, $vf30\n" \
                     "vmulw.xy $vf27, $vf30, $vf7w\n" \
                     "vadd.xy  $vf19, $vf11, $vf29\n" \
                     "vftoi4.xy $vf31, $vf19\n" \
                     "vftoi0.zw $vf31, $vf19\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf19, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf19\n" \
                     "vnop\n" \
                     "sqc2     $vf25, 0x50($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 4f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "4:\n" \
                     "sqc2     $vf31, 0x60($8)\n" \
                     "vadd.xy  $vf20, $vf12, $vf27\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vnop\n" \
                     "sqc2     $vf24, 0x70($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 5f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "5:\n" \
                     "sqc2     $vf31, 0x80($8)\n" \
                     "vmul.xyzw $vf18, $vf5, $vf17\n" \
                     "vftoi0.xyzw $vf27, $vf18\n" \
                     "vadd.xyzw $vf31, $vf5, $vf8\n" \
                     "vmaxx.xyzw $vf29, $vf31, $vf0x\n" \
                     "vminiz.xyzw $vf5, $vf29, $vf7z\n" \
                     "vmul.xyzw $vf18, $vf5, $vf17\n" \
                     "vftoi0.xyzw $vf29, $vf18\n" \
                     "vftoi4.xy $vf31, $vf11\n" \
                     "vftoi0.zw $vf31, $vf11\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf11, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf11\n" \
                     "vnop\n" \
                     "sqc2     $vf27, 0x90($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 6f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "6:\n" \
                     "sqc2     $vf31, 0xA0($8)\n" \
                     "vftoi4.xy $vf31, $vf12\n" \
                     "vftoi0.zw $vf31, $vf12\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf12, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf12\n" \
                     "vnop\n" \
                     "sqc2     $vf29, 0xB0($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 7f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "7:\n" \
                     "sqc2     $vf31, 0xC0($8)\n" \
                     "vmuly.xy $vf27, $vf30, $vf16y\n" \
                     "vmulw.xy $vf30, $vf28, $vf7w\n" \
                     "vmulw.xy $vf29, $vf27, $vf7w\n" \
                     "vadd.xy  $vf19, $vf11, $vf30\n" \
                     "vftoi4.xy $vf31, $vf19\n" \
                     "vftoi0.zw $vf31, $vf19\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf19, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf19\n" \
                     "vnop\n" \
                     "sqc2     $vf25, 0xD0($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 8f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "8:\n" \
                     "sqc2     $vf31, 0xE0($8)\n" \
                     "vadd.xy  $vf20, $vf12, $vf29\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vnop\n" \
                     "sqc2     $vf24, 0xF0($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 9f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "9:\n" \
                     "sqc2     $vf31, 0x100($8)\n" \
                     "vadd.xy  $vf19, $vf11, $vf28\n" \
                     "vftoi4.xy $vf31, $vf19\n" \
                     "vftoi0.zw $vf31, $vf19\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf19, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf19\n" \
                     "vnop\n" \
                     "vmove.xyz $vf26, $vf25\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x110($8)\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 10f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "10:\n" \
                     "sqc2     $vf31, 0x120($8)\n" \
                     "vadd.xy  $vf20, $vf12, $vf27\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vnop\n" \
                     "vmove.xyz $vf26, $vf24\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x130($8)\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 11f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "11:\n" \
                     "sqc2     $vf31, 0x140($8)\n" \
                     "vmove.xyzw $vf11, $vf12\n" \
                     "vmove.xyzw $vf12, $vf13\n" \
                     "addi     $8, $8, 0x150\n" \
                     "add      $7, $7, $5\n" \
                     "addi     $6, $6, -1\n" \
                     "bgtz     $6, 1b\n" \
                     "vnop\n" \
                     "20:\n" \
                     "sw       $3, 0x38(%1)\n" \
                     "sw       $8, 0x0(%1)\n" \
                     "sw       $6, 0x1C(%1)\n" \
                     "sw       $7, 0x4(%1)" \
                     : \
                     : "r"(tags), "r"(s) \
                     : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "memory")
/* DEBT(REG): clobbers beyond the text: $6, proved by KeThBP_MkGifPkStripEnd (12 off without it); KE_STRIP_BODY uses $6 */
#define KE_STRIP_END(s, tags) \
    __asm__ volatile("ori      $2, $0, 0x8000\n" \
                     "ctc2.ni  $2, $vi5\n" \
                     "lw       $5, 0x14(%1)\n" \
                     "lw       $7, 0x4(%1)\n" \
                     "lw       $8, 0x0(%1)\n" \
                     "lq       $9, 0x20(%0)\n" \
                     "lw       $3, 0x38(%1)\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi4.xy $vf31, $vf12\n" \
                     "vftoi0.zw $vf31, $vf12\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf12, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf12\n" \
                     "sq       $9, 0x0($8)\n" \
                     "vftoi0.xyz $vf26, $vf18\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x10($8)\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $2, 1f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "1:\n" \
                     "sqc2     $vf31, 0x20($8)\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi0.xyzw $vf25, $vf18\n" \
                     "vadd.xyzw $vf31, $vf6, $vf9\n" \
                     "vmaxx.xyzw $vf31, $vf31, $vf0x\n" \
                     "vminiz.xyzw $vf6, $vf31, $vf7z\n" \
                     "vmul.xyzw $vf18, $vf6, $vf17\n" \
                     "vftoi0.xyzw $vf24, $vf18\n" \
                     "vaddw.x  $vf31, $vf21, $vf16w\n" \
                     "vmaxx.x  $vf21, $vf31, $vf0x\n" \
                     "vmove.xy $vf14, $vf29\n" \
                     "vaddz.y  $vf21, $vf0, $vf21z\n" \
                     "vadd.xy  $vf20, $vf11, $vf15\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vnop\n" \
                     "vmove.xyz $vf26, $vf24\n" \
                     "vnop\n" \
                     "sqc2     $vf26, 0x30($8)\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 2f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "2:\n" \
                     "sqc2     $vf31, 0x40($8)\n" \
                     "vmulw.xy $vf27, $vf15, $vf7w\n" \
                     "vadd.xy  $vf20, $vf11, $vf27\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "sqc2     $vf24, 0x50($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 3f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "3:\n" \
                     "sqc2     $vf31, 0x60($8)\n" \
                     "vadd.xyzw $vf31, $vf5, $vf8\n" \
                     "vmaxx.xyzw $vf31, $vf31, $vf0x\n" \
                     "vminiz.xyzw $vf5, $vf31, $vf7z\n" \
                     "vmul.xyzw $vf18, $vf5, $vf17\n" \
                     "vftoi0.xyzw $vf29, $vf18\n" \
                     "vftoi4.xy $vf31, $vf11\n" \
                     "vftoi0.zw $vf31, $vf11\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf11, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf11\n" \
                     "sqc2     $vf29, 0x70($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 4f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "4:\n" \
                     "sqc2     $vf31, 0x80($8)\n" \
                     "vmuly.xy $vf27, $vf15, $vf16y\n" \
                     "vmulw.xy $vf29, $vf27, $vf7w\n" \
                     "vadd.xy  $vf20, $vf11, $vf29\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "sqc2     $vf24, 0x90($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 5f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "5:\n" \
                     "sqc2     $vf31, 0xA0($8)\n" \
                     "vadd.xy  $vf20, $vf11, $vf27\n" \
                     "vftoi4.xy $vf31, $vf20\n" \
                     "vftoi0.zw $vf31, $vf20\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf20, $vf0\n" \
                     "vsub.xy  $vf0, $vf10, $vf20\n" \
                     "vmove.xyz $vf26, $vf24\n" \
                     "sqc2     $vf26, 0xB0($8)\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  $2, $vi16\n" \
                     "andi     $2, $2, 0xc0\n" \
                     "or       $3, $3, $2\n" \
                     "beqz     $3, 6f\n" \
                     "vnop\n" \
                     "vmfir.w  $vf31, $vi5\n" \
                     "6:\n" \
                     "sqc2     $vf31, 0xC0($8)\n" \
                     "sw       $7, 0x4(%1)\n" \
                     "sw       $8, 0x0(%1)" \
                     : \
                     : "r"(tags), "r"(s) \
                     : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "memory")
#else
/* The VU0 registers that the stages of a ribbon share */
typedef struct KeRibbon {
    Vu0Vec cam[4];          /* $vf1-$vf4 */
    Vu0Vec center, edge;    /* $vf5, $vf6: colours 0..255 of the centre line and of the inner edges */
    Vu0Vec center_step, edge_step; /* $vf8, $vf9: their change per point */
    Vu0Vec tint;            /* $vf17: colour factors 0..1 */
    float size[2];          /* $vf7.xy */
    float inner;            /* $vf7.w: distance of the inner edge from the centre line, 1 = the outer edge */
    float narrow;           /* $vf10.z: how much KeThVtx.thinning takes from the width */
    float width;            /* $vf21.x */
    float width_step;       /* $vf16.w */
    Vu0Vec p[2];            /* $vf11, $vf12: the last two points; projected from KE_STRIP_START on */
    Vu0Vec dir;             /* $vf14: direction between them on the screen */
    Vu0Vec offset;          /* $vf15: from the centre line to the outer edge at p[0] */
    float inv_w;            /* $vf21.y: 1 / w of p[1] */
} KeRibbon;

static KeRibbon ke_ribbon;

/* Sticky VU0 status bits of a screen test: 0x40 if one of x, y, w - 1, 4096 - x and 4096 - y is 0, 0x80 if one is negative */
static inline int vu0m_screen_flags(Vu0Vec p)
{
    float d[5];
    int i, flags = 0;

    d[0] = p.f[0];
    d[1] = p.f[1];
    d[2] = p.f[3] - 1.0f;
    d[3] = 4096.0f - p.f[0];
    d[4] = 4096.0f - p.f[1];
    for (i = 0; i < 5; i++) {
        flags |= d[i] < 0.0f ? 0x80 : d[i] == 0.0f ? 0x40 : 0;
    }
    return flags;
}

/* GS XYZF2 in packed mode: x and y with 4 fraction bits, z and w as integers */
static inline Vu0Vec vu0m_pack_xyzf(Vu0Vec p)
{
    Vu0Vec out = vu0m_ftoiv(p, 0, 4), xy = vu0m_ftoiv(p, 4, 2);

    out.i[0] = xy.i[0];
    out.i[1] = xy.i[1];
    return out;
}

/* v.xy / length; the other lanes are 0 */
static inline Vu0Vec vu0m_unit_xy(Vu0Vec v)
{
    float inv = vu0m_div(1.0f, vu0m_len_xy(v));

    return vu0m_vec(v.f[0] * inv, v.f[1] * inv, 0.0f, 0.0f);
}

/* the projected point (x / w, y / w, z / w, w), *inv_w = 1 / w */
static inline Vu0Vec vu0m_ribbon_project(Vu0Vec v, float *inv_w)
{
    v = vu0m_xform(ke_ribbon.cam, v.f[0], v.f[1], v.f[2], v.f[3]);
    *inv_w = vu0m_div(1.0f, v.f[3]);
    return vu0m_scalev(v, *inv_w, 3);
}

/* the vertex color * tint at p + offset * k. *clip gets the screen flags of the vertex; any flag in it sets ADC. */
static inline Vu0Vec *vu0m_ribbon_vertex(Vu0Vec *out, Vu0Vec color, int visible, Vu0Vec p, Vu0Vec offset, float k, s32 *clip)
{
    p = vu0m_addv(p, vu0m_scalev(offset, k, 2), 2);
    *clip |= vu0m_screen_flags(p);
    out[0] = vu0m_ftoiv(vu0m_mulv(color, ke_ribbon.tint, 4), 0, 4);
    if (!visible) {
        out[0].i[3] = 0;
    }
    out[1] = vu0m_pack_xyzf(p);
    if (*clip) {
        out[1].i[3] = -0x8000; /* ADC */
    }
    return out + 2;
}

/* To the point next, 1 / w = inv_w: the offset of the outer edge at p[1], at right angles to the mean direction of both sides */
static inline Vu0Vec vu0m_ribbon_turn(Vu0Vec next, float inv_w, float width)
{
    KeRibbon *r = &ke_ribbon;
    Vu0Vec dir = vu0m_unit_xy(vu0m_subv(next, r->p[1], 2));
    Vu0Vec mean = vu0m_unit_xy(vu0m_addv(r->dir, dir, 2));

    width *= r->inv_w;
    r->dir = dir;
    r->inv_w = inv_w;
    return vu0m_vec(mean.f[1] * width * r->size[0], -mean.f[0] * width * r->size[1], 0.0f, 0.0f);
}

static inline void vu0m_ribbon_step(Vu0Vec *color, Vu0Vec step)
{
    *color = vu0m_clampv(vu0m_addv(*color, step, 4), 0.0f, 255.0f, 4);
}

static inline void vu0m_ribbon_setup(const void *cam, const KeThCfg *cfg, const float *size, const void *tint)
{
    KeRibbon *r = &ke_ribbon;
    int i;

    vu0m_load4(r->cam, cam);
    for (i = 0; i < 4; i++) {
        r->center.f[i] = cfg->colors[i];
        r->edge.f[i] = cfg->colors[4 + i];
        r->center_step.f[i] = (s8)cfg->colorSteps[i];
        r->edge_step.f[i] = (s8)cfg->colorSteps[4 + i];
    }
    r->tint = vu0m_clampv(vu0m_load(tint), 0.0f, 1.0f, 4);
    r->size[0] = size[0];
    r->size[1] = size[1];
    r->inner = cfg->inner;
    r->narrow = cfg->narrow;
    r->width = cfg->width;
    r->width_step = cfg->widthStep;
}

static inline void vu0m_ribbon_age(float points)
{
    KeRibbon *r = &ke_ribbon;

    vu0m_ribbon_step(&r->center, vu0m_scalev(r->center_step, points, 4));
    vu0m_ribbon_step(&r->edge, vu0m_scalev(r->edge_step, points, 4));
    r->width = vu0m_max(r->width + r->width_step * points, 0.0f);
}

static inline void vu0m_ribbon_start(KeStrip *s, const void *tag)
{
    KeRibbon *r = &ke_ribbon;
    const KeThVtx *cur = (const KeThVtx *)s->cur;
    Vu0Vec *out = (Vu0Vec *)s->pkt, next, off;
    float inv_w;
    s32 clip = 0;

    r->p[0] = vu0m_ribbon_project(r->p[0], &inv_w);
    r->p[1] = vu0m_ribbon_project(r->p[1], &r->inv_w);
    next = vu0m_ribbon_project(vu0m_load(cur->pos), &inv_w);
    r->dir = vu0m_unit_xy(vu0m_subv(r->p[1], r->p[0], 2));
    r->width = vu0m_max(r->width + r->width_step, 0.0f);
    off = vu0m_ribbon_turn(next, inv_w, r->width * (1.0f - cur->thinning * r->narrow));

    out[0] = vu0m_load(tag);
    out[1] = vu0m_ftoiv(vu0m_mulv(r->edge, r->tint, 4), 0, 4);
    out[1].i[3] = 0;
    out[2] = vu0m_pack_xyzf(r->p[0]); /* the tip; ADC is left alone, a strip draws nothing before its third vertex */
    clip = vu0m_screen_flags(r->p[0]) << 4 | vu0m_screen_flags(r->p[1]) | vu0m_screen_flags(next) >> 4;
    out += 3;
    vu0m_ribbon_step(&r->edge, r->edge_step);
    vu0m_ribbon_step(&r->center, r->center_step);
    out = vu0m_ribbon_vertex(out, r->edge, 0, r->p[1], off, 1.0f, &clip);
    out = vu0m_ribbon_vertex(out, r->edge, 1, r->p[1], off, r->inner, &clip);
    out = vu0m_ribbon_vertex(out, r->center, 1, r->p[1], off, 0.0f, &clip);
    out = vu0m_ribbon_vertex(out, r->edge, 1, r->p[1], off, -r->inner, &clip);
    out = vu0m_ribbon_vertex(out, r->edge, 0, r->p[1], off, -1.0f, &clip);
    r->offset = off;
    r->p[0] = r->p[1];
    r->p[1] = next;
    s->clip = clip;
    s->cur += s->stride;
    s->pkt = (KeQw *)out;
}

/* Unlike the start, the original does not add width_step here: the width factor stays the same for all segments. */
static inline void vu0m_ribbon_body(KeStrip *s, const void *tag)
{
    KeRibbon *r = &ke_ribbon;
    Vu0Vec *out = (Vu0Vec *)s->pkt;
    s32 clip = s->clip;

    for (; s->left > 0; s->left--, s->cur += s->stride) {
        const KeThVtx *cur = (const KeThVtx *)s->cur;
        Vu0Vec edge = r->edge, center = r->center, off, next;
        float inv_w, k;
        int i;

        next = vu0m_ribbon_project(vu0m_load(cur->pos), &inv_w);
        clip = (clip & 0xCCC) << 4 | vu0m_screen_flags(next) >> 4;
        off = vu0m_ribbon_turn(next, inv_w, r->width * (1.0f - cur->thinning * r->narrow));
        vu0m_ribbon_step(&r->edge, r->edge_step);
        vu0m_ribbon_step(&r->center, r->center_step);
        *out++ = vu0m_load(tag);
        for (i = 0; i < 5; i++) {
            int inside = i > 0 && i < 4;

            k = (i == 0 ? 1.0f : i == 4 ? -1.0f : i == 2 ? 0.0f : i == 1 ? r->inner : -r->inner);
            out = vu0m_ribbon_vertex(out, i == 2 ? center : edge, inside, r->p[0], r->offset, k, &clip);
            out = vu0m_ribbon_vertex(out, i == 2 ? r->center : r->edge, inside, r->p[1], off, k, &clip);
        }
        r->offset = off;
        r->p[0] = r->p[1];
        r->p[1] = next;
    }
    s->clip = clip;
    s->pkt = (KeQw *)out;
}

static inline void vu0m_ribbon_end(KeStrip *s, const void *tag)
{
    KeRibbon *r = &ke_ribbon;
    Vu0Vec *out = (Vu0Vec *)s->pkt;
    s32 clip = s->clip, own = 0;

    *out++ = vu0m_load(tag);
    out = vu0m_ribbon_vertex(out, r->edge, 0, r->p[1], r->offset, 0.0f, &own); /* the tip looks at its own flags only */
    clip |= own;
    vu0m_ribbon_step(&r->edge, r->edge_step);
    vu0m_ribbon_step(&r->center, r->center_step);
    out = vu0m_ribbon_vertex(out, r->edge, 0, r->p[0], r->offset, 1.0f, &clip);
    out = vu0m_ribbon_vertex(out, r->edge, 1, r->p[0], r->offset, r->inner, &clip);
    out = vu0m_ribbon_vertex(out, r->center, 1, r->p[0], r->offset, 0.0f, &clip);
    out = vu0m_ribbon_vertex(out, r->edge, 1, r->p[0], r->offset, -r->inner, &clip);
    vu0m_ribbon_vertex(out, r->edge, 0, r->p[0], r->offset, -1.0f, &clip);
}

#define KE_STRIP_SETUP(cam, cfg, size, tint, tags) vu0m_ribbon_setup(cam, (const KeThCfg *)(cfg), (const float *)(size), tint)
#define KE_STRIP_AGE_COLORS(bp) vu0m_ribbon_age((bp)->age)
#define KE_STRIP_LOAD_FIRST(point) (ke_ribbon.p[0] = vu0m_load(point))
#define KE_STRIP_LOAD_SECOND(point) (ke_ribbon.p[1] = vu0m_load(point))
#define KE_STRIP_START(s, tags) vu0m_ribbon_start(s, &(tags)[2])
#define KE_STRIP_BODY(s, tags) vu0m_ribbon_body(s, &(tags)[1])
#define KE_STRIP_END(s, tags) vu0m_ribbon_end(s, &(tags)[2])
#endif

/* ---- bodies of the KeVu0* functions ---- */

/* The leaves below keep the original's `sqc2; jr $ra; nop` ending.  The original source wrote each body as a single
 * multi-instruction asm block, which gcc never moves into a delay slot; with one statement per instruction gcc would
 * fill the jr delay slot with the last store, so every leaf ends in an explicit MIPS_NOP() that takes the slot. */
/*   KE_MAX_XY(v)                    v.x = max(v.x, v.y)
 *   KE_COPY_XY(dst, src)            BUG: stores the left-over $vf31 instead of dst.xy = src.xy, as the C version does. Nobody calls it
 *   KE_COPY_XYZ(dst, src)           dst.xyz = src.xyz
 *   KE_SCALE_XYZ(dst, src, k), _XY  dst.xyz = src.xyz * k, dst.w = src.w
 *   KE_ADD_XY(dst, a, b), _XYZ      dst.xy = a.xy + b.xy, KE_SUB_ the difference
 *   KE_PACK_LOAD(p)                 takes the screen point p and packs it for the GS (XYZF2) in $vf2
 *   KE_PACK_LOAD_SUM(p, offset)     the same for p.xy + offset.xy in $vf31
 *   KE_CLIP_XY(in, out, flag)       flag = nonzero if the point $vf<in> is not inside 0..4096 in x and y or has w <= 1
 *   KE_PACK_SET_ADC(out, flag)      sets ADC, the bit that stops drawing, in $vf<out>. flag is overwritten
 *   KE_PACK_STORE(out, dst)         dst = $vf<out>
 *   KE_NORMALIZE_XY(dst, src)       dst.xy = src.xy / length; dst.zw is left over
 *   KE_PERSPECTIVE(flag, dst, m, v) dst = m * v with x, y, z divided by w; flag as in KE_CLIP_XY
 *   KE_PACK_PERSPECTIVE(dst, src)   dst = src with x, y, z divided by w, packed for the GS
 *   KE_SQRT_Y(r, v)                 r = square root of v.y
 *   KE_LENGTH_XYZ_TO(out, v)        out.x = |v.xyz|, the rest of out is left over
 *   KE_LENGTH_XY(r, v)              r = |v.xy| */
#if VU0_ASM
#define KE_ASM_LUI(d, imm) __asm__ volatile("lui %0, " #imm : "=r"(d))
#define KE_MAX_XY(v) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "vmaxy.x  $vf1, $vf1, $vf1y\n" \
                     "sqc2     $vf1, 0(%0)" \
                     : \
                     : "r"(v) \
                     : "memory")
#define KE_COPY_XY(dst, src) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "lqc2     $vf2, 0(%1)\n" \
                     "vmove.xy $vf1, $vf2\n" \
                     "sqc2     $vf31, 0(%0)\n" \
                     "nop" \
                     : \
                     : "r"(dst), "r"(src) \
                     : "memory")
#define KE_COPY_XYZ(dst, src) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "lqc2     $vf4, 0(%1)\n" \
                     "vmove.xyz $vf1, $vf4\n" \
                     "sqc2     $vf1, 0(%0)\n" \
                     "nop" \
                     : \
                     : "r"(dst), "r"(src) \
                     : "memory")
#define KE_SCALE_XYZ(dst, src, scale) \
    __asm__ volatile("swc1     %0, 0(%1)\n" \
                     "lqc2     $vf1, 0(%1)\n" \
                     "lqc2     $vf2, 0(%2)\n" \
                     "vmulx.xyz $vf2, $vf2, $vf1x\n" \
                     "sqc2     $vf2, 0(%1)\n" \
                     "nop" \
                     : \
                     : "f"(scale), "r"(dst), "r"(src) \
                     : "memory")
#define KE_SCALE_XY(dst, src, scale) \
    __asm__ volatile("swc1     %0, 0(%1)\n" \
                     "lqc2     $vf1, 0(%1)\n" \
                     "lqc2     $vf2, 0(%2)\n" \
                     "vmulx.xy $vf2, $vf2, $vf1x\n" \
                     "sqc2     $vf2, 0(%1)\n" \
                     "nop" \
                     : \
                     : "f"(scale), "r"(dst), "r"(src) \
                     : "memory")
#define KE_VEC_OP3(op, dst, lhs, rhs) do { \
    VU0_LQC2(1, 0, lhs); \
    VU0_LQC2(2, 0, rhs); \
    VU0_LQC2(3, 0, dst); \
    VU0_OP(op " $vf3, $vf1, $vf2"); \
    VU0_SQC2(3, 0, dst); \
    MIPS_NOP(); /* of the original: retail has sqc2, jr, nop (0x282800); without it sqc2 moves into the slot of jr */ \
} while (0)
#define KE_ADD_XY(dst, a, b) KE_VEC_OP3("vadd.xy", dst, a, b)
#define KE_ADD_XYZ(dst, a, b) KE_VEC_OP3("vadd.xyz", dst, a, b)
#define KE_SUB_XY(dst, a, b) KE_VEC_OP3("vsub.xy", dst, a, b)
#define KE_SUB_XYZ(dst, a, b) KE_VEC_OP3("vsub.xyz", dst, a, b)
#define KE_PACK_LOAD(pos) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "vftoi4.xy $vf2, $vf1\n" \
                     "vftoi0.zw $vf2, $vf1" \
                     : \
                     : "r"(pos) \
                     : "memory")
#define KE_PACK_LOAD_SUM(pos, offset) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "lqc2     $vf2, 0(%1)\n" \
                     "vadd.xy  $vf1, $vf1, $vf2\n" \
                     "vftoi4.xy $vf31, $vf1\n" \
                     "vftoi0.zw $vf31, $vf1" \
                     : \
                     : "r"(pos), "r"(offset) \
                     : "memory")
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
#define KE_PACK_SET_ADC(out, flag) \
    __asm__ volatile("addiu    %0, $0, 0x0\n" \
                     "ori      %0, $0, 0x8000\n" \
                     "ctc2.ni  %0, $vi1\n" \
                     "vmfir.w  $vf" #out ", $vi1" \
                     : "=r"(flag))
#define KE_PACK_STORE(out, dst) \
    __asm__ volatile("sqc2     $vf" #out ", 0(%0)\n" \
                     "nop" \
                     : \
                     : "r"(dst) \
                     : "memory")
/* .word: vsqrt Q, $vf31x */
#define KE_NORMALIZE_XY(dst, src) \
    __asm__ volatile("lqc2     $vf1, 0(%0)\n" \
                     "vmul.xy  $vf31, $vf1, $vf1\n" \
                     "vaddy.x  $vf31, $vf31, $vf31y\n" \
                     ".word    0x4A1F03BD\n" \
                     "vwaitq\n" \
                     "vaddq.x  $vf31, $vf0, Q\n" \
                     "vdiv     Q, $vf0w, $vf31x\n" \
                     "vwaitq\n" \
                     "vmulq.xy $vf31, $vf1, Q\n" \
                     "sqc2     $vf31, 0(%1)\n" \
                     "nop" \
                     : \
                     : "r"(src), "r"(dst) \
                     : "memory")
#define KE_PERSPECTIVE(flag, dst, matrix, src) \
    __asm__ volatile("lqc2     $vf1, 0x0(%0)\n" \
                     "lqc2     $vf2, 0x10(%0)\n" \
                     "lqc2     $vf3, 0x20(%0)\n" \
                     "lqc2     $vf4, 0x30(%0)\n" \
                     "lqc2     $vf5, 0x0(%1)\n" \
                     "vmulax.xyzw ACC, $vf1, $vf5x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf5y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n" \
                     "vmaddw.xyzw $vf5, $vf4, $vf5w\n" \
                     "vdiv     Q, $vf0w, $vf5w" \
                     : \
                     : "r"(matrix), "r"(src) \
                     : "memory"); \
    KE_ASM_LUI(flag, 0x4580); \
    __asm__ volatile("dsll     %0, %0, 16\n" \
                     "ori      %0, %0, 0x4580\n" \
                     "dsll     %0, %0, 16\n" \
                     "qmtc2.ni %0, $vf29\n" \
                     "vwaitq\n" \
                     "vmulq.xyz $vf5, $vf5, Q\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf5, $vf0\n" \
                     "vsub.xy  $vf0, $vf29, $vf5\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  %0, $vi16\n" \
                     "andi     %0, %0, 0xC0\n" \
                     "sqc2     $vf5, 0(%1)\n" \
                     "nop" \
                     : "+r"(flag) \
                     : "r"(dst) \
                     : "memory")
#define KE_PACK_PERSPECTIVE(dst, src) \
    __asm__ volatile("lqc2     $vf10, 0(%0)\n" \
                     "vdiv     Q, $vf0w, $vf10w\n" \
                     "vwaitq\n" \
                     "vmulq.xyz $vf9, $vf10, Q\n" \
                     "vftoi4.xy $vf9, $vf9\n" \
                     "vftoi0.z $vf9, $vf9\n" \
                     "vftoi0.w $vf9, $vf10\n" \
                     "sqc2     $vf9, 0(%1)\n" \
                     "nop" \
                     : \
                     : "r"(src), "r"(dst) \
                     : "memory")
#define KE_SQRT_Y(r, v) \
    __asm__ volatile("lqc2     $vf10, 0(%1)\n" \
                     "vsqrt    Q, $vf10y\n" \
                     "vwaitq\n" \
                     "cfc2.ni  %0, $vi22" \
                     : "=r"(r) \
                     : "r"(v) \
                     : "memory")
#define KE_LENGTH_XYZ_TO(o, v) \
    __asm__ volatile("lqc2     $vf10, 0(%0)\n" \
                     "vmul.xyz $vf10, $vf10, $vf10\n" \
                     "vmove.xyz $vf9, $vf10\n" \
                     "vaddx.y  $vf9, $vf9, $vf9x\n" \
                     "vaddy.z  $vf9, $vf9, $vf9y\n" \
                     "vsqrt    Q, $vf9z\n" \
                     "vwaitq\n" \
                     "vaddq.x  $vf10, $vf0, Q\n" \
                     "sqc2     $vf10, 0(%1)" \
                     : \
                     : "r"(v), "r"(o) \
                     : "memory")
#define KE_LENGTH_XY(r, v) \
    __asm__ volatile("lqc2     $vf10, 0(%1)\n" \
                     "vmul.xy  $vf10, $vf10, $vf10\n" \
                     "vaddx.y  $vf10, $vf10, $vf10x\n" \
                     "vsqrt    Q, $vf10y\n" \
                     "vwaitq\n" \
                     "cfc2.ni  %0, $vi22" \
                     : "=r"(r) \
                     : "r"(v) \
                     : "memory")
#else
static inline int vu0m_ke_perspective(void *dst, const void *m, const void *v)
{
    Vu0Vec row[4], p = vu0m_load(v);

    vu0m_load4(row, m);
    p = vu0m_xform(row, p.f[0], p.f[1], p.f[2], p.f[3]);
    p = vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3);
    vu0m_store(dst, p);
    return vu0m_screen_flags(p);
}

static inline void vu0m_ke_pack_perspective(void *dst, const void *src)
{
    Vu0Vec p = vu0m_load(src);

    vu0m_store(dst, vu0m_pack_xyzf(vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3)));
}

#define KE_MAX_XY(v) ((v)->f[0] = vu0m_max((v)->f[0], (v)->f[1]))
#define KE_COPY_XY(dst, src) vu0m_store2(dst, vu0m_load(src))
#define KE_COPY_XYZ(dst, src) vu0m_store3(dst, vu0m_load(src))
#define KE_SCALE_XYZ(dst, src, k) vu0m_scale(dst, src, k, 3)
#define KE_SCALE_XY(dst, src, k) vu0m_scale(dst, src, k, 2)
#define KE_ADD_XY(dst, a, b) vu0m_store2(dst, vu0m_addv(vu0m_load(a), vu0m_load(b), 2))
#define KE_ADD_XYZ(dst, a, b) vu0m_store3(dst, vu0m_addv(vu0m_load(a), vu0m_load(b), 3))
#define KE_SUB_XY(dst, a, b) vu0m_store2(dst, vu0m_subv(vu0m_load(a), vu0m_load(b), 2))
#define KE_SUB_XYZ(dst, a, b) vu0m_store3(dst, vu0m_subv(vu0m_load(a), vu0m_load(b), 3))
#define KE_PACK_LOAD(p) (vu0_regs.vf[1] = vu0m_load(p), vu0_regs.vf[2] = vu0m_pack_xyzf(vu0_regs.vf[1]))
#define KE_PACK_LOAD_SUM(p, offset) \
    (vu0_regs.vf[1] = vu0m_addv(vu0m_load(p), vu0m_load(offset), 2), vu0_regs.vf[31] = vu0m_pack_xyzf(vu0_regs.vf[1]))
#define KE_CLIP_XY(in, out, flag) ((flag) = vu0m_screen_flags(vu0_regs.vf[in]))
#define KE_PACK_SET_ADC(out, flag) (vu0_regs.vf[out].i[3] = -0x8000)
#define KE_PACK_STORE(out, dst) vu0m_store(dst, vu0_regs.vf[out])
#define KE_NORMALIZE_XY(dst, src) vu0m_store(dst, vu0m_unit_xy(vu0m_load(src)))
#define KE_PERSPECTIVE(flag, dst, m, v) ((flag) = vu0m_ke_perspective(dst, m, v))
#define KE_PACK_PERSPECTIVE(dst, src) vu0m_ke_pack_perspective(dst, src)
#define KE_SQRT_Y(r, v) ((r) = vu0m_sqrt((v)->f[1]))
#define KE_LENGTH_XYZ_TO(out, v) ((out)->f[0] = vu0m_len3(v))
#define KE_LENGTH_XY(r, v) ((r) = vu0m_len_xy(vu0m_load(v)))
#endif

/* ---- haze sprite (KeHaze_InitDrawRegs, KeHaze_MkGifPk) ---- */

typedef struct KeTestPacket {
    u32 data[2];
    u64 reg;
} KeTestPacket;

typedef struct HazeSetup {
    u64 setupTag[2];
    GsAdPacket tex0;
    GsAdPacket test;
    GsAdPacket alpha;
    GsAdPacket clamp;
    u64 spriteTag[2];
    u64 restoreTag[2];
    KeTestPacket restoreTest;
    s32 origin[4];
} HazeSetup;

VU0_CHECK_OFFSET(KeHazeArg, color, 0x10);
VU0_CHECK_OFFSET(KeHazeArg, offset, 0x30);
VU0_CHECK_OFFSET(KeHazeArg, width, 0x58);
VU0_CHECK_OFFSET(HazeSetup, restoreTag, 0x60);
VU0_CHECK_OFFSET(HazeSetup, origin, 0x80);

/* The sprite is a fan of 8 triangles that shows the picture behind it, moved and scaled. KE_HAZE_SETUP holds what KE_HAZE_DRAW needs
 * in VU0 registers (a KeHazeRegs in the C version). The draw changes them, so each sprite needs both:
 *   KE_HAZE_SETUP(buf, proj, m, arg)     buf = HazeSetup with the GS packet around the fan, proj = projection matrix, m = screen matrix
 *   KE_HAZE_DRAW(clip, arg, out, pos)    0x260 bytes at out and the projected centre in pos; clip = 0, or 0x80 and nothing is written
 *                                        if the sprite is not wholly on the screen
 * arg->offset: x, y move and z scales the picture, bit 0 of the fourth lane keeps the alpha of the rim (otherwise 0). */
#if VU0_ASM
#define KE_HAZE_SETUP(buf, tbl, mtx, arg) \
    __asm__ volatile("lqc2     $vf25, 0x0(%0)\n" \
                     "lqc2     $vf27, 0x10(%0)\n" \
                     "lqc2     $vf29, 0x20(%0)\n" \
                     "lqc2     $vf21, 0x30(%0)\n" \
                     "lqc2     $vf14, 0x40(%0)\n" \
                     "lqc2     $vf20, 0x50(%0)\n" \
                     "lqc2     $vf9, 0x60(%0)\n" \
                     "lqc2     $vf3, 0x70(%0)\n" \
                     "lqc2     $vf2, 0x0(%1)\n" \
                     "lqc2     $vf31, 0x10(%1)\n" \
                     "vadd.y   $vf2, $vf0, $vf31\n" \
                     "lui      $2, 0x3a80\n" \
                     "qmtc2.ni $2, $vf24\n" \
                     "lqc2     $vf4, 0x0(%2)\n" \
                     "lqc2     $vf5, 0x10(%2)\n" \
                     "lqc2     $vf6, 0x20(%2)\n" \
                     "lqc2     $vf7, 0x30(%2)\n" \
                     "lqc2     $vf11, 0x80(%0)\n" \
                     "vitof4.xyzw $vf11, $vf11\n" \
                     "lqc2     $vf31, 0x50(%3)\n" \
                     "vmove.x  $vf15, $vf0\n" \
                     "vaddw.y  $vf15, $vf0, $vf31w\n" \
                     "vaddz.x  $vf17, $vf0, $vf31z\n" \
                     "vmove.y  $vf17, $vf0\n" \
                     "lui      $2, 0x3f35\n" \
                     "ori      $2, $2, 0x04f3\n" \
                     "dsll     $2, $2, 16\n" \
                     "ori      $2, $2, 0x3f35\n" \
                     "dsll     $2, $2, 16\n" \
                     "ori      $2, $2, 0x04f3\n" \
                     "qmtc2.ni $2, $vf16\n" \
                     "vmul.xy  $vf16, $vf16, $vf2\n" \
                     "lqc2     $vf1, 0x30(%3)\n" \
                     "vmul.xy  $vf1, $vf2, $vf1\n" \
                     "vmulz.xy $vf18, $vf2, $vf1z\n" \
                     "vmulz.xy $vf19, $vf16, $vf1z\n" \
                     "vmul.x   $vf16, $vf16, $vf17\n" \
                     "vmul.y   $vf16, $vf16, $vf15\n" \
                     "vmul.y   $vf15, $vf15, $vf2\n" \
                     "vmul.x   $vf17, $vf17, $vf2\n" \
                     "lui      $2, 0x4580\n" \
                     "qmtc2.ni $2, $vf28\n" \
                     "vaddx.y  $vf28, $vf0, $vf28x\n" \
                     "vaddw.z  $vf26, $vf0, $vf0w\n" \
                     "vsubw.w  $vf30, $vf0, $vf0w" \
                     : \
                     : "r"(buf), "r"(tbl), "r"(mtx), "r"(arg) \
                     : "$2", "memory")
/* DEBT(REG): clobbers beyond the text: $3, proved by KeHaze_MkGifPk (52 off without it) */
#define KE_HAZE_DRAW(clip, arg, out, pos) \
    __asm__ volatile("lqc2     $vf8, 0x0(%1)\n" \
                     "vmulax.xyzw ACC, $vf4, $vf8x\n" \
                     "vmadday.xyzw ACC, $vf5, $vf8y\n" \
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n" \
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n" \
                     "vdiv     Q, $vf0w, $vf12w\n" \
                     "vwaitq\n" \
                     "vmulq.xyz $vf12, $vf12, Q\n" \
                     "vmulq.y  $vf15, $vf15, Q\n" \
                     "vmulq.xy $vf16, $vf16, Q\n" \
                     "vmulq.x  $vf17, $vf17, Q\n" \
                     "vmove.zw $vf10, $vf12\n" \
                     "vsub.x   $vf10, $vf12, $vf17\n" \
                     "vsub.y   $vf10, $vf12, $vf15\n" \
                     "vadd.x   $vf13, $vf17, $vf17\n" \
                     "vadd.y   $vf13, $vf15, $vf15\n" \
                     "vsub.xy  $vf13, $vf28, $vf13\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf0, $vf10, $vf0\n" \
                     "vsub.xy  $vf0, $vf13, $vf10\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  %0, $vi16\n" \
                     "andi     %0, %0, 0x80\n" \
                     "bnez     %0, 2f\n" \
                     "vnop\n" \
                     "vmulq.xy $vf22, $vf18, Q\n" \
                     "vmulq.xy $vf23, $vf19, Q\n" \
                     "vmulq.xy $vf31, $vf1, Q\n" \
                     "vadd.xy  $vf11, $vf11, $vf31\n" \
                     "lqc2     $vf31, 0x10(%1)\n" \
                     "vftoi0.xyzw $vf31, $vf31\n" \
                     "sqc2     $vf31, 0x70(%2)\n" \
                     "lb       $2, 0x3C(%1)\n" \
                     "andi     $2, $2, 0x1\n" \
                     "bnez     $2, 1f\n" \
                     "nop\n" \
                     "vsub.w   $vf31, $vf0, $vf0\n" \
                     "1:\n" \
                     "sqc2     $vf25, 0x0(%2)\n" \
                     "sqc2     $vf27, 0x10(%2)\n" \
                     "sqc2     $vf29, 0x20(%2)\n" \
                     "sqc2     $vf21, 0x30(%2)\n" \
                     "sqc2     $vf14, 0x40(%2)\n" \
                     "sqc2     $vf20, 0x50(%2)\n" \
                     "sqc2     $vf31, 0xA0(%2)\n" \
                     "sqc2     $vf31, 0xD0(%2)\n" \
                     "sqc2     $vf31, 0x100(%2)\n" \
                     "sqc2     $vf31, 0x130(%2)\n" \
                     "sqc2     $vf31, 0x160(%2)\n" \
                     "sqc2     $vf31, 0x190(%2)\n" \
                     "sqc2     $vf31, 0x1C0(%2)\n" \
                     "sqc2     $vf31, 0x1F0(%2)\n" \
                     "sqc2     $vf31, 0x220(%2)\n" \
                     "sqc2     $vf9, 0x240(%2)\n" \
                     "sqc2     $vf3, 0x250(%2)\n" \
                     "vftoi4.xyz $vf30, $vf12\n" \
                     "sqc2     $vf30, 0x80(%2)\n" \
                     "vsub.xy  $vf30, $vf12, $vf11\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x60(%2)\n" \
                     "vadd.xy  $vf10, $vf12, $vf15\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0xB0(%2)\n" \
                     "sqc2     $vf30, 0x230(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vadd.y   $vf30, $vf30, $vf22\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x90(%2)\n" \
                     "sqc2     $vf26, 0x210(%2)\n" \
                     "vadd.xy  $vf10, $vf12, $vf16\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0xE0(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vadd.xy  $vf30, $vf30, $vf23\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0xC0(%2)\n" \
                     "vadd.xy  $vf10, $vf12, $vf17\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0x110(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vadd.x   $vf30, $vf30, $vf22\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0xF0(%2)\n" \
                     "vadd.x   $vf10, $vf12, $vf16\n" \
                     "vsub.y   $vf10, $vf12, $vf16\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0x140(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vadd.x   $vf30, $vf30, $vf23\n" \
                     "vsub.y   $vf30, $vf30, $vf23\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x120(%2)\n" \
                     "vsub.xy  $vf10, $vf12, $vf15\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0x170(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vsub.y   $vf30, $vf30, $vf22\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x150(%2)\n" \
                     "vsub.xy  $vf10, $vf12, $vf16\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0x1A0(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vsub.xy  $vf30, $vf30, $vf23\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x180(%2)\n" \
                     "vsub.xy  $vf10, $vf12, $vf17\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0x1D0(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vsub.x   $vf30, $vf30, $vf22\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x1B0(%2)\n" \
                     "vsub.x   $vf10, $vf12, $vf16\n" \
                     "vadd.y   $vf10, $vf12, $vf16\n" \
                     "vftoi4.xyz $vf30, $vf10\n" \
                     "sqc2     $vf30, 0x200(%2)\n" \
                     "vsub.xy  $vf30, $vf10, $vf11\n" \
                     "vsub.x   $vf30, $vf30, $vf23\n" \
                     "vadd.y   $vf30, $vf30, $vf23\n" \
                     "vmulx.xy $vf26, $vf30, $vf24x\n" \
                     "sqc2     $vf26, 0x1E0(%2)\n" \
                     "sqc2     $vf12, 0x0(%3)\n" \
                     "add      %0, $0, $0\n" \
                     "2:" \
                     : "=&r"(clip) \
                     : "r"(arg), "r"(out), "r"(pos) \
                     : "$2", "$3", "memory")
#else
typedef struct KeHazeRegs {
    HazeSetup setup;        /* $vf25, $vf27, $vf29, $vf21, $vf14, $vf20, $vf9, $vf3 */
    Vu0Vec m[4];            /* $vf4-$vf7 */
    float origin[2];        /* $vf11: pixel of the picture that is texel 0 */
    float move[2];          /* $vf1 */
    float zoom[2];          /* $vf18 */
    float radius[2];        /* $vf17.x, $vf15.y */
} KeHazeRegs;

static KeHazeRegs ke_haze;

static inline void vu0m_haze_setup(const HazeSetup *setup, const Vec4 *proj, const void *m, const KeHazeArg *arg)
{
    float scale[2];
    int i;

    scale[0] = proj[0].x;
    scale[1] = proj[1].y;
    ke_haze.setup = *setup;
    vu0m_load4(ke_haze.m, m);
    ke_haze.radius[0] = arg->width;
    ke_haze.radius[1] = arg->height;
    for (i = 0; i < 2; i++) {
        ke_haze.origin[i] = setup->origin[i] * 0.0625f;
        ke_haze.move[i] = scale[i] * arg->offset[i];
        ke_haze.zoom[i] = scale[i] * arg->offset[2];
        ke_haze.radius[i] *= scale[i];
    }
}

static inline int vu0m_haze_draw(const KeHazeArg *arg, void *packet, void *pos)
{
    /* directions of the rim, with the first one again to close the fan */
    static const s8 rim[9][2] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 1, -1 }, { 0, -1 }, { -1, -1 }, { -1, 0 }, { -1, 1 }, { 0, 1 } };
    KeHazeRegs *h = &ke_haze;
    Vu0Vec *out = packet, p, v, st, color = vu0m_load(arg->color);
    float q, dx, dy, k;
    int i, flags;

    p = vu0m_xform(h->m, arg->pos[0], arg->pos[1], arg->pos[2], arg->pos[3]);
    q = vu0m_div(1.0f, p.f[3]);
    p = vu0m_scalev(p, q, 3);
    for (i = 0; i < 2; i++) {
        h->radius[i] *= q;
        h->origin[i] += h->move[i] * q;
        if (p.f[i] - h->radius[i] < 0.0f || 4096.0f - 2.0f * h->radius[i] - (p.f[i] - h->radius[i]) < 0.0f) {
            return 0x80;
        }
    }
    if (p.f[3] - 1.0f < 0.0f) {
        return 0x80;
    }
    __builtin_memcpy(&flags, &arg->offset[3], 4);
    __builtin_memcpy(out, h->setup.setupTag, 0x60);
    __builtin_memcpy(out + 0x24, h->setup.restoreTag, 0x20);
    st = vu0m_vec(0.0f, 0.0f, 1.0f, 0.0f);
    st.f[0] = (p.f[0] - h->origin[0]) * (1.0f / 1024.0f);
    st.f[1] = (p.f[1] - h->origin[1]) * (1.0f / 1024.0f);
    color = vu0m_ftoiv(color, 0, 4);
    v = vu0m_ftoiv(p, 4, 3);
    v.i[3] = 0;
    out[6] = st;
    out[7] = color;
    out[8] = v;
    if (!(flags & 1)) {
        color.i[3] = 0;
    }
    for (i = 0, out += 9; i < 9; i++, out += 3) {
        k = rim[i][0] && rim[i][1] ? 0.70710676f : 1.0f; /* 45 degrees */
        dx = rim[i][0] * k;
        dy = rim[i][1] * k;
        v = p;
        v.f[0] += dx * h->radius[0];
        v.f[1] += dy * h->radius[1];
        st.f[0] = (v.f[0] - h->origin[0] + dx * h->zoom[0] * q) * (1.0f / 1024.0f);
        st.f[1] = (v.f[1] - h->origin[1] + dy * h->zoom[1] * q) * (1.0f / 1024.0f);
        v = vu0m_ftoiv(v, 4, 3);
        v.i[3] = 0;
        out[0] = st;
        out[1] = color;
        out[2] = v;
    }
    vu0m_store(pos, p);
    return 0;
}

#define KE_HAZE_SETUP(buf, proj, m, arg) vu0m_haze_setup(buf, (const Vec4 *)(proj), m, arg)
#define KE_HAZE_DRAW(clip, arg, out, pos) ((clip) = vu0m_haze_draw(arg, out, pos))
#endif

#endif
