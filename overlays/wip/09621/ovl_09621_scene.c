#include "common.h"
#include "../../effect_resource_nodes.h"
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
    void *resource;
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
extern void *D_01B17EB4;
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
#define INIT(objectPtr, fn) do { \
    a.attach.init.object = objectPtr; \
    a.attach.init.parent = D_01B00BB0; \
    fn(&a.attach.init); \
} while (0)
#define OBJECT(dest, data, pos, rot, scaleNode) do { \
    a.transform.object = dest; \
    a.transform.parent = D_01B00BB0; \
    a.transform.componentData = data; \
    a.transform.position = pos; \
    a.transform.rotation = rot; \
    a.transform.scale = scaleNode; \
    func_01B12B10(&a.transform); \
} while (0)
#define EFFECT(dest, transformNode, id) do { \
    a.effect.object = dest; \
    a.effect.parent = D_01B00BF0; \
    a.effect.transform = transformNode; \
    a.effect.resource = D_01B17EB4; \
    a.effect.data = D_01B17E88; \
    a.effect.index = id; \
    func_01B15AE8(&a.effect); \
} while (0)
#define RELEASE(n, dest, fn) do { \
    release##n = dest; \
    fn(&release##n); \
} while (0)
#define GAIN(vec, gain) do { \
    (vec)[0] = 1; \
    (vec)[1] = 1; \
    (vec)[2] = 1; \
    (vec)[3] = gain; \
} while (0)
#define UNIT_EFFECT(dest) do { \
    v[0] = v[1] = v[2] = 1; \
    v[3] = 0; \
    a.tint.object = dest; \
    a.tint.values = v; \
    a.tint.frames = 10; \
    func_01B15A78(&a.tint); \
} while (0)
#define PULSE(x, y, z, t, u, last) \
    do { \
        a.pulse.target = w->pulseTarget; \
        a.pulse.initialX = x; \
        a.pulse.finalX = y; \
        a.pulse.initialY = z; \
        a.pulse.finalY = t; \
        a.pulse.initialGain = 1; \
        a.pulse.finalGain = u; \
        a.pulse.duration = last; \
        a.pulse.flags = 0; \
        func_01B0B758(&a.pulse); \
    } while (0)
#define VOP(op, out, left, right) \
    do { \
        VU0_LQC2(1, 0, left); \
        VU0_LQC2(2, 0, right); \
        VU0_LQC2(3, 0, out); \
        VU0_OP(op ".xyz $vf3,$vf1,$vf2"); \
        VU0_SQC2(3, 0, out); \
    } while (0)
