#include "p6_overlay.h"
#include "vu0.h"

extern unsigned char *D_01B00048;
extern float D_01B00A40[][4], D_01B00A80[][4], FAN_OFFSET_Y;
extern void *Sg_GetDBuffDC(int *);
extern void op_packet_add_ot_model(void *, int, int, int);

typedef struct {
    unsigned long frame;
    u8 pad08[0x170 - 8];
} DrawEnvironment;

typedef struct {
    u8 pad00[0x60];
    DrawEnvironment draw[2];
} DoubleBuffer;

typedef union {
    u_long128 ul128;
    unsigned long ul64[2];
    unsigned int ui32[4];
} FanQw;

typedef struct {
    u8 pad[36];
    EgoFloat4 *points[2];
    u16 count[2];
} PointLists;
typedef struct {
    EgoNode node;
    PointLists *lists;
    u16 radius;
} FanNode;
typedef struct {
    EgoFloat4 position, color;
    u8 pad20[8];
    float (*projection)[4];
    int depth;
    EgoFloat4 offset;
    unsigned long texture;
    float dimensions[2];
    float center[4];
    float (*view)[4];
    u8 *packet;
    u8 clipped;
} FanParams;


/* DEBT(FAKE): FAN_SETUP, FAN_PROJECT and FAN_EMIT reproduce handwritten VU0 blocks.
 * Load the view scale, the projection matrix and the fan parameters, then scale the axis and diagonal
 * spokes of the fan and their texture steps.  $v0 is the scratch register for the two constants
 * (DEBT(REG): named outright; as an operand it is not allocated to $v0). */
#define FAN_SETUP(view, proj, p) \
    __asm__ volatile( \
        "lqc2 $vf2, 0(%1)\n\t" \
        "lqc2 $vf31, 16(%1)\n\t" \
        "vadd.y $vf2, $vf0, $vf31\n\t" \
        "lqc2 $vf24, 64(%2)\n\t" \
        "vdiv Q, $vf0w, $vf24z\n\t" \
        "lqc2 $vf4, 0(%0)\n\t" \
        "lqc2 $vf5, 16(%0)\n\t" \
        "lqc2 $vf6, 32(%0)\n\t" \
        "lqc2 $vf7, 48(%0)\n\t" \
        "lqc2 $vf11, 80(%2)\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf24, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf24w\n\t" \
        "vmove.x $vf15, $vf0\n\t" \
        "vaddw.y $vf15, $vf0, $vf11w\n\t" \
        "vaddz.x $vf17, $vf0, $vf11z\n\t" \
        "vmove.y $vf17, $vf0\n\t" \
        "li $2, 0x3f3504f33f3504f3\n\t" \
        "qmtc2 $2, $vf16\n\t" \
        "vaddq.y $vf24, $vf0, Q\n\t" \
        "vmul.xy $vf16, $vf16, $vf2\n\t" \
        "lqc2 $vf1, 48(%2)\n\t" \
        "vmul.xy $vf1, $vf2, $vf1\n\t" \
        "vmulz.xy $vf18, $vf2, $vf1z\n\t" \
        "vmulz.xy $vf19, $vf16, $vf1z\n\t" \
        "vmul.x $vf16, $vf16, $vf17\n\t" \
        "vmul.y $vf16, $vf16, $vf15\n\t" \
        "vmul.y $vf15, $vf15, $vf2\n\t" \
        "vmul.x $vf17, $vf17, $vf2\n\t" \
        "li $2, 0x45800000\n\t" \
        "qmtc2 $2, $vf28\n\t" \
        "vaddx.y $vf28, $vf0, $vf28x\n\t" \
        "vaddw.z $vf26, $vf0, $vf0w\n\t" \
        : : "r"(proj), "r"(view), "r"(p) : "$2", "memory")

