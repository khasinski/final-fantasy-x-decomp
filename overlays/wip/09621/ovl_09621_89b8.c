#include "common.h"
#include "effect_resource_nodes.h"
#include "transform_node_init.h"
#include "vector_ops.h"

typedef float Vec[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode;

typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2C[4];
} RotationNode;

typedef struct {
    u8 pad00[0x20];
    Vec position;
    Vec offset;
    u8 pad40[0x10];
} PositionNode;

typedef struct {
    u8 pad00[0x150];
    s32 source;
    s32 mode;
    u8 pad158[8];
} LinkNode;

typedef struct {
    u8 pad00[0xE8];
    u32 flags;
    u8 padEC[0x14];
} EffectNode;

typedef struct {
    u8 pad00[0x30];
    float color[4];
    u8 pad40[0x20];
    float scale[4];
    u8 pad70[0x80];
} Blur;

typedef struct {
    u8 pad00[0x20];
    float color[4];
    float target[4];
    u8 pad40[0x20];
} Fade;

typedef struct {
    u8 pad00[0x28];
    s32 state;
    u8 pad2C[0x24];
} Follower;

typedef struct {
    u8 pad00[0x60];
    s32 state;
    u8 pad64[0x1FEC];
} Spawner;

typedef struct {
    u8 pad00[0x1C];
    s32 delay;
    u8 pad20[4];
} Spark;

typedef struct {
    u8 pad00[0x58];
    s32 source;
} Actor;

typedef struct {
    u8 pad00[0x18];
    u32 stage;
    s32 tick;
    s32 delay;
    u8 pad24[0xC];
    u8 camera[0x20];
    u8 beams[8][0xA0];
    s32 beamCount;
    u8 pad554[0x1C];
    Actor *actor;
    u8 pad574[0xC];
    VectorNode position;
    VectorNode scale;
    VectorNode glowScale;
    VectorNode bodyPosition;
    VectorNode bodyScale;
    RotationNode bodyRotation;
    LinkNode leftLink;
    LinkNode rightLink;
    PositionNode left;
    PositionNode right;
    EffectNode leftEffect;
    EffectNode rightEffect;
    EffectNode bodyEffect;
    ComponentTransformNode leftTransform;
    ComponentTransformNode rightTransform;
    ComponentTransformNode effectTransform;
    ComponentTransformNode bodyTransform;
    Blur blur;
    Fade fade;
    ResourceNode sound;
    ResourceNode chime;
    void *pulseTarget;
    u8 pad1404[0xC];
    Follower follower;
    Spawner spawner;
    u8 burst[0x520];
    Spark sparks[1];
} Work;

typedef struct {
    void *task;
    Work *work;
} Task;

typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs;

typedef union {
    struct { void *object; void *parent; void *source; void *link; u8 active; } camera;
    struct { void *object; void *parent; } init;
    struct { void *object; void *value; } pair;
    struct { void *object; int value; } word;
    struct { void *object; float rate; int mode; } fade;
    struct { void *object; int mode; float rate; float scale; } blur;
    struct { void *object; void *color; float rate; int mode; } tint;
    struct { void *object; void *parent; void *a; void *b; void *c; } link;
    ComponentTransformInit transform;
    AnimationNodeInit effect;
    ResourceNodeInit resource;
    struct { Vec position; Vec sum; Vec origin; } center;
    struct { Vec pad[2]; PulseArgs args; } pulse;
} Args;

extern u8 D_01B00BB0[], D_01B00BF0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B008E0[],
    D_01B007C8[];
extern u8 D_01B00C60[];
extern void *D_01B007BC;
extern void *D_01B17EB4;
extern u8 D_01B17E88[];
extern struct Oef2Hdr *D_01B0070C, *D_01B00708;
extern int D_01B007C0;
extern u32 D_01B00D38;
extern Vec D_01B00900, D_01B00D10;