void func_01B07890(Task *task) {
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4, *release5, *release6, *release7, *release8, *release9, *release10, *release11, *release12, *release13, *release14, *release15, *release16, *release17, *release18, *release19, *release20, *release21, *release22;
    Scene *w = task->work;
    int i, bits;
again:
    switch (w->stage) {
    case 0:
        w->delay = 67;
        w->stage++;
    case 1:
        if (w->delay > 0)
            break;
        a.attach.init.source = &w->tracking;
        INIT(&w->positionNode, func_01B11028);
        w->positionNode.angles[0] = w->positionNode.angles[1] = w->positionNode.angles[2] = 0;
        INIT(&w->rotation, func_01B116C0);
        w->rotation.angles[0] = w->sourceRotation.angles[0];
        w->rotation.angles[1] = (u32)w->sourceRotation.angles[1] + 0x4000;
        w->rotation.angles[2] = w->sourceRotation.angles[2];
        a.attach.command.object = &w->transforms[0];
        a.attach.command.parent = D_01B00BB0;
        a.attach.command.componentData = D_01B00970;
        a.attach.command.position = &w->positionNode;
        a.attach.command.rotation = &w->rotation;
        a.attach.command.scale = D_01B00910;
        func_01B12B10(&a.attach.command);
        w->transforms[0].state = w->tracking.base.state;
        INIT(&w->initialScale, func_01B10B58);
        GAIN(w->initialScale.value, 0.1f);
        OBJECT(&w->transforms[3], D_01B00970, &w->positionNode, D_01B00940, &w->initialScale);
        EFFECT(&w->effects[2], &w->transforms[3], 2);
        a.resource.object = &w->sound;
        a.resource.parent = D_01B00BB0;
        a.resource.source = D_01B00970;
        a.resource.target = &w->positionNode;
        a.resource.resource = D_01B0070C;
        a.resource.index = 1;
        func_01B15278(&a.resource);
        a.start.object = &w->sound;
        a.start.delay = 0;
        func_01B15240(&a.start);
        w->delay = 30;
        w->stage++;
        break;
    case 2:
        if (w->delay <= 0) {
            w->stage = 20;
            goto again;
        }
        break;
    case 20:
        INIT(&w->offset, func_01B10B58);
        w->offset.value[0] = w->offset.value[1] = w->offset.value[2] = 0;
        w->offset.value[3] = 1;
        INIT(&w->scale, func_01B10B58);
        GAIN(w->scale.value, 0.5f);
        OBJECT(&w->transforms[1], &w->transforms[0], &w->offset, D_01B00940, &w->scale);
        w->transforms[1].state = w->transforms[0].state;
        EFFECT(&w->effects[0], &w->transforms[1], 1);
        a.ramp.object = &w->actor;
        a.ramp.value = 1;
        a.ramp.duration = 10;
        func_01B0D840(&a.ramp);
        w->baseA = w->actorScale.value[3];
        w->baseB = w->scale.value[3];
        w->actorScale.value[3] = w->scale.value[3] = w->position = w->speed = w->accel = w->fade = w->fadeSpeed = w->fadeAccel = 0;
        w->stage++;
    case 21:
        w->accel += 0.00001f;
        w->speed += w->accel;
        w->position += w->speed;
        func_002DD038(v, w->target, w->start);
        func_002DD068(v, v, w->position);
        v[3] = 0;
        func_002DD020(w->tracking.position, w->start, v);
        func_002DD0B0(D_01B00CF0, w->tracking.position);
        w->fadeAccel += 0.00004f;
        w->fadeSpeed += w->fadeAccel;
        w->fade += w->fadeSpeed;
        if (w->fade >= 1) {
            w->fade = 1;
            w->stage++;
        }
        w->actorScale.value[3] = w->baseA * w->fade;
        w->scale.value[3] = w->baseB * w->fade;
        break;
    case 22:
        w->position += w->speed;
        func_002DD038(v, w->target, w->start);
        func_002DD068(v, v, w->position);
        v[3] = 0;
        func_002DD020(w->tracking.position, w->start, v);
        func_002DD0B0(D_01B00CF0, w->tracking.position);
        if (w->position >= 1) {
            UNIT_EFFECT(&w->effects[0]);
            func_002DD0B0(w->tracking.position, w->target);
            w->stage = 50;
            goto again;
        }
        break;
    case 50:
        a.reparent.object = &w->tracking;
        a.reparent.parent = w->resource;
        a.reparent.weight = 0.25f;
        func_01B0B260(&a.reparent);
        INIT(&w->endOffset, func_01B10B58);
        v[0] = v[1] = v[3] = 0;
        v[2] = -100;
        func_002DCE08(v, w->transforms[1].matrix, v);
        func_002DD020(w->endOffset.value, w->positionNode.position, v);
        INIT(&w->endScale, func_01B10B58);
        GAIN(w->endScale.value, 0.1f);
        OBJECT(&w->transforms[2], D_01B00970, &w->endOffset, &w->rotation, &w->endScale);
        EFFECT(&w->effects[1], &w->transforms[2], 10);
        PULSE(3, 8, 3, 8, 1, 15);
        w->delay = 30;
        w->stage++;
    case 51:
        if (w->delay < 11) {
            RELEASE(0, &w->effects[0], func_01B15C40);
            RELEASE(1, &w->effects[0], func_01B15B38);
            GAIN(w->initialScale.value, 0.1f);
            if (!(w->effects[2].flags & 4))
                RELEASE(2, &w->effects[2], func_01B15C40);
            RELEASE(3, &w->effects[2], func_01B15B38);
            EFFECT(&w->effects[2], &w->transforms[3], 11);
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
        w->stage = 31;
        w->delay = 31;
    case 31:
        if (w->delay < 11) {
            UNIT_EFFECT(&w->effects[2]);
            w->stage++;
        }
        break;
    case 32:
        if (w->delay <= 0) {
            RELEASE(4, &w->effects[2], func_01B15C40);
            RELEASE(5, &w->effects[2], func_01B15B38);
            w->stage = 10;
            goto again;
        }
        break;
    case 10: {
        int count = 0;
        a.reparent.object = &w->tracking;
        a.reparent.parent = D_01B00970;
        a.reparent.weight = 1;
        func_01B0B260(&a.reparent);
        a.update.object = &w->tracking;
        a.update.tick = D_01B00CE0;
        func_01B0B3B0(&a.update);
        func_002DD0B0(w->endOffset.value, w->positionNode.position);
        GAIN(w->endScale.value, 0.1f);
        w->rotation.angles[0] = 0x3000;
        w->rotation.angles[1] = 0x1000;
        w->rotation.angles[2] = 0;
        w->transforms[2].state = 1;
        if (!(w->effects[1].flags & 4))
            RELEASE(6, &w->effects[1], func_01B15C40);
        RELEASE(7, &w->effects[1], func_01B15B38);
        EFFECT(&w->effects[1], &w->transforms[2], 9);
        func_002DD0B0(w->start, w->tracking.position);
        func_002DD0B0(a.v[2], D_01B00900);
        a.v[1][0] = a.v[1][1] = a.v[1][2] = 0;
        a.v[1][3] = 1;
        for (i = 0; i < D_01B007C0; i++)
            if (func_001CE920(D_01B007C8[i])) {
                func_001B72F0(D_01B007C8[i], a.v[0]);
                VOP("vsub", a.v[0], a.v[0], a.v[2]);
                VOP("vadd", a.v[1], a.v[1], a.v[0]);
                count++;
            }
        VU0_LQC2(31, 0, a.v[1]);
        VU0_LQC2(29, 0, a.v[0]);
        VU0_QMTC2(30, 1.0f / count);
        VU0_OP("vmulx.xyz $vf29,$vf31,$vf30x");
        VU0_SQC2(29, 0, a.v[0]);
        VOP("vadd", v, a.v[2], a.v[0]);
        v[3] = 1;
        func_002DD038(w->target, v, w->start);
        w->position = 0;
        w->stage++;
        break;
    }
    case 11:
        w->position += 0.1f;
        func_002DD068(v, w->target, w->position);
        func_002DD020(w->tracking.position, w->start, v);
        w->tracking.position[3] = 1;
        if (w->position >= 0.9f) {
            func_002DD020(w->tracking.position, w->start, w->target);
            w->tracking.position[3] = 1;
            w->stage = 60;
            goto again;
        }
        break;
    case 60:
        if (!(w->effects[1].flags & 4))
            RELEASE(8, &w->effects[1], func_01B15C40);
        RELEASE(9, &w->effects[1], func_01B15B38);
        func_002DD0C0(w->matrix, func_00107378(w->actor.actor, 0));
        func_002DD068(w->matrix[0], w->matrix[0], 62500);
        func_002DD068(w->matrix[1], w->matrix[1], 62500);
        func_002DD068(w->matrix[2], w->matrix[2], 62500);
        func_002DCF48(w->matrix, w->matrix);
        for (i = 0; i < 20; i++)
            func_01B07730(&w->children[i], &w->actor, i, w->tracking.position, w->matrix);
        PULSE(2, 5, 6, 14, 0, 20);
        w->stage++;
    case 61:
        bits = 20000;
        for (i = 0; i < 20; i++)
            bits &= w->children[i].state;
        if (bits) {
            w->stage = 10000;
            goto again;
        }
        break;
    case 10000:
        RELEASE(10, &w->transforms[3], func_01B12C08);
        RELEASE(11, &w->transforms[3], func_01B12B60);
        RELEASE(12, &w->transforms[1], func_01B12C08);
        RELEASE(13, &w->transforms[1], func_01B12B60);
        RELEASE(14, &w->transforms[0], func_01B12C08);
        RELEASE(15, &w->transforms[0], func_01B12B60);
        RELEASE(16, &w->positionNode, func_01B11120);
        RELEASE(17, &w->positionNode, func_01B11078);
        RELEASE(18, &w->tracking, func_01B0B6F0);
        RELEASE(19, &w->tracking, func_01B0B3A8);
        RELEASE(20, &w->actor, func_01B0DF60);
        RELEASE(21, &w->actor, func_01B0DE58);
        func_00103208(w->actor.actor);
        release22 = task->task;
        func_01B16B40(&release22);
        w->stage = 20000;
        break;
    }
    w->delay = (int)((u32)w->delay - 1);
}
