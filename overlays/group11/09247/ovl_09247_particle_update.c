#include "vu0.h"

typedef struct {
    u8 pad00[0xA0];
    float mtx[16];      /* 0xA0 */
    u8 padE0[0x50];
    float vec130[3];    /* 0x130 */
    float f13C;         /* 0x13C */
} Transform;

typedef struct EffectNode EffectNode;
typedef struct { EffectNode *node; u8 dirty, tick; } Update;
typedef struct { u8 pad[0x1C]; void (*update)(Update *); } Vtable;

struct EffectNode {
    Vtable *vt;
    u8 pad04[4];
    EffectNode *next;
    u8 pad0C[4];
    EffectNode *child;
    u8 pad14[6];
    u8 tick;
    u8 pad1B[5];
    float pos20[4];     /* 0x20 */
    float col30[4];     /* 0x30 */
    float dst40[4];     /* 0x40 */
    float color[4];
    Transform *owner;  /* 0x60 */
    void *mgr;          /* 0x64 */
    u8 pad58[8];        /* 0x68 */
    u8 pobj[0x60];      /* 0x70 */
    float scaleOut[4];       /* 0xD0 */
    u16 red;            /* 0xE0 */
    u16 green;            /* 0xE2 */
    u16 blue;            /* 0xE4 */
    u16 alpha;            /* 0xE6 */
    u8 padE8[8];        /* 0xE8 */
    void *effect;          /* 0xF0 */
    s16 remaining;            /* 0xF4 */
    s16 duration;            /* 0xF6 */
    u32 flags;          /* 0xF8 */
    int delay;          /* 0xFC */
    void *w100;          /* 0x100 */
    void *parameter;            /* 0x104 */
    EffectNode *modulator;          /* 0x108 */
};

extern void *D_006A3924;
extern float D_006A3930[16];
extern float D_006A3970[16];
extern float D_006A39B0[16];
extern float D_006A3A70[16];
extern float D_006A3AB0[16];
extern float D_006A3BB0[4];
extern int D_006A3BC4;
extern int D_006A3BCC;
extern int D_01B00048;

extern void func_002DD0B0(float *, float *);
extern void func_002DD0C0(float *, float *);
extern void func_002DD068(float *, float *, float);
extern void func_002DD050(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern int func_00267FA0(void *, int);
extern void func_00267530(void *);
extern void func_01B04618(void *);
extern void func_00268610(void *, void *, void *);

void func_01B04280(Update *ctx)
{
    EffectNode *o = ctx->node;
    float scale[4];
    volatile int framePair[4];
    u8 *pobj = o->pobj;
    EffectNode *msg[1];

    if (o->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        EffectNode *child = o->child;
        while (child != o) {
            ctx->node = child;
            child = child->next;
            ctx->node->vt->update(ctx);
        }
        ctx->node = o;
        o->tick = ctx->tick;
        ctx->dirty = 1;
    }
    if (!(ctx->dirty & 1)) {
        return;
    }
    if (o->flags & 2) {
        return;
    }
    if (o->delay > 0) {
        if (D_006A3BC4 == 0) {
            o->delay--;
        }
        return;
    }
    if (D_006A3BC4 == 0) {
        u32 flags = o->flags;
        if (flags & 1) {
            /* DEBT(REG): retain the original VU interpolation operands. */
            /* DEBT(REG): Keep frames in $5 for the assignment to framePair[0]. */
            register int frames __asm__("$5") = o->remaining;
            /* DEBT(REG): Keep end in $3 for the VU0_LQC2_INPUTS operands. */
            register float *end __asm__("$3") = o->dst40;
            /* DEBT(REG): Keep color in $6 for the VU0_LQC2_INPUTS operands. */
            register float *color __asm__("$6") = o->color;
            u16 previous = (u16)o->remaining;
            /* DEBT(REG): Keep start in $4 for the VU0_LQC2_INPUTS operands. */
            register float *start __asm__("$4") = o->col30;
            /* DEBT(ORDER): Require previous at this point to constrain instruction scheduling. */
            __asm__ volatile("" : : "r"(previous));
            framePair[0] = frames;
            framePair[1] = o->duration;
            VU0_LQC2_INPUTS(31, color, start, end);
            VU0_OP("vitof0.xyzw $vf31xyzw, $vf31xyzw");
            VU0_OP("vdiv Q, $vf31x, $vf31y");
            VU0_LQC2(30, 0, start);
            VU0_LQC2(29, 0, end);
            VU0_OP("vsub.xyzw $vf30xyzw, $vf30xyzw, $vf29xyzw");
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyzw $vf30xyzw, $vf30xyzw, Q");
            VU0_OP("vadd.xyzw $vf29xyzw, $vf29xyzw, $vf30xyzw");
            VU0_OP("vftoi12.xyzw $vf29xyzw, $vf29xyzw");
            VU0_OP("vitof0.xyzw $vf29, $vf29");
            VU0_SQC2(29, 0, color);
            if (frames == 0) {
                o->flags &= ~1U;
            }
            o->remaining = previous - 1;
        }
    }
    o->red = (int)(o->color[0] * o->modulator->pos20[0]);
    o->green = (int)(o->color[1] * o->modulator->pos20[1]);
    o->blue = (int)(o->color[2] * o->modulator->pos20[2]);
    o->alpha = (int)(o->color[3] * o->modulator->pos20[3]);
    D_006A3BB0[0] = 1.0f;
    D_006A3BB0[1] = 1.0f;
    D_006A3BB0[2] = 1.0f;
    D_006A3BB0[3] = 1.0f;
    func_002DD0B0(scale, o->pos20);
    func_002DD0C0(D_006A3930, o->owner->mtx);
    func_002DD068(&D_006A3930[0], &D_006A3930[0], scale[0]);
    func_002DD068(&D_006A3930[4], &D_006A3930[4], scale[1]);
    func_002DD068(&D_006A3930[8], &D_006A3930[8], scale[2]);
    {
        Transform *owner = o->owner;
        float f = owner->f13C;
        int bits;
        VU0_LQC2(31, 0, scale);
        VU0_LQC2(29, 0, scale);
        /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for bits, f. */
        MIPS_MFC1(bits, f);
        VU0_QMTC2(30, bits);
        VU0_OP("vmulx.xyz $vf29xyz, $vf31xyz, $vf30x");
        VU0_SQC2(29, 0, scale);
        func_002DD050(scale, scale, owner->vec130);
    }
    scale[3] = 1.0f;
    func_002DD0B0(o->scaleOut, scale);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3BCC = D_01B00048;
    D_006A3924 = o->mgr;
    if (func_00267FA0(pobj, 48) != 0) {
        D_006A3924 = o->mgr;
        func_00267530(pobj);
        msg[0] = o;
        func_01B04618(msg);
        o->flags |= 4U;
    }
    D_01B00048 = D_006A3BCC;
    if (D_006A3BC4 == 0 && o->effect != 0) {
        func_00268610(pobj, o->effect, o->parameter);
    }
}
