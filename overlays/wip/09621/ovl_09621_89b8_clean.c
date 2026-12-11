/* Clean rewrite of func_01B089B8 (no fake spill slots or register pins), effect messages through the
   scene helper. LEV 317; the pinned draft ovl_09621_89b8.c is closer (267) but carries DEBT. */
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
    struct { void *object; void *parent; void *source; } node;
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
extern AnimationPrograms *D_01B17EB4;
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


/* f and e are the same message: the original stores the transform and resource through the frame
   and the rest through the message pointer. */
static __inline__ void start_effect(AnimationNodeInit *f, AnimationNodeInit *e, AnimationNode *object, ComponentTransformNode *transform, int index)
{
    e->object = object;
    e->parent = D_01B00BF0;
    f->transform = transform;
    f->resource = D_01B17EB4;
    e->data = D_01B17E88;
    e->index = index;
}

void func_01B089B8(Task *task)
{
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4, *release5, *release6, *release7, *release8,
        *release9, *release10, *release11, *release12;
    Work *w = task->work;
    int i;

again:
    switch (w->stage) {
    case 0: {
        Args *p;
        ResourceNode *sound;
        VectorNode *bodyPosition;
        RotationNode *bodyRotation;
        VectorNode *bodyScale;
        ComponentTransformNode *bodyTransform;

        p = &a;
        p->camera.parent = D_01B00BB0;
        a.camera.object = w->camera;
        bodyPosition = &w->bodyPosition;
        a.camera.source = D_01B007BC;
        bodyRotation = &w->bodyRotation;
        a.camera.link = 0;
        bodyScale = &w->bodyScale;
        a.camera.active = 0;
        bodyTransform = &w->bodyTransform;
        func_01B0BAC8(p);
        sound = &w->sound;
        a.init.object = bodyPosition;
        p->init.parent = D_01B00BB0;
        func_01B10B58(p);
        a.pair.object = w->actor;
        a.pair.value = w->bodyPosition.value;
        func_01B0DA00(p);
        a.init.object = bodyRotation;
        w->bodyPosition.value[3] = 1.0f;
        p->init.parent = D_01B00BB0;
        func_01B116C0(p);
        w->bodyRotation.angles[0] = 0;
        w->bodyRotation.angles[2] = 0;
        w->bodyRotation.angles[1] = 0x10000;
        a.init.object = bodyScale;
        p->init.parent = D_01B00BB0;
        func_01B10B58(p);
        a.pair.object = w->actor;
        a.pair.value = w->bodyScale.value;
        func_01B0D4C0(p);
        a.transform.rotation = bodyRotation;
        a.transform.object = bodyTransform;
        a.transform.position = bodyPosition;
        a.transform.scale = bodyScale;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        func_01B12B10(p);
        a.pair.object = w->actor;
        a.pair.value = bodyTransform;
        func_01B0D6B8(p);
        p->link.b = D_01B00940;
        a.link.object = &w->rightLink;
        p->link.parent = D_01B00BB0;
        p->link.a = D_01B008E0;
        p->link.c = D_01B00910;
        func_01B143C8(p);
        w->rightLink.source = w->actor->source;
        w->rightLink.mode = 70;
        a.init.object = &w->fade;
        p->init.parent = D_01B00BF0;
        func_01B0A750(p);
        func_01B07438(&w->follower, w->actor, bodyTransform);
        p->resource.parent = D_01B00BB0;
        w->stage = 10;
        p->resource.source = D_01B00970;
        p->resource.target = D_01B008E0;
        a.resource.resource = D_01B0070C;
        a.resource.index = 0;
        a.resource.object = sound;
        func_01B15278(p);
        a.word.object = sound;
        w->sound.flags |= 6;
        a.word.value = 0;
        func_01B15240(p);
        break;
    }
    case 10: {
        Args *p;
        LinkNode *link;
        PositionNode *right;
        ComponentTransformNode *leftTransform;
        PositionNode *left;
        VectorNode *glowScale;
        EffectNode *leftEffect;
        ComponentTransformNode *rightTransform;

        p = &a;
        p->link.a = D_01B008E0;
        p->link.c = D_01B00910;
        link = &w->leftLink;
        right = &w->right;
        a.link.object = link;
        p->link.parent = D_01B00BB0;
        leftTransform = &w->leftTransform;
        p->link.b = D_01B00940;
        left = &w->left;
        glowScale = &w->glowScale;
        func_01B143C8(p);
        p->node.parent = D_01B00BB0;
        a.node.object = left;
        leftEffect = &w->leftEffect;
        w->leftLink.source = w->actor->source;
        rightTransform = &w->rightTransform;
        w->leftLink.mode = 12;
        a.node.source = link;
        w->left.offset[0] = 1.65f;
        func_01B11028(p);
        w->left.offset[1] = -0.14f;
        w->left.offset[2] = -0.4f;
        a.node.source = link;
        a.node.object = right;
        p->node.parent = D_01B00BB0;
        func_01B11028(p);
        w->right.offset[0] = 1.65f;
        w->right.offset[1] = -0.14f;
        w->right.offset[2] = 0.4f;
        a.init.object = glowScale;
        p->init.parent = D_01B00BB0;
        func_01B10B58(p);
        w->glowScale.value[2] = 1.0f;
        a.transform.object = leftTransform;
        w->glowScale.value[3] = 0.05f;
        a.transform.position = left;
        w->glowScale.value[1] = 1.0f;
        w->glowScale.value[0] = 1.0f;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        p->transform.rotation = D_01B00940;
        a.transform.scale = glowScale;
        func_01B12B10(p);
        start_effect(&a.effect, &p->effect, (AnimationNode *)leftEffect, leftTransform, 6);
        func_01B15AE8(&p->effect);
        a.transform.object = rightTransform;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        a.transform.position = right;
        p->transform.rotation = D_01B00940;
        a.transform.scale = glowScale;
        func_01B12B10(p);
        start_effect(&a.effect, &p->effect, (AnimationNode *)&w->rightEffect, rightTransform, 6);
        func_01B15AE8(&p->effect);
        w->stage = 20;
        goto again;
    }
    case 20:
        w->delay = 110;
        w->stage = 21;
    case 21:
        if (w->delay <= 0) {
            Args *p;
            PulseArgs *q;
            VectorNode *position;
            VectorNode *scale;
            ComponentTransformNode *effectTransform;
            Blur *blur;

            EffectNode *bodyEffect;

            position = &w->position;
            p = &a;
            scale = &w->scale;
            a.init.object = position;
            effectTransform = &w->effectTransform;
            p->init.parent = D_01B00BB0;
            func_01B10B58(p);
            blur = &w->blur;

            bodyEffect = &w->bodyEffect;
            w->position.value[0] = -15.0f;
            w->position.value[1] = 19.7f;
            w->position.value[2] = -57.0f;
            a.init.object = scale;
            w->position.value[3] = 1.0f;
            p->init.parent = D_01B00BB0;
            func_01B10B58(p);
            w->scale.value[0] = 1.0f;
            w->scale.value[2] = 1.0f;
            w->scale.value[1] = 1.0f;
            w->scale.value[3] = 6.0f;
            p->transform.parent = D_01B00BB0;
            a.transform.position = position;
            a.transform.componentData = &w->bodyTransform;
            p->transform.rotation = D_01B00940;
            a.transform.scale = scale;
            a.transform.object = effectTransform;
            func_01B12B10(p);
            start_effect(&a.effect, &p->effect, (AnimationNode *)bodyEffect, effectTransform, 7);
            func_01B15AE8(&p->effect);
            a.init.object = blur;
            p->init.parent = D_01B00BF0;
            func_01B0ABA0(p);
            a.pulse.args.finalY = 8.0f;
            q = &a.pulse.args;
            q->finalX = 2.0f;
            q->initialGain = 1.0f;
            q->initialX = 1.0f;
            q->initialY = 4.0f;
            a.pulse.args.finalGain = 0.0f;
            a.pulse.args.target = w->pulseTarget;
            q->duration = 15.0f;
            a.pulse.args.flags = 0;
            func_01B0B758(q);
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

            func_001B5810(21, 0);
            func_001B5810(22, 0);
            w->fade.target[0] = w->fade.target[1] = w->fade.target[2] = w->fade.target[3] = 0.0f;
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
            a.blur.object = &w->blur;
            p->blur.rate = 1.0f;
            func_01B0B1A0(p);
            w->scale.value[2] = 1.0f;
            w->scale.value[3] = 0.36f;
            w->effectTransform.componentData = D_01B00970;
            w->effectTransform.position = D_01B008E0;
            w->scale.value[1] = 1.0f;
            w->scale.value[0] = 1.0f;
            if (!(w->bodyEffect.flags & 4)) {
                release0 = &w->bodyEffect;
                func_01B15C40(&release0);
            }
            release1 = &w->bodyEffect;
            func_01B15B38(&release1);
            start_effect(&a.effect, &p->effect, (AnimationNode *)&w->bodyEffect, &w->effectTransform, 3);
            func_01B15AE8(&p->effect);
            func_01B08700(&w->spawner, &w->rightLink, &w->bodyTransform, w->pulseTarget);
            w->stage = 50;
            goto again;
        }
        break;
    case 50:
        if (D_01B00D38 >= 170) {
            a.word.value = 0;
            a.word.object = &w->bodyEffect;
            w->stage++;
            func_01B15A40(&a);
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
            Args *p;
            float *result;
            float inverse;
            int n;

            p = &a;
            func_002DD0B0(a.center.origin, D_01B00900);
            n = 0;
            result = w->position.value;
            a.center.sum[0] = 0.0f;
            a.center.sum[1] = 0.0f;
            a.center.sum[2] = 0.0f;
            p->center.sum[3] = 1.0f;
            for (i = 0; i < D_01B007C0; i++) {
                if (func_001CE920(D_01B007C8[i])) {
                    func_001B72F0(D_01B007C8[i], a.center.position);
                    OVL_VEC3_OP("vsub", a.center.position, a.center.position, a.center.origin);
                    OVL_VEC3_OP("vadd", a.center.sum, a.center.sum, a.center.position);
                    n++;
                }
            }
            inverse = 1.0f / n;
            VU0_LQC2(31, 0, a.center.sum);
            VU0_LQC2(29, 0, a.center.position);
            VU0_QMTC2(30, inverse);
            VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
            VU0_SQC2(29, 0, a.center.position);
            OVL_VEC3_OP("vadd", result, a.center.origin, a.center.position);
            w->scale.value[2] = 1.0f;
            w->scale.value[3] = 0.7f * 0.04f;
            result[3] = 1.0f;
            w->effectTransform.position = &w->position;
            w->scale.value[1] = 1.0f;
            w->scale.value[0] = 1.0f;
            if (!(w->bodyEffect.flags & 4)) {
                release2 = &w->bodyEffect;
                func_01B15C40(&release2);
            }
            release3 = &w->bodyEffect;
            func_01B15B38(&release3);
            start_effect(&a.effect, &p->effect, (AnimationNode *)&w->bodyEffect, &w->effectTransform, 8);
            func_01B15AE8(&p->effect);
            func_002D02E8(D_01B0070C, 21, 25, 2);
            v[2] = 200.0f;
            v[3] = 128.0f;
            v[1] = 200.0f;
            v[0] = 200.0f;
            p->tint.rate = 0.02f;
            a.tint.object = &w->blur;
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
                Args *p;

                p = &a;
                a.tint.object = &w->blur;
                p->tint.mode = 1;
                a.tint.color = v;
                p->tint.rate = 1.0f;
                func_01B0AA80(p);
                w->glowScale.value[2] = 1.0f;
                w->glowScale.value[3] = 0.07f;
                w->glowScale.value[1] = 1.0f;
                w->glowScale.value[0] = 1.0f;
                ((VectorNode *)w->leftTransform.scale)->value[3] *= 0.9f * 0.8f;
                w->leftTransform.position = &w->position;
                if (!(w->leftEffect.flags & 4)) {
                    release4 = &w->leftEffect;
                    func_01B15C40(&release4);
                }
                release5 = &w->leftEffect;
                func_01B15B38(&release5);
                start_effect(&a.effect, &p->effect, (AnimationNode *)&w->leftEffect, &w->leftTransform, 12);
                func_01B15AE8(&p->effect);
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
            if (!(w->leftEffect.flags & 4)) {
                release6 = &w->leftEffect;
                func_01B15C40(&release6);
            }
            release7 = &w->leftEffect;
            func_01B15B38(&release7);
            w->stage++;
            func_002D02E8(D_01B00708, 0, 1, 2);
        }
        break;
    case 65:
        if (func_002D0570(2) == 0) {
            Args *p = &a;

            w->glowScale.value[3] = 0.05f;
            start_effect(&a.effect, &p->effect, (AnimationNode *)&w->leftEffect, &w->leftTransform, 0);
            func_01B15AE8(&p->effect);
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
            release8 = w->camera;
            func_01B0BD18(&release8);
            release9 = w->camera;
            func_01B0BBD8(&release9);
            release10 = task->task;
            func_01B16B40(&release10);
            func_00293F10(1);
            release11 = D_01B00C60;
            func_01B0A660(&release11);
            release12 = D_01B00C60;
            func_01B0A090(&release12);
        }
        break;
    }
    if (w->stage >= 60 && w->stage < 10000)
        func_002DD0B0(w->position.value, D_01B00D10);
    w->tick++;
    w->delay--;
}
