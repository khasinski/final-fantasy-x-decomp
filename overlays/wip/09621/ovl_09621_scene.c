#include "common.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"
#include "vu0.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    u8 pad[0x20];
    u32 state;
    u8 rest[0xcc];
} Child;
typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode;
typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2c[4];
} RotationNode;
typedef struct {
    u8 pad00[0x58];
    void *actor;
    u8 pad5c[0xa0 - 0x5c];
} ActorNode;
typedef struct {
    u8 pad00[0x20];
    Vec position;
    s32 angles[3];
    u8 pad3c[0x14];
} PositionNode;
typedef struct {
    ComponentTransformNode base;
    void *newParent;
    u8 pad154[0x4c];
    Vec position;
    u8 pad1b0[0x10];
} TrackingTransform;
typedef struct {
    u8 pad00[0x50];
    ComponentTransformNode *transform;
    void *data;
    u8 pad58[0x90];
    u32 flags;
    u8 padEC[0x14];
} SceneAnimation;
typedef struct {
    SceneAnimation *object;
    void *parent;
    ComponentTransformNode *transform;
    AnimationPrograms *resource;
    void *data;
    s32 index;
} SceneAnimationInit;
typedef struct {
    Vec matrix[4], start, target;
    u32 stage;
    int delay;
    float position, fade, speed, fadeSpeed, baseA, baseB, accel, fadeAccel;
    void *resource;
    u8 pad8c[0x24];
    ActorNode actor;
    PositionNode positionNode;
    VectorNode actorScale, offset, scale, endOffset, endScale, initialScale;
    RotationNode sourceRotation, rotation, tilt;
    TrackingTransform tracking;
    ComponentTransformNode transforms[4];
    SceneAnimation effects[3];
    ResourceNode sound;
    void *pulseTarget;
    u8 padD8C[4];
    Child children[20];
} Scene;
typedef struct {
    void *task;
    Scene *work;
} Task;
typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs;
typedef struct {
    void *object, *parent, *source;
} NodeInit;

typedef union {
    PulseArgs pulse;
    struct {
        NodeInit init;
        ComponentTransformInit command __attribute__((aligned(16)));
    } attach;
    struct { void *object; float value; int duration; } ramp;
    struct { TrackingTransform *object; void *parent; float weight; } reparent;
    struct { TrackingTransform *object; u8 dirty, tick; } update;
    struct { SceneAnimation *object; float *values; u16 frames; } tint;
    struct { ResourceNode *object; int delay; } start;
    ComponentTransformInit transform;
    SceneAnimationInit effect;
    ResourceNodeInit resource;
    Vec v[3];
} Args;
extern u8 D_01B00BB0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B00BF0[], D_01B17E88[], D_01B007C8[],
    D_01B00CE0;
extern AnimationPrograms *D_01B17EB4;
extern struct Oef2Hdr *D_01B0070C;
extern int D_01B007C0;
extern Vec D_01B00900, D_01B00CF0;
extern void func_002DCE08(void *, void *, void *), func_002DD038(void *, void *, void *),
    func_002DD020(void *, void *, void *);
extern void func_002DD068(void *, void *, float), func_002DD0B0(void *, void *),
    func_002DD0C0(void *, void *), func_002DCF48(void *, void *);
extern void *func_00107378(void *, int);
extern void func_00103208(void *), func_001B72F0(int, void *),
    func_01B07730(void *, void *, int, void *, void *);
