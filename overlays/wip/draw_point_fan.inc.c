#include "../p6_overlay.h"
#include "vu0.h"

extern unsigned char *D_01B00048;
extern float D_01B00A40[][4], D_01B00A80[][4], FAN_OFFSET_Y;
extern void *Sg_GetDBuffDC(int *);
extern void func_002B2AD8(void *, int, int, int);

typedef struct {
    unsigned long frame;
    u8 pad08[0x170 - 8];
} DrawEnvironment;

typedef struct {
    u8 pad00[0x60];
    DrawEnvironment draw[2];
} DoubleBuffer;

typedef struct {
    u8 pad[36];
    P6Vec *points[2];
    u16 count[2];
} PointLists;
typedef struct {
    P6Node node;
    PointLists *lists;
    u16 radius;
} FanNode;
typedef struct {
    P6Vec position, color;
    u8 pad20[8];
    float (*projection)[4];
    int depth;
    P6Vec offset;
    unsigned long texture;
    float dimensions[2];
    float center[4];
    float (*view)[4];
} FanParams;

void DRAW_FAN(P6Iter *it)
{
    float local[4][4] __attribute__((aligned(16)));
    float projection[4][4] __attribute__((aligned(16)));
    FanParams p;
    P6Node *parent = it->cur, *child;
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
            it->cur->vt->fn[7](it);
        }
        it->cur = parent;
        parent->mark = it->mark;
        it->done = 1;
    }
    if (!(it->done & 1)) return;
    node = (FanNode *)it->cur;
    p.color.x = 160.0f;
    p.color.y = p.color.z = 126.0f;
    p.color.w = 128.0f;
    p.center[0] = 1791.5f;
    p.center[1] = 1839.5f;
    p.center[2] = p.center[3] = (float)node->radius;
    p.dimensions[0] = 512.0f;
    p.dimensions[1] = 256.0f;
    p.view = p.projection = D_01B00A80;
    local[0][1] = 0.0f;
    local[0][2] = 0.0f;
    local[0][3] = 0.0f;
    local[1][0] = 0.0f;
    local[1][2] = 0.0f;
    local[1][3] = 0.0f;
    local[2][0] = 0.0f;
    local[2][1] = 0.0f;
    local[2][3] = 0.0f;
    env = Sg_GetDBuffDC(&db);
    p.offset.x = 0;
    p.offset.y = FAN_OFFSET_Y;
    p.offset.z = 0;
    frame = (env->draw + (((u32)db + 1) & 1))->frame;
    p.texture = 0x224000000UL | ((frame & 511) << 5) |
        (((frame >> 16) & 63) << 14) | (((frame >> 24) & 63) << 20);
    for (group = 0; group < 2; group++) {
        P6Vec *point = node->lists->points[group];
        for (i = 0; i < node->lists->count[group]; i++, point++) {
            u8 *base, *fan;
            int flags, depth[4] __attribute__((aligned(16)));
            local[0][0] = local[1][1] = local[2][2] = 1.0f;
            func_002DCE08(local[3], D_01B00A40, point);
            func_002DD0B0(&p.position, local[3]);
            func_002DCE38(projection, D_01B00A80, local);
            base = D_01B00048;
            fan = base + 112;
            VU0_LQC2(2, 0, p.view);
            VU0_LQC2(31, 16, p.view);
            VU0_OP("vadd.y $vf2, $vf0, $vf31");
            VU0_LQC2(24, 64, &p);
            VU0_OP("vdiv Q, $vf0w, $vf24z");
            VU0_LQC2(4, 0, p.projection);
            VU0_LQC2(5, 16, p.projection);
            VU0_LQC2(6, 32, p.projection);
            VU0_LQC2(7, 48, p.projection);
            VU0_LQC2(11, 80, &p);
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf24, $vf0, Q");
            VU0_OP("vdiv Q, $vf0w, $vf24w");
            VU0_OP("vmove.x $vf15, $vf0");
            VU0_OP("vaddw.y $vf15, $vf0, $vf11w");
            VU0_OP("vaddz.x $vf17, $vf0, $vf11z");
            VU0_OP("vmove.y $vf17, $vf0");
            VU0_QMTC2(16, 0x3f3504f33f3504f3UL);
            VU0_OP("vaddq.y $vf24, $vf0, Q");
            VU0_OP("vmul.xy $vf16, $vf16, $vf2");
            VU0_LQC2(1, 48, &p);
            VU0_OP("vmul.xy $vf1, $vf2, $vf1");
            VU0_OP("vmulz.xy $vf18, $vf2, $vf1z");
            VU0_OP("vmulz.xy $vf19, $vf16, $vf1z");
            VU0_OP("vmul.x $vf16, $vf16, $vf17");
            VU0_OP("vmul.y $vf16, $vf16, $vf15");
            VU0_OP("vmul.y $vf15, $vf15, $vf2");
            VU0_OP("vmul.x $vf17, $vf17, $vf2");
            VU0_QMTC2(28, 0x45800000);
            VU0_OP("vaddx.y $vf28, $vf0, $vf28x");
            VU0_OP("vaddw.z $vf26, $vf0, $vf0w");
            VU0_LQC2(8, 0, &p);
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
            VU0_CTC2(16, 0);
            VU0_OP("vsub.xyw $vf0, $vf10, $vf0");
            VU0_OP("vsub.xy $vf0, $vf13, $vf10");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_CFC2(flags, 16);
            if (flags & 0x80) continue;
            VU0_OP("vmulq.xy $vf22, $vf18, Q");
            VU0_OP("vmulq.xy $vf23, $vf19, Q");
            VU0_OP("vmulq.xy $vf31, $vf1, Q");
            VU0_OP("vadd.xy $vf11, $vf11, $vf31");
            VU0_LQC2(31, 16, &p);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_SQC2(31, 16, fan);
            VU0_OP("vsub.w $vf31, $vf0, $vf0");
            VU0_SQC2(31, 64, fan);
            VU0_SQC2(31, 112, fan);
            VU0_SQC2(31, 160, fan);
            VU0_SQC2(31, 208, fan);
            VU0_SQC2(31, 256, fan);
            VU0_SQC2(31, 304, fan);
            VU0_SQC2(31, 352, fan);
            VU0_SQC2(31, 400, fan);
            VU0_SQC2(31, 448, fan);
            VU0_OP("vftoi4.xyzw $vf30, $vf12");
            VU0_SQC2(30, 48, fan);
            VU0_OP("vsub.xy $vf30, $vf12, $vf11");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 32, fan);
            VU0_OP("vadd.xy $vf10, $vf12, $vf15");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 96, fan);
            VU0_SQC2(30, 480, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vadd.y $vf30, $vf30, $vf22");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 80, fan);
            VU0_SQC2(26, 464, fan);
            VU0_OP("vadd.xy $vf10, $vf12, $vf16");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 144, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vadd.xy $vf30, $vf30, $vf23");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 128, fan);
            VU0_OP("vadd.xy $vf10, $vf12, $vf17");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 192, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vadd.x $vf30, $vf30, $vf22");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 176, fan);
            VU0_OP("vadd.x $vf10, $vf12, $vf16");
            VU0_OP("vsub.y $vf10, $vf12, $vf16");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 240, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vadd.x $vf30, $vf30, $vf23");
            VU0_OP("vsub.y $vf30, $vf30, $vf23");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 224, fan);
            VU0_OP("vsub.xy $vf10, $vf12, $vf15");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 288, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vsub.y $vf30, $vf30, $vf22");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 272, fan);
            VU0_OP("vsub.xy $vf10, $vf12, $vf16");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 336, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vsub.xy $vf30, $vf30, $vf23");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 320, fan);
            VU0_OP("vsub.xy $vf10, $vf12, $vf17");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 384, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vsub.x $vf30, $vf30, $vf22");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 368, fan);
            VU0_OP("vsub.x $vf10, $vf12, $vf16");
            VU0_OP("vadd.y $vf10, $vf12, $vf16");
            VU0_OP("vftoi4.xyzw $vf30, $vf10");
            VU0_SQC2(30, 432, fan);
            VU0_OP("vsub.xy $vf30, $vf10, $vf11");
            VU0_OP("vsub.x $vf30, $vf30, $vf23");
            VU0_OP("vadd.y $vf30, $vf30, $vf23");
            VU0_OP("vmul.xy $vf26, $vf30, $vf24");
            VU0_SQC2(26, 416, fan);
            VU0_SQC2(12, 0, depth);
            *(unsigned long *)fan = 0x302ec0000000800aUL;
            *(unsigned long *)(fan + 8) = 0x421;
            {
                unsigned long *tag = (unsigned long *)(D_01B00048 + 16);
                u8 *end = base + 608;
                tag[0] = 0x1000000000008005UL;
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
                base = D_01B00048;
                D_01B00048 = end;
                func_002B2AD8(base, (u32)(end - base) >> 4, depth[2] / 12288, 0);
            }
        }
    }
}