/* Project the centre, scale the spokes by 1/w and test the bounding box against the guard band. */
#define FAN_PROJECT(p) \
    __asm__ volatile( \
        "lqc2 $vf8, 0(%0)\n\t" \
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t" \
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t" \
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t" \
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n\t" \
        "vdiv Q, $vf0w, $vf12w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf12, $vf12, Q\n\t" \
        "vmulq.y $vf15, $vf15, Q\n\t" \
        "vmulq.xy $vf16, $vf16, Q\n\t" \
        "vmulq.x $vf17, $vf17, Q\n\t" \
        "vmove.zw $vf10, $vf12\n\t" \
        "vsub.x $vf10, $vf12, $vf17\n\t" \
        "vsub.y $vf10, $vf12, $vf15\n\t" \
        "vadd.x $vf13, $vf17, $vf17\n\t" \
        "vadd.y $vf13, $vf15, $vf15\n\t" \
        "vsub.xy $vf13, $vf28, $vf13\n\t" \
        "ctc2 $0, $vi16\n\t" \
        "vsub.xyw $vf0, $vf10, $vf0\n\t" \
        "vsub.xy $vf0, $vf13, $vf10\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        : : "r"(p) : "memory")

/* Write colour, the centre and the eight rim vertices with their texture coordinates. */
#define FAN_EMIT(p, fan, depth) \
    __asm__ volatile( \
        "vmulq.xy $vf22, $vf18, Q\n\t" \
        "vmulq.xy $vf23, $vf19, Q\n\t" \
        "vmulq.xy $vf31, $vf1, Q\n\t" \
        "vadd.xy $vf11, $vf11, $vf31\n\t" \
        "lqc2 $vf31, 16(%0)\n\t" \
        "vftoi0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, 16(%1)\n\t" \
        "vsub.w $vf31, $vf0, $vf0\n\t" \
        "sqc2 $vf31, 64(%1)\n\t" \
        "sqc2 $vf31, 112(%1)\n\t" \
        "sqc2 $vf31, 160(%1)\n\t" \
        "sqc2 $vf31, 208(%1)\n\t" \
        "sqc2 $vf31, 256(%1)\n\t" \
        "sqc2 $vf31, 304(%1)\n\t" \
        "sqc2 $vf31, 352(%1)\n\t" \
        "sqc2 $vf31, 400(%1)\n\t" \
        "sqc2 $vf31, 448(%1)\n\t" \
        "vftoi4.xyzw $vf30, $vf12\n\t" \
        "sqc2 $vf30, 48(%1)\n\t" \
        "vsub.xy $vf30, $vf12, $vf11\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 32(%1)\n\t" \
        "vadd.xy $vf10, $vf12, $vf15\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 96(%1)\n\t" \
        "sqc2 $vf30, 480(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vadd.y $vf30, $vf30, $vf22\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 80(%1)\n\t" \
        "sqc2 $vf26, 464(%1)\n\t" \
        "vadd.xy $vf10, $vf12, $vf16\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 144(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vadd.xy $vf30, $vf30, $vf23\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 128(%1)\n\t" \
        "vadd.xy $vf10, $vf12, $vf17\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 192(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vadd.x $vf30, $vf30, $vf22\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 176(%1)\n\t" \
        "vadd.x $vf10, $vf12, $vf16\n\t" \
        "vsub.y $vf10, $vf12, $vf16\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 240(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vadd.x $vf30, $vf30, $vf23\n\t" \
        "vsub.y $vf30, $vf30, $vf23\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 224(%1)\n\t" \
        "vsub.xy $vf10, $vf12, $vf15\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 288(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vsub.y $vf30, $vf30, $vf22\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 272(%1)\n\t" \
        "vsub.xy $vf10, $vf12, $vf16\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 336(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vsub.xy $vf30, $vf30, $vf23\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 320(%1)\n\t" \
        "vsub.xy $vf10, $vf12, $vf17\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 384(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vsub.x $vf30, $vf30, $vf22\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 368(%1)\n\t" \
        "vsub.x $vf10, $vf12, $vf16\n\t" \
        "vadd.y $vf10, $vf12, $vf16\n\t" \
        "vftoi4.xyzw $vf30, $vf10\n\t" \
        "sqc2 $vf30, 432(%1)\n\t" \
        "vsub.xy $vf30, $vf10, $vf11\n\t" \
        "vsub.x $vf30, $vf30, $vf23\n\t" \
        "vadd.y $vf30, $vf30, $vf23\n\t" \
        "vmul.xy $vf26, $vf30, $vf24\n\t" \
        "sqc2 $vf26, 416(%1)\n\t" \
        "sqc2 $vf12, 0(%2)\n\t" \
        : : "r"(p), "r"(fan), "r"(depth) : "memory")

void DRAW_FAN(EgoIter *it)
{
    float local[4][4] __attribute__((aligned(16)));
    float projection[4][4] __attribute__((aligned(16)));
    FanParams p;
    int depth[4] __attribute__((aligned(16)));
    EgoNode *parent = it->cur, *child;
    FanNode *node;
    int group, i, db;
    DoubleBuffer *env;
    unsigned long frame;
    if (parent->mark == it->mark) {
        it->done = 0;
    } else {
        for (child = parent->last; child != parent;) {
            it->cur = child;
            child = child->prev;
            it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
        }
        it->cur = parent;
        parent->mark = it->mark;
        it->done = 1;
    }
    if (!(it->done & 1)) return;
    node = (FanNode *)it->cur;
    local[0][1] = 0.0f;
    local[0][2] = 0.0f;
    local[0][3] = 0.0f;
    local[1][0] = 0.0f;
    local[1][2] = 0.0f;
    local[1][3] = 0.0f;
    local[2][0] = 0.0f;
    local[2][1] = 0.0f;
    local[2][3] = 0.0f;
    p.color.x = 160.0f;
    p.color.z = p.color.y = 126.0f;
    p.color.w = 128.0f;
    p.view = p.projection = D_01B00A80;
    p.center[2] = p.center[3] = (float)node->radius;
    p.center[0] = 1791.5f;
    p.center[1] = 1839.5f;
    p.dimensions[0] = 512.0f;
    p.dimensions[1] = 256.0f;
    env = Sg_GetDBuffDC(&db);
    p.offset.x = 0;
    p.offset.y = FAN_OFFSET_Y;
    p.offset.z = 0;
    frame = (env->draw + (((u32)db + 1) & 1))->frame;
    p.texture = ((frame & 511) << 5) | (((frame >> 16) & 63) << 14) | (((frame >> 24) & 63) << 20) |
        (9UL << 26) | (8UL << 30);
    p.clipped = 0;
    for (group = 0; group < 2; group++) {
        EgoFloat4 *point = node->lists->points[group];
        for (i = 0; i < node->lists->count[group]; i++, point++) {
            u8 *base, *fan;
            int flags;
            int z;
            int *dp;
            sceVu0ApplyMatrix(local[3], D_01B00A40, point);
            sceVu0CopyVector(&p.position, local[3]);
            local[0][0] = local[1][1] = local[2][2] = 1.0f;
            sceVu0MulMatrix(projection, D_01B00A80, local);
            base = D_01B00048;
            FAN_SETUP(p.view, p.projection, &p);
            fan = base + 112;
            p.packet = fan;
            FAN_PROJECT(&p);
            /* DEBT(FAKE): Extra uses keep the depth buffer in s5 and the count offset in s6
             * while preserving the point cursor, index and next group across the packet call. */
            __asm__("" : : "r"(depth), "r"(group + 1), "r"(local[3]), "r"(point), "r"(i));
            __asm__ volatile("cfc2 %0, $vi16" : "=r"(flags));
            /* DEBT(FAKE): the address of depth is taken before the branch and copied inside it; the original
             * block computed it unconditionally, which is what lets it be hoisted out of the loop. */
            dp = depth;
            flags &= 0x80;
            if (flags == 0) {
                int *dp2 = dp;
                FAN_EMIT(&p, fan, dp2);
                /* DEBT(FAKE): flags is also an input so that it stays live across the block; otherwise the
                 * second mask below is copied into the delay slot of the branch around it. */
                __asm__ volatile("add %0, $0, $0" : "=r"(flags) : "0"(flags));
            }
            __asm__ volatile("andi %0, %0, 0x80" : "+r"(flags));
            if (!flags) {
                z = depth[2];
                ((FanQw *)base)[7].ul64[0] = 0x302ec0000000800aUL;
                p.packet = base + 608;
                ((FanQw *)fan)->ul64[1] = 0x421;
                p.depth = z;
                flags = 1;
            } else {
                flags = 0;
            }
            if (flags) {
                unsigned long *start = (unsigned long *)D_01B00048;
                unsigned long *tag;
                u8 *end = p.packet;
                start[2] = 0x1000000000008005UL;
                tag = start + 2;
                D_01B00048 = end;
                p.packet = (u8 *)tag;
                tag[1] = 14;
                tag[2] = p.texture;
                tag[3] = 6;
                tag[4] = 0x71001;
                tag[5] = 71;
                tag[6] = 68;
                tag[7] = 66;
                tag[8] = 0x067c017fc01aUL;
                tag[9] = 8;
                tag[10] = 97;
                tag[11] = 20;
                op_packet_add_ot_model(start, (u32)(end - (u8 *)start) >> 4, p.depth / 12288, 0);
            }
        }
    }
}