extern int func_001CE920(int);
extern void func_01B0B260(void *);
extern void func_01B0B3A8(void *);
extern void func_01B0B3B0(void *);
extern void func_01B0B6F0(void *);
extern void func_01B0B758(PulseArgs *);
extern void func_01B0D840(void *);
extern void func_01B0DE58(void *);
extern void func_01B0DF60(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B11078(void *);
extern void func_01B11120(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(ComponentTransformInit *);
extern void func_01B12B60(void *);
extern void func_01B12C08(void *);
extern void func_01B15240(void *);
extern void func_01B15278(ResourceNodeInit *);
extern void func_01B15A78(void *);
extern void func_01B15AE8(SceneAnimationInit *);
extern void func_01B15B38(void *);
extern void func_01B15C40(void *);
extern void func_01B16B40(void *);

/* f and e are the same message: the original stores the transform and resource through the frame
   and the rest through the message pointer. */
static __inline__ void start_effect(SceneAnimationInit *f, SceneAnimationInit *e, SceneAnimation *object, ComponentTransformNode *transform, int index)
{
    e->object = object;
    e->parent = D_01B00BF0;
    f->transform = transform;
    f->resource = D_01B17EB4;
    e->data = D_01B17E88;
    e->index = index;
}

void func_01B07890(Task *task)
{
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4, *release5, *release6, *release7, *release8,
        *release9, *release10, *release11, *release12, *release13, *release14, *release15, *release16, *release17,
        *release18, *release19, *release20, *release21, *release22;
    Scene *w = task->work;
    int i, count;

again:
    switch (w->stage) {
    case 0:
        w->delay = 67;
        w->stage++;
    case 1: {
        Args *p;
        ComponentTransformInit *q;
        /* DEBT(REG): Keep the X angle in a2 while the transform message is filled. */
        register int x asm("$6");
        /* DEBT(REG): Apply the quarter turn in a1 before storing the rotation. */
        register int y asm("$5");
        /* DEBT(REG): Carry the Z angle in a3 across the transform stores. */
        register int z asm("$7");

        if (w->delay > 0)
            break;
        p = &a;
        a.attach.init.object = &w->positionNode;
        a.attach.init.source = &w->tracking;
        p->attach.init.parent = D_01B00BB0;
        func_01B11028(p);
        w->positionNode.angles[0] = 0;
        w->positionNode.angles[1] = 0;
        w->positionNode.angles[2] = 0;
        a.attach.init.object = &w->rotation;
        p->attach.init.parent = D_01B00BB0;
        func_01B116C0(p);
        x = w->sourceRotation.angles[0];
        y = w->sourceRotation.angles[1] + 0x4000;
        z = w->sourceRotation.angles[2];
        q = &a.attach.command;
        {
            /* DEBT(REG): Build the transform address in a0 before passing the message. */
            register void *node asm("$4");
            node = &w->transforms[0];
            a.attach.command.object = node;
            a.attach.command.position = &w->positionNode;
            w->rotation.angles[0] = x;
            w->rotation.angles[1] = y;
            w->rotation.angles[2] = z;
            a.attach.command.rotation = &w->rotation;
            q->parent = D_01B00BB0;
            q->componentData = D_01B00970;
            q->scale = D_01B00910;
        }
        func_01B12B10(q);
        w->transforms[0].state = w->tracking.base.state;
        a.attach.init.object = &w->initialScale;
        p->attach.init.parent = D_01B00BB0;
        func_01B10B58(p);
        a.transform.object = &w->transforms[3];
        /* DEBT(ORDER): Preserve the scale store order across the transform setup. */
        *(volatile float *)&w->initialScale.value[2] = 1.0f;
        w->initialScale.value[3] = 0.1f;
        p->transform.rotation = D_01B00940;
        a.transform.scale = &w->initialScale;
        w->initialScale.value[1] = 1.0f;
        /* DEBT(ORDER): Preserve the scale store order across the transform setup. */
        *(volatile float *)&w->initialScale.value[0] = 1.0f;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        a.transform.position = &w->positionNode;
        func_01B12B10(&p->transform);
        start_effect(&a.effect, &p->effect, &w->effects[2], &w->transforms[3], 2);
        func_01B15AE8(&p->effect);

        a.resource.resource = D_01B0070C;
        p->resource.parent = D_01B00BB0;
        p->resource.source = D_01B00970;
        a.resource.target = &w->positionNode;
        p->resource.index = 1;
        a.resource.object = &w->sound;
        func_01B15278(&p->resource);
        a.start.object = &w->sound;
        a.start.delay = 0;
        func_01B15240(p);
        w->delay = 30;
        w->stage++;
        break;
    }
    case 2:
        if (w->delay <= 0) {
            w->stage = 20;
            goto again;
        }
        break;
    case 20: {
        Args *p;

        p = &a;
        a.attach.init.object = &w->offset;
        p->attach.init.parent = D_01B00BB0;
        func_01B10B58(p);
        w->offset.value[0] = 0.0f;
        w->offset.value[1] = 0.0f;
        w->offset.value[2] = 0.0f;
        w->offset.value[3] = 1.0f;
        a.attach.init.object = &w->scale;
        p->attach.init.parent = D_01B00BB0;
        func_01B10B58(p);
        w->scale.value[0] = 1.0f;
        w->scale.value[2] = 1.0f;
        w->scale.value[1] = 1.0f;
        w->scale.value[3] = 0.5f;
        p->transform.parent = D_01B00BB0;
        a.transform.componentData = &w->transforms[0];
        a.transform.position = &w->offset;
        p->transform.rotation = D_01B00940;
        a.transform.scale = &w->scale;
        a.transform.object = &w->transforms[1];
        func_01B12B10(&p->transform);
        w->transforms[1].state = w->transforms[0].state;
        start_effect(&a.effect, &p->effect, &w->effects[0], &w->transforms[1], 1);
        func_01B15AE8(&p->effect);

        a.ramp.value = 1.0f;
        a.ramp.object = &w->actor;
        p->ramp.duration = 10;
        func_01B0D840(p);
        w->baseA = w->actorScale.value[3];
        w->baseB = w->scale.value[3];
        w->stage++;
        w->actorScale.value[3] = 0.0f;
        w->scale.value[3] = 0.0f;
        w->position = 0.0f;
        w->speed = 0.0f;
        w->accel = 0.0f;
        w->fade = 0.0f;
        w->fadeSpeed = 0.0f;
        w->fadeAccel = 0.0f;
    }
    case 21:
        w->accel += 0.00001f;
        w->speed += w->accel;
        w->position += w->speed;
        func_002DD038(v, w->target, w->start);
        func_002DD068(v, v, w->position);
        v[3] = 0.0f;
        func_002DD020(w->tracking.position, w->start, v);
        func_002DD0B0(D_01B00CF0, w->tracking.position);
        w->fadeAccel += 0.00004f;
        w->fadeSpeed += w->fadeAccel;
        w->fade += w->fadeSpeed;
        if (w->fade >= 1.0f) {
            w->stage++;
            w->fade = 1.0f;
        }
        w->actorScale.value[3] = w->baseA * w->fade;
        w->scale.value[3] = w->baseB * w->fade;
        break;
    case 22:
        w->position += w->speed;
        func_002DD038(v, w->target, w->start);
        func_002DD068(v, v, w->position);
        v[3] = 0.0f;
        func_002DD020(w->tracking.position, w->start, v);
        func_002DD0B0(D_01B00CF0, w->tracking.position);
        if (w->position >= 1.0f) {
            v[0] = 1.0f;
            a.tint.object = &w->effects[0];
            v[1] = 1.0f;
            v[3] = 0.0f;
            v[2] = 1.0f;
            a.tint.frames = 10;
            a.tint.values = v;
            func_01B15A78(&a.tint);
            func_002DD0B0(w->tracking.position, w->target);
            w->stage = 50;
            goto again;
        }
        break;
    case 50: {
        Args *p;

        p = &a;
        {
            /* DEBT(REG): Keep the resource in v1 until the reparent call. */
            register void *parent asm("$3");
            /* DEBT(REG): Build the tracking address in v0 beside the parent load. */
            register void *obj asm("$2");
            parent = w->resource;
            obj = &w->tracking;
            a.reparent.object = obj;
            a.reparent.parent = parent;
            p->reparent.weight = 0.25f;
        }
        func_01B0B260(p);
        a.attach.init.object = &w->endOffset;
        p->attach.init.parent = D_01B00BB0;
        func_01B10B58(p);
        v[0] = 0.0f;
        v[2] = -100.0f;
        v[1] = 0.0f;
        v[3] = 0.0f;
        func_002DCE08(v, w->transforms[1].matrix, v);
        func_002DD020(w->endOffset.value, w->positionNode.position, v);
        a.attach.init.object = &w->endScale;
        p->attach.init.parent = D_01B00BB0;
        func_01B10B58(p);
        a.transform.object = &w->transforms[2];
        w->endScale.value[1] = 1.0f;
        w->endScale.value[2] = 1.0f;
        w->endScale.value[0] = 1.0f;
        w->endScale.value[3] = 0.1f;
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        a.transform.position = &w->endOffset;
        a.transform.rotation = &w->rotation;
        a.transform.scale = &w->endScale;
        func_01B12B10(&p->transform);
        start_effect(&a.effect, &p->effect, &w->effects[1], &w->transforms[2], 10);
        func_01B15AE8(&p->effect);
        a.pulse.target = w->pulseTarget;
        p->pulse.initialY = 3.0f;
        p->pulse.finalY = 8.0f;
        p->pulse.finalGain = 1.0f;
        a.pulse.duration = 15.0f;
        p->pulse.initialX = 3.0f;
        p->pulse.finalX = 8.0f;
        p->pulse.initialGain = 1.0f;
        a.pulse.flags = 0;
        func_01B0B758(&p->pulse);
        w->delay = 30;
        w->stage++;
    }
    case 51:
        if (w->delay < 11) {
            release0 = &w->effects[0];
            func_01B15C40(&release0);
            release1 = &w->effects[0];
            func_01B15B38(&release1);
            w->initialScale.value[0] = 1.0f;
            w->initialScale.value[1] = 1.0f;
            w->initialScale.value[2] = 1.0f;
            w->initialScale.value[3] = 0.1f;
            if (!(w->effects[2].flags & 4)) {
                release2 = &w->effects[2];
                func_01B15C40(&release2);
            }
            release3 = &w->effects[2];
            func_01B15B38(&release3);
            {
                Args *p = &a;

                start_effect(&a.effect, &p->effect, &w->effects[2], &w->transforms[3], 11);
                func_01B15AE8(&p->effect);

            }
            w->stage++;
        }
    case 52:
        w->tilt.angles[2] = (int)((float)w->tilt.angles[2] * 0.93f);
        if (w->tilt.angles[2] >= -32) {
            w->tilt.angles[2] = 0;
            w->stage++;
        }
        break;
    case 53:
        if (w->delay <= 0) {
            w->stage = 30;
            goto again;
        }
        break;
    case 30:
        w->delay = 31;
        w->stage = 31;
    case 31:
        if (w->delay < 11) {
            v[0] = 1.0f;
            a.tint.object = &w->effects[2];
            v[1] = 1.0f;
            v[3] = 0.0f;
            v[2] = 1.0f;
            a.tint.frames = 10;
            a.tint.values = v;
            func_01B15A78(&a.tint);
            w->stage++;
        }
        break;
    case 32:
        if (w->delay <= 0) {
            release4 = &w->effects[2];
            func_01B15C40(&release4);
            release5 = &w->effects[2];
            func_01B15B38(&release5);
            w->stage = 10;
            goto again;
        }
        break;
    case 10: {
        Args *p;
        /* DEBT(REG): Keep the actor index in s2 across calls in the center loop. */
        register int i asm("$18");
        float *start;
        float *center;
        float inverse;

        p = &a;
        p->reparent.parent = D_01B00970;
        a.reparent.object = &w->tracking;
        p->reparent.weight = 1.0f;
        func_01B0B260(p);
        a.update.object = &w->tracking;
        a.update.tick = D_01B00CE0;
        func_01B0B3B0(p);
        func_002DD0B0(w->endOffset.value, w->positionNode.position);
        w->endScale.value[3] = 0.1f;
        w->rotation.angles[0] = 0x3000;
        w->rotation.angles[1] = 0x1000;
        w->transforms[2].state = 1;
        w->endScale.value[0] = 1.0f;
        w->endScale.value[1] = 1.0f;
        w->endScale.value[2] = 1.0f;
        w->rotation.angles[2] = 0;
        if (!(w->effects[1].flags & 4)) {
            release6 = &w->effects[1];
            func_01B15C40(&release6);
        }
        release7 = &w->effects[1];
        func_01B15B38(&release7);
        i = 0;
        start = w->start;
        start_effect(&a.effect, &p->effect, &w->effects[1], &w->transforms[2], 9);
        func_01B15AE8(&p->effect);

        func_002DD0B0(start, w->tracking.position);
        center = v;
        func_002DD0B0(p->v[2], D_01B00900);
        a.v[1][3] = 1.0f;
        a.v[1][0] = 0.0f;
        a.v[1][1] = 0.0f;
        a.v[1][2] = 0.0f;
        count = 0;
        if (D_01B007C0 > 0) {
            do {
                if (func_001CE920(D_01B007C8[i])) {
                    func_001B72F0(D_01B007C8[i], a.v[0]);
                    OVL_VEC3_OP("vsub", p->v[0], p->v[0], p->v[2]);
                    OVL_VEC3_OP("vadd", p->v[1], p->v[1], p->v[0]);
                    count++;
                }
                i++;
            } while (i < D_01B007C0);
        }
        inverse = 1.0f / count;
        VU0_LQC2(31, 0, p->v[1]);
        VU0_LQC2(29, 0, p->v[0]);
        VU0_QMTC2(30, inverse);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, p->v[0]);
        OVL_VEC3_OP("vadd", center, p->v[2], p->v[0]);
        center[3] = 1.0f;
        func_002DD038(w->target, v, start);
        w->position = 0.0f;
        w->stage++;
        break;
    }
    case 11:
        w->position += 0.1f;
        func_002DD068(v, w->target, w->position);
        func_002DD020(w->tracking.position, w->start, v);
        w->tracking.position[3] = 1.0f;
        if (w->position >= 0.9f) {
            func_002DD020(w->tracking.position, w->start, w->target);
            w->tracking.position[3] = 1.0f;
            w->stage = 60;
            goto again;
        }
        break;
    case 60: {
        Args *p;

        if (!(w->effects[1].flags & 4)) {
            release8 = &w->effects[1];
            func_01B15C40(&release8);
        }
        release9 = &w->effects[1];
        func_01B15B38(&release9);
        func_002DD0C0(w->matrix, func_00107378(w->actor.actor, 0));
        func_002DD068(w->matrix[0], w->matrix[0], 62500.0f);
        func_002DD068(w->matrix[1], w->matrix[1], 62500.0f);
        func_002DD068(w->matrix[2], w->matrix[2], 62500.0f);
        func_002DCF48(w->matrix, w->matrix);
        p = &a;
        for (i = 0; i < 20; i++)
            func_01B07730(&w->children[i], &w->actor, i, w->tracking.position, w->matrix);
        {
            /* DEBT(REG): Load the final horizontal scale in f0 before the other pulse fields. */
            register float finalX asm("$f0") = 5.0f;
            /* DEBT(REG): Hold the starting horizontal scale in f4 through the target load. */
            register float initialX asm("$f4") = 2.0f;
            void *target;
            p->pulse.finalX = finalX;
            p->pulse.initialX = initialX;
            p->pulse.initialY = 6.0f;
            p->pulse.finalY = 14.0f;
            p->pulse.initialGain = 1.0f;
            target = w->pulseTarget;
            a.pulse.finalGain = 0.0f;
            a.pulse.target = target;
            p->pulse.duration = 20.0f;
            a.pulse.flags = 0;
        }
        func_01B0B758(&p->pulse);
        w->stage++;
    }
    case 61: {
        int bits = 20000;
        for (i = 0; i < 20; i++) {
            Child *c = &w->children[i];
            bits &= c->state;
        }
        if (bits) {
            w->stage = 10000;
            goto again;
        }
        break;
    }
    case 10000:
        release10 = &w->transforms[3];
        func_01B12C08(&release10);
        release11 = &w->transforms[3];
        func_01B12B60(&release11);
        release12 = &w->transforms[1];
        func_01B12C08(&release12);
        release13 = &w->transforms[1];
        func_01B12B60(&release13);
        release14 = &w->transforms[0];
        func_01B12C08(&release14);
        release15 = &w->transforms[0];
        func_01B12B60(&release15);
        release16 = &w->positionNode;
        func_01B11120(&release16);
        release17 = &w->positionNode;
        func_01B11078(&release17);
        release18 = &w->tracking;
        func_01B0B6F0(&release18);
        release19 = &w->tracking;
        func_01B0B3A8(&release19);
        release20 = &w->actor;
        func_01B0DF60(&release20);
        release21 = &w->actor;
        func_01B0DE58(&release21);
        func_00103208(w->actor.actor);
        release22 = task->task;
        func_01B16B40(&release22);
        w->stage = 20000;
        break;
    }
    w->delay--;
}