extern void func_001B5810(int, int);
extern void func_001B72F0(int, void *);
extern int func_001CE920(int);
extern void func_00293F10(int);
extern void func_002D02E8(struct Oef2Hdr *, int, int, int);
extern int func_002D0570(int);
extern void func_002DD0B0(void *, void *);
extern void func_01B06C08(void *, void *, void *);
extern void func_01B06F40(void *, void *);
extern void func_01B07438(void *, void *, void *);
extern void func_01B08700(void *, void *, void *, void *);
extern void func_01B0A090(void *);
extern void func_01B0A660(void *);
extern void func_01B0A750(void *);
extern void func_01B0A958(void *);
extern void func_01B0A9A8(void *);
extern void func_01B0AA80(void *);
extern void func_01B0ABA0(void *);
extern void func_01B0B1A0(void *);
extern void func_01B0B220(void *);
extern void func_01B0B758(void *);
extern void func_01B0BAC8(void *);
extern void func_01B0BBD8(void *);
extern void func_01B0BD18(void *);
extern void func_01B0D4C0(void *);
extern void func_01B0D6B8(void *);
extern void func_01B0DA00(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(void *);
extern void func_01B143C8(void *);
extern void func_01B15240(void *);
extern void func_01B15278(void *);
extern void func_01B15A40(void *);
extern void func_01B15AE8(void *);
extern void func_01B15B38(void *);
extern void func_01B15C40(void *);
extern void func_01B16B40(void *);

/* DEBT(FAKE): the release words at 0x60 and, after them, the slots the original's register allocator spills to */
enum { SLOT_TASK = 13, SLOT_SOUND, SLOT_RIGHT, SLOT_LEFT_TRANSFORM, SLOT_RESULT, SLOT_RELEASE, SLOT_BLUR, SLOT_POSITION, SLOT_COUNT };
/* DEBT(FAKE): volatile read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define SEQ() __asm__ volatile("")
/* DEBT(ORDER): makes x opaque so the compiler keeps it in its own register */
#define HIDE(x) __asm__("" : "+r"(x))
/* DEBT(ORDER): assigns v to x through an empty asm statement, so no other copy of v is reused for x */
#define LET(x, v) __asm__("" : "=r"(x) : "0"(v))

void func_01B089B8(Task *task)
{
    Vec v;
    Args a;
    void *r[SLOT_COUNT];
    Work *w;
    int i;

    r[SLOT_TASK] = task;
    w = task->work;

again:
    switch (w->stage) {
    case 0: {
        /* DEBT(REG): argument block, parent and node pointers pinned to the registers of the original */
        register Args *p __asm__("$16");
        register u8 *parent __asm__("$17");
        register VectorNode *bodyPosition __asm__("$22");
        register RotationNode *bodyRotation __asm__("$18");
        register VectorNode *bodyScale __asm__("$21");
        register ComponentTransformNode *bodyTransform __asm__("$20");
        register u8 *componentData __asm__("$19");
        register u8 *target __asm__("$18");
        void *source;
        u32 stage;

        source = D_01B007BC;
        parent = D_01B00BB0;
        p = &a;
        HIDE(p);
        HIDE(parent);
        p->camera.parent = parent;
        bodyRotation = &w->bodyRotation;
        a.camera.object = w->camera;
        a.camera.source = source;
        a.camera.link = 0;
        bodyPosition = &w->bodyPosition;
        a.camera.active = 0;
        bodyScale = &w->bodyScale;
        bodyTransform = &w->bodyTransform;
        func_01B0BAC8(p);
        r[SLOT_SOUND] = &w->sound;
        a.init.object = bodyPosition;
        p->init.parent = parent;
        func_01B10B58(p);
        a.pair.object = w->actor;
        a.pair.value = w->bodyPosition.value;
        func_01B0DA00(p);
        a.init.object = bodyRotation;
        w->bodyPosition.value[3] = 1.0f;
        p->init.parent = parent;
        func_01B116C0(p);
        w->bodyRotation.angles[0] = 0;
        w->bodyRotation.angles[2] = 0;
        SEQ();
        w->bodyRotation.angles[1] = 0x10000;
        a.init.object = bodyScale;
        p->init.parent = parent;
        func_01B10B58(p);
        a.pair.object = w->actor;
        a.pair.value = w->bodyScale.value;
        func_01B0D4C0(p);
        componentData = D_01B00970;
        a.transform.rotation = bodyRotation;
        a.transform.object = bodyTransform;
        SEQ();
        a.transform.position = bodyPosition;
        a.transform.scale = bodyScale;
        p->transform.parent = parent;
        p->transform.componentData = componentData;
        func_01B12B10(p);
        a.pair.object = w->actor;
        a.pair.value = bodyTransform;
        func_01B0D6B8(p);
        a.link.b = D_01B00940;
        a.link.object = &w->rightLink;
        a.link.c = D_01B00910;
        p->link.parent = parent;
        target = D_01B008E0;
        p->link.a = target;
        func_01B143C8(p);
        {
            Actor *actor = w->actor;

            w->rightLink.source = actor->source;
            w->rightLink.mode = 70;
        }
        a.init.object = &w->fade;
        p->init.parent = D_01B00BF0;
        func_01B0A750(p);
        func_01B07438(&w->follower, w->actor, bodyTransform);
        /* DEBT(FAKE): load 10 afresh instead of reusing the switch comparison constant */
        __asm__("" : "=r"(stage) : "0"(10));
        w->stage = stage;
        p->resource.parent = parent;
        p->resource.source = componentData;
        p->resource.target = target;
        a.resource.resource = D_01B0070C;
        a.resource.index = 0;
        a.resource.object = ACD_V(ResourceNode *, r[SLOT_SOUND]);
        func_01B15278(p);
        w->sound.flags |= 6;
        a.word.object = ACD_V(ResourceNode *, r[SLOT_SOUND]);
        a.word.value = 0;
        func_01B15240(p);
        break;
    }
    case 10: {
        Args *p = &a;
        /* DEBT(REG): node pointers pinned to the registers of the original */
        register LinkNode *link __asm__("$17");
        register PositionNode *left __asm__("$22");
        register ComponentTransformNode *rightTransform __asm__("$21");
        register VectorNode *glowScale __asm__("$20");
        register EffectNode *leftEffect __asm__("$23");

        p->link.a = D_01B008E0;
        p->link.c = D_01B00910;
        link = &w->leftLink;
        r[SLOT_RIGHT] = &w->right;
        a.link.object = link;
        p->link.parent = D_01B00BB0;
        glowScale = &w->glowScale;
        p->link.b = D_01B00940;
        left = &w->left;
        r[SLOT_LEFT_TRANSFORM] = &w->leftTransform;
        func_01B143C8(p);
        p->init.parent = D_01B00BB0;
        a.init.object = left;
        w->leftLink.source = w->actor->source;
        leftEffect = &w->leftEffect;
        w->leftLink.mode = 12;
        a.link.a = link;
        rightTransform = &w->rightTransform;
        func_01B11028(p);
        w->left.offset[0] = 1.65f;
        w->left.offset[2] = -0.4f;
        a.link.a = link;
        w->left.offset[1] = -0.14f;
        p->init.object = ACD_V(PositionNode *, r[SLOT_RIGHT]);
        p->init.parent = D_01B00BB0;
        func_01B11028(p);
        w->right.offset[0] = 1.65f;
        w->right.offset[1] = -0.14f;
        w->right.offset[2] = 0.4f;
        a.init.object = glowScale;
        p->init.parent = D_01B00BB0;
        func_01B10B58(p);
        p->transform.object = ACD_V(ComponentTransformNode *, r[SLOT_LEFT_TRANSFORM]);
        w->glowScale.value[0] = 1.0f;
        w->glowScale.value[3] = 0.05f;
        a.transform.position = left;
        w->glowScale.value[1] = 1.0f;
        w->glowScale.value[0] = 1.0f;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        p->transform.rotation = D_01B00940;
        a.transform.scale = glowScale;
        func_01B12B10(p);
        p->effect.transform = ACD_V(ComponentTransformNode *, r[SLOT_LEFT_TRANSFORM]);
        p->effect.resource = D_01B17EB4;
        a.effect.object = (AnimationNode *)leftEffect;
        p->effect.parent = D_01B00BF0;
        p->effect.data = D_01B17E88;
        p->effect.index = 6;
        func_01B15AE8(p);
        a.transform.object = rightTransform;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        a.transform.position = ACD_V(PositionNode *, r[SLOT_RIGHT]);
        p->transform.rotation = D_01B00940;
        a.transform.scale = glowScale;
        func_01B12B10(p);
        a.effect.resource = D_01B17EB4;
        p->effect.parent = D_01B00BF0;
        a.effect.object = (AnimationNode *)&w->rightEffect;
        a.effect.transform = rightTransform;
        p->effect.data = D_01B17E88;
        p->effect.index = 6;
        func_01B15AE8(p);
        w->stage = 20;
        goto again;
    }
    case 20:
        w->delay = 110;
        w->stage = 21;
    case 21:
        if (w->delay <= 0) {
            Args *p = &a;

            r[SLOT_POSITION] = &w->position;
            p->init.parent = D_01B00BB0;
            p->init.object = &w->position;
            func_01B10B58(p);
            w->position.value[3] = 1.0f;
            w->position.value[0] = -15.0f;
            w->position.value[1] = 19.7f;
            w->position.value[2] = -57.0f;
            r[SLOT_BLUR] = &w->blur;
            a.init.object = &w->scale;
            p->init.parent = D_01B00BB0;
            func_01B10B58(p);
            w->scale.value[3] = 6.0f;
            w->scale.value[0] = 1.0f;
            p->transform.componentData = &w->bodyTransform;
            w->scale.value[1] = 1.0f;
            w->scale.value[2] = 1.0f;
            ((ComponentTransformInit *)&a)->parent = D_01B00BB0;
            a.transform.position = ACD_V(VectorNode *, r[SLOT_POSITION]);
            p->transform.rotation = D_01B00940;
            p->transform.object = &w->effectTransform;
            a.transform.scale = &w->scale;
            func_01B12B10(p);
            p->effect.object = (AnimationNode *)&w->bodyEffect;
            a.effect.resource = D_01B17EB4;
            ((AnimationNodeInit *)&a)->transform = &w->effectTransform;
            ((AnimationNodeInit *)&a)->index = 7;
            p->effect.data = D_01B17E88;
            p->effect.parent = D_01B00BF0;
            func_01B15AE8(p);
            a.init.object = ACD_V(Blur *, r[SLOT_BLUR]);
            p->init.parent = D_01B00BF0;
            func_01B0ABA0(p);
            {
                PulseArgs *q = &a.pulse.args;

                q->initialGain = 1.0f;
                q->finalY = 8.0f;
                a.pulse.args.initialX = 1.0f;
                a.pulse.args.finalX = 2.0f;
                a.pulse.args.initialY = 4.0f;
                p->pulse.args.finalGain = 0;
                q->target = w->pulseTarget;
                p->pulse.args.duration = 15.0f;
                a.pulse.args.flags = 0;
                func_01B0B758(q);
            }
            w->stage = 40;
            goto again;
        }
        break;
    case 40:
        w->delay = 60;
        w->stage = 41;
    case 41:
        w->stage++;
        break;
    case 42:
        if (w->delay <= 0) {
            w->position.value[0] = 5.0f;
            w->position.value[1] = -30.0f;
            w->position.value[2] = -3.0f;
            w->position.value[3] = 1.0f;
            func_01B06C08(w->burst, &w->bodyTransform, &w->position);
            w->stage = 30;
            goto again;
        }
        break;
    case 30:
        w->delay = 177;
        w->stage = 31;
    case 31:
        if (w->delay <= 0) {
            Args *p = &a;

            w->fade.color[0] = w->fade.color[1] = w->fade.color[2] = w->fade.color[3] = 0.0f;
            w->fade.target[0] = w->fade.target[1] = w->fade.target[2] = w->fade.target[3] = 255.0f;
            a.fade.object = &w->fade;
            p->fade.rate = 0.2f;
            p->fade.mode = 1;
            func_01B0A958(p);
            w->delay = 4;
            w->stage++;
        }
        break;
    case 32:
        if (w->delay <= 0) {
            Args *p;
            /* DEBT(REG): effect node pinned to the register of the original */
            register EffectNode *effect __asm__("$20");

            func_001B5810(21, 0);
            func_001B5810(22, 0);
            w->fade.target[0] = w->fade.target[1] = w->fade.target[2] = w->fade.target[3] = 0.0f;
            r[SLOT_BLUR] = &w->blur;
            p = &a;
            a.fade.object = &w->fade;
            p->fade.rate = 1.0f / 15.0f;
            p->fade.mode = 1;
            func_01B0A9A8(p);
            w->blur.color[0] = 0.0f;
            w->blur.scale[3] = 0.0f;
            w->blur.scale[2] = 0.0f;
            w->blur.scale[1] = 0.0f;
            w->blur.scale[0] = 0.0f;
            w->blur.color[2] = 0.0f;
            a.blur.mode = 0;
            w->blur.color[1] = 0.0f;
            p->blur.object = ACD_V(Blur *, r[SLOT_BLUR]);
            p->blur.rate = 1.0f;
            func_01B0B1A0(p);
            w->scale.value[2] = 1.0f;
            w->scale.value[3] = 0.36f;
            w->effectTransform.componentData = D_01B00970;
            w->effectTransform.position = D_01B008E0;
            w->scale.value[1] = 1.0f;
            w->scale.value[0] = 1.0f;
            if (!(w->bodyEffect.flags & 4)) {
                effect = &w->bodyEffect;
                r[0] = effect;
                func_01B15C40(&r[0]);
            } else {
                effect = &w->bodyEffect;
            }
            r[1] = effect;
            func_01B15B38(&r[1]);
            a.effect.parent = D_01B00BF0;
            a.effect.object = (AnimationNode *)effect;
            a.effect.transform = &w->effectTransform;
            a.effect.resource = D_01B17EB4;
            p->effect.data = D_01B17E88;
            p->effect.index = 3;
            func_01B15AE8(p);
            func_01B08700(&w->spawner, &w->rightLink, &w->bodyTransform, w->pulseTarget);
            w->stage = 50;
            goto again;
        }
        break;
    case 50:
        if (D_01B00D38 >= 170) {
            a.word.value = 0;
            a.word.object = &w->bodyEffect;
            func_01B15A40(&a);
            w->stage++;
        }
        break;
    case 51:
        if (D_01B00D38 >= 410) {
            Args *p = &a;

            a.word.object = &w->bodyEffect;
            p->word.value = 1;
            func_01B15A40(p);
            w->stage = 60;
            goto again;
        }
        break;
    case 60:
        w->delay = 125;
        w->stage = 61;
    case 61:
        if (w->delay < 11)
            w->stage++;
        break;
    case 62:
        if (w->delay <= 0) {
            /* DEBT(REG): argument block, centre buffers, counters and node pointers pinned to the registers of the original */
            Args *p;
            register float *origin __asm__("$18");
            register float *sum __asm__("$17");
            register int k __asm__("$19");
            register int n __asm__("$21");
            register EffectNode *effect __asm__("$20");
            register ComponentTransformNode *transform __asm__("$22");
            /* DEBT(REG): the stack pointer; the original addresses the centre buffers from it, apart from &a */
            register u8 *stack __asm__("$29");
            float *result, *position;
            float inverse;

            p = &a;
            HIDE(p);
            func_002DD0B0(a.center.origin, D_01B00900);
            n = 0;
            r[SLOT_RESULT] = w->position.value;
            k = 0;
            a.center.sum[0] = 0.0f;
            a.center.sum[1] = 0.0f;
            a.center.sum[2] = 0.0f;
            p->center.sum[3] = 1.0f;
            /* DEBT(FAKE): the original computes these loop-invariant pointers on both paths around the loop */
            if (k < D_01B007C0) {
                r[SLOT_POSITION] = &w->position;
                r[SLOT_BLUR] = &w->blur;
                r[SLOT_RELEASE] = &r[3];
                transform = &w->effectTransform;
                effect = &w->bodyEffect;
                origin = (float *)(stack + 0x30);
                sum = (float *)(stack + 0x20);
            /* DEBT(FAKE): a goto loop, so the loop optimizer does not hoist the stack addresses */
            next:
                if (func_001CE920(D_01B007C8[k])) {
                    func_001B72F0(D_01B007C8[k], a.center.position);
                    OVL_VEC3_OP("vsub", a.center.position, a.center.position, origin);
                    OVL_VEC3_OP("vadd", sum, sum, a.center.position);
                    n++;
                }
                k++;
                if (k < D_01B007C0)
                    goto next;
            } else {
                r[SLOT_BLUR] = &w->blur;
                transform = &w->effectTransform;
                r[SLOT_RELEASE] = &r[3];
                r[SLOT_POSITION] = &w->position;
                effect = &w->bodyEffect;
                origin = (float *)(stack + 0x30);
                sum = (float *)(stack + 0x20);
            }
            inverse = 1.0f / n;
            position = a.center.position;
            VU0_LQC2(31, 0, sum);
            VU0_LQC2(29, 0, position);
            VU0_QMTC2(30, inverse);
            VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
            VU0_SQC2(29, 0, position);
            result = ACD_V(float *, r[SLOT_RESULT]);
            OVL_VEC3_OP("vadd", result, origin, position);
            result[3] = 1.0f;
            w->scale.value[2] = 1.0f;
            w->scale.value[3] = 0.7f / 25.0f;
            SEQ();
            w->scale.value[1] = 1.0f;
            w->scale.value[0] = 1.0f;
            w->effectTransform.position = ACD_V(VectorNode *, r[SLOT_POSITION]);
            if (!(w->bodyEffect.flags & 4)) {
                r[2] = effect;
                func_01B15C40(&r[2]);
            }
            r[3] = effect;
            func_01B15B38(ACD_V(void **, r[SLOT_RELEASE]));
            a.effect.resource = D_01B17EB4;
            a.effect.object = (AnimationNode *)effect;
            a.effect.transform = transform;
            p->effect.data = D_01B17E88;
            p->effect.parent = D_01B00BF0;
            p->effect.index = 8;
            func_01B15AE8(p);
            func_002D02E8(D_01B0070C, 21, 25, 2);
            v[0] = 200.0f;
            v[2] = 200.0f;
            a.tint.object = ACD_V(Blur *, r[SLOT_BLUR]);
            v[3] = 128.0f;
            p->tint.rate = 0.02f;
            v[1] = 200.0f;
            a.tint.color = v;
            a.tint.mode = 0;
            func_01B0AA80(p);
            for (i = 0; i < w->beamCount; i++)
                func_01B06F40(&w->sparks[i], w->beams[i]);
            w->delay = 90;
            w->stage++;
        }
        break;
    case 63:
        if (w->delay <= 0) {
            if (func_002D0570(2) == 0) {
                /* DEBT(REG): argument block and effect node pinned to the registers of the original */
                register Args *p __asm__("$17");
                register EffectNode *effect __asm__("$23");

                p = &a;
                HIDE(p);
                a.tint.object = &w->blur;
                p->tint.mode = 1;
                a.tint.color = v;
                p->tint.rate = 1.0f;
                func_01B0AA80(p);
                w->glowScale.value[2] = 1.0f;
                w->glowScale.value[1] = 1.0f;
                w->leftTransform.position = &w->position;
                w->glowScale.value[3] = 0.07f;
                w->glowScale.value[0] = 1.0f;
                ((VectorNode *)w->leftTransform.scale)->value[3] *= 0.9f * 0.8f;
                if (!(w->leftEffect.flags & 4)) {
                    effect = &w->leftEffect;
                    r[4] = effect;
                    func_01B15C40(&r[4]);
                } else {
                    effect = &w->leftEffect;
                }
                r[5] = effect;
                func_01B15B38(&r[5]);
                a.effect.object = (AnimationNode *)effect;
                p->effect.parent = D_01B00BF0;
                p->effect.transform = &w->leftTransform;
                a.effect.resource = D_01B17EB4;
                p->effect.data = D_01B17E88;
                p->effect.index = 12;
                func_01B15AE8(p);
                p->resource.parent = D_01B00BB0;
                p->resource.source = D_01B00970;
                p->resource.target = D_01B008E0;
                p->resource.resource = D_01B0070C;
                p->resource.index = 3;
                a.resource.object = &w->chime;
                func_01B15278(p);
                a.word.object = &w->chime;
                w->chime.flags |= 6;
                a.word.value = 0;
                func_01B15240(p);
                for (i = 0; i < w->beamCount; i++)
                    w->sparks[i].delay = 50;
                w->delay = 62;
                w->stage++;
            }
        }
        break;
    case 64:
        if (w->delay <= 0) {
            /* DEBT(REG): effect node pinned to the register of the original */
            register EffectNode *effect __asm__("$23");

            if (!(w->leftEffect.flags & 4)) {
                effect = &w->leftEffect;
                r[6] = effect;
                func_01B15C40(&r[6]);
            } else {
                effect = &w->leftEffect;
            }
            r[7] = effect;
            func_01B15B38(&r[7]);
            func_002D02E8(D_01B00708, 0, 1, 2);
            w->stage++;
        }
        break;
    case 65:
        if (func_002D0570(2) == 0) {
            Args *p = &a;

            w->glowScale.value[3] = 0.05f;
            p->effect.object = (AnimationNode *)&w->leftEffect;
            a.effect.transform = &w->leftTransform;
            p->effect.parent = D_01B00BF0;
            ((AnimationNodeInit *)&a)->resource = D_01B17EB4;
            a.effect.data = D_01B17E88;
            ((AnimationNodeInit *)&a)->index = 0;
            func_01B15AE8(p);
            for (i = 0; i < w->beamCount; i++)
                w->sparks[i].delay = 10000;
            w->delay = 90;
            w->stage++;
        }
        break;
    case 66:
        if (w->delay <= 0) {
            w->stage = 10000;
            goto again;
        }
        break;
    case 10000: {
        Args *p = &a;

        w->blur.scale[2] = 1.0f;
        w->blur.scale[1] = 1.0f;
        w->blur.scale[0] = 1.0f;
        w->blur.color[2] = 1.0f;
        w->blur.color[1] = 1.0f;
        w->blur.color[0] = 1.0f;
        w->blur.scale[3] = 1.0f;
        w->blur.color[3] = 1.0f;
        a.blur.object = &w->blur;
        p->blur.rate = 0.05f;
        p->blur.scale = 1.0f;
        a.blur.mode = 0;
        func_01B0B220(p);
        w->stage++;
        break;
    }
    case 10001:
        if (w->follower.state == 20000 && w->spawner.state == 20000 && (w->leftEffect.flags & 4)) {
            r[8] = w->camera;
            func_01B0BD18(&r[8]);
            r[9] = w->camera;
            func_01B0BBD8(&r[9]);
            r[10] = ACD_V(Task *, r[SLOT_TASK])->task;
            func_01B16B40(&r[10]);
            func_00293F10(1);
            r[11] = D_01B00C60;
            func_01B0A660(&r[11]);
            r[12] = D_01B00C60;
            func_01B0A090(&r[12]);
        }
        break;
    }
    if (w->stage >= 60 && w->stage < 10000)
        func_002DD0B0(w->position.value, D_01B00D10);
    w->tick++;
    w->delay--;
}
