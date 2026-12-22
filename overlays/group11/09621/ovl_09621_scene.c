#include "common.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"
#include "vu0.h"
#include "ovl_resident.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    u8 pad[0x20];
    u32 state;
    u8 rest[0xcc];
} Child_09621_scene;
typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode_09621_scene;
typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2c[4];
} RotationNode_09621_scene;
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
} PositionNode_09621_scene;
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
    PositionNode_09621_scene positionNode;
    VectorNode_09621_scene actorScale, offset, scale, endOffset, endScale, initialScale;
    RotationNode_09621_scene sourceRotation, rotation, tilt;
    TrackingTransform tracking;
    ComponentTransformNode transforms[4];
    SceneAnimation effects[3];
    ResourceNode sound;
    void *pulseTarget;
    u8 padD8C[4];
    Child_09621_scene children[20];
} Scene_09621_scene;
typedef struct {
    void *task;
    Scene_09621_scene *work;
} Task_09621_scene;
typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs_09621_scene;
typedef struct {
    void *object, *parent, *source;
} NodeInit_09621_scene;

typedef union {
    PulseArgs_09621_scene pulse;
    struct {
        NodeInit_09621_scene init;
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
extern void func_01B0B260(void *);
extern void func_01B0B3A8(void *);
extern void func_01B0B3B0(void *);
extern void EgoNode_detach(void *);
extern void func_01B0B758(PulseArgs_09621_scene *);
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
extern void EgoNdPart_free(void *);
extern void EgoListItm_unlink(void *);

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

/* DEBT(FAKE): The dummy output keeps the X store ahead of the scale pointer.
 * The caller writes the actual pointer before submitting the transform. */
#define PREPARE_SCALE(node, message, factor) { \
    (node).value[0] = 1.0f; \
    (node).value[1] = 1.0f; \
    (node).value[2] = 1.0f; \
    (node).value[3] = (factor); \
    __asm__("" : "=m"((message).scale) : "f"(factor)); \
}

void func_01B07890(Task_09621_scene *task)
{
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4, *release5, *release6, *release7, *release8,
        *release9, *release10, *release11, *release12, *release13, *release14, *release15, *release16, *release17,
        *release18, *release19, *release20, *release21, *release22;
    Scene_09621_scene *w = task->work;
    int i;

again:
    switch (w->stage) {
    case 0:
        w->delay = 67;
        w->stage++;
    case 1: {
        Args *p;
        ComponentTransformInit *q;
        /* DEBT(REG): Keep the X angle in a2 while the transform message is filled. */
        register int x __asm__("$6");
        int y;
        int z;

        if (w->delay > 0)
            break;
        p = &a;
        /* DEBT(FAKE): The dummy output keeps both node addresses live before
         * the object store. The assignment below overwrites it immediately. */
        __asm__("" : "=m"(a.attach.init.object) : "r"(&w->tracking), "r"(&w->positionNode));
        /* DEBT(ORDER): Store the position node before the tracking source. */
        *(void *volatile *)&a.attach.init.object = &w->positionNode;
        /* DEBT(ORDER): Require the parent address before storing the source. */
        __asm__("" : : "r"(D_01B00BB0));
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
            register void *node __asm__("$4");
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

        {
            /* DEBT(ORDER): Load the sound resource header before filling the attachment fields. */
            struct Oef2Hdr *hdr = *(struct Oef2Hdr *volatile *)&D_01B0070C;
            /* DEBT(ORDER): Store the parent before the source. */
            *(void *volatile *)&p->resource.parent = D_01B00BB0;
            /* DEBT(ORDER): Keep the source store ahead of the target and header stores. */
            *(void *volatile *)&p->resource.source = D_01B00970;
            a.resource.target = &w->positionNode;
            a.resource.resource = hdr;
            p->resource.index = 1;
            a.resource.object = &w->sound;
        }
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
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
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
        PREPARE_SCALE(w->scale, a.transform, 0.5f);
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

        {
            Args *rampArgs;
            /* DEBT(ORDER): Form the actor address before storing the initial ramp value. */
            __asm__("" : : "r"(&w->actor));
            p->ramp.value = 1.0f;
            rampArgs = p;
            /* DEBT(ORDER): Finish the object store before copying the argument pointer. */
            __asm__("");
            a.ramp.object = &w->actor;
            p->ramp.duration = 10;
            func_01B0D840(rampArgs);
        }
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
        sceVu0SubVector(v, w->target, w->start);
        sceVu0ScaleVector(v, v, w->position);
        v[3] = 0.0f;
        sceVu0AddVector(w->tracking.position, w->start, v);
        sceVu0CopyVector(D_01B00CF0, w->tracking.position);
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
        sceVu0SubVector(v, w->target, w->start);
        sceVu0ScaleVector(v, v, w->position);
        v[3] = 0.0f;
        sceVu0AddVector(w->tracking.position, w->start, v);
        sceVu0CopyVector(D_01B00CF0, w->tracking.position);
        if (w->position >= 1.0f) {
            v[0] = 1.0f;
            a.tint.object = &w->effects[0];
            v[1] = 1.0f;
            v[3] = 0.0f;
            v[2] = 1.0f;
            a.tint.frames = 10;
            a.tint.values = v;
            func_01B15A78(&a.tint);
            sceVu0CopyVector(w->tracking.position, w->target);
            w->stage = 50;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 50: {
        Args *p;

        p = &a;
        {
            void *parent;
            void *obj;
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
        sceVu0ApplyMatrix(v, w->transforms[1].matrix, v);
        sceVu0AddVector(w->endOffset.value, w->positionNode.position, v);
        a.attach.init.object = &w->endScale;
        p->attach.init.parent = D_01B00BB0;
        func_01B10B58(p);
        a.transform.object = &w->transforms[2];
        PREPARE_SCALE(w->endScale, a.transform, 0.1f);
        p->transform.parent = D_01B00BB0;
        p->transform.componentData = D_01B00970;
        a.transform.position = &w->endOffset;
        a.transform.rotation = &w->rotation;
        a.transform.scale = &w->endScale;
        func_01B12B10(&p->transform);
        start_effect(&a.effect, &p->effect, &w->effects[1], &w->transforms[2], 10);
        func_01B15AE8(&p->effect);
        a.pulse.target = w->pulseTarget;
        p->pulse.initialX = 3.0f;
        p->pulse.finalX = 8.0f;
        p->pulse.initialGain = 1.0f;
        p->pulse.initialY = 3.0f;
        p->pulse.finalY = 8.0f;
        p->pulse.finalGain = 1.0f;
        p->pulse.duration = 15.0f;
        a.pulse.flags = 0;
        func_01B0B758(&p->pulse);
        w->delay = 30;
        w->stage++;
    }
    case 51:
        if (w->delay < 11) {
            release0 = &w->effects[0];
            EgoNdPart_free(&release0);
            release1 = &w->effects[0];
            func_01B15B38(&release1);
            w->initialScale.value[0] = 1.0f;
            w->initialScale.value[1] = 1.0f;
            w->initialScale.value[2] = 1.0f;
            w->initialScale.value[3] = 0.1f;
            if (!(w->effects[2].flags & 4)) {
                release2 = &w->effects[2];
                EgoNdPart_free(&release2);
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
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            EgoNdPart_free(&release4);
            release5 = &w->effects[2];
            func_01B15B38(&release5);
            w->stage = 10;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10: {
        Args *p;
        /* DEBT(REG): Reuse s0 for the tracking node once p holds the message. */
        register TrackingTransform *tracking __asm__("$16");
        /* DEBT(REG): Use the EE stack pointer to address the actor scratch vector. */
        register u8 *stack __asm__("$29");
        /* DEBT(REG): Use s7 for the reference vector in the final center calculation. */
        register float *base __asm__("$23");
        /* DEBT(REG): Accumulate the accepted actor count in s4 across calls. */
        register int count __asm__("$20");
        int i;
        float *start;
        float *center;
        /* DEBT(REG): Reload the center pointer in v0 for the final VU0 store. */
        register float *dst __asm__("$2");
        float *sum;
        float inverse;
        int limit;

        /* DEBT(REG): The message starts in s0 before its copy to s3. */
        register Args *initial __asm__("$16");

        initial = &a;
        /* DEBT(ORDER): Materialize the stack address before s0 is reused. */
        __asm__("" : : "r"(initial));
        p = initial;
        /* DEBT(ORDER): Materialize both the message and parent addresses before the stores. */
        __asm__("" :  : "r"(D_01B00970));
        tracking = &w->tracking;
        p->reparent.parent = D_01B00970;
        a.reparent.object = tracking;
        p->reparent.weight = 1.0f;
        func_01B0B260(p);
        a.update.object = tracking;
        a.update.tick = D_01B00CE0;
        func_01B0B3B0(p);
        sceVu0CopyVector(w->endOffset.value, w->positionNode.position);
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
            EgoNdPart_free(&release6);
        }
        release7 = &w->effects[1];
        func_01B15B38(&release7);
        i = 0;
        start = w->start;
        start_effect(&a.effect, &p->effect, &w->effects[1], &w->transforms[2], 9);
        func_01B15AE8(&p->effect);

        sceVu0CopyVector(start, w->tracking.position);
        center = v;
        sceVu0CopyVector(a.v[2], D_01B00900);
        limit = D_01B007C0;
        p->v[1][3] = 1.0f;
        a.v[1][0] = 0.0f;
        a.v[1][1] = 0.0f;
        a.v[1][2] = 0.0f;
        count = 0;
        if (limit > 0) {
            do {
                if (MsEffectGetTargetFlag(D_01B007C8[i])) {
                    /* DEBT(FAKE): In this EE frame v starts at sp and a.v[0] follows
                     * at sp+16. The call computes its address independently of p. */
                    MsGetChrBtlPos(D_01B007C8[i], (float *)(stack + sizeof(Vec)));
                    OVL_VEC3_OP("vsub", p->v[0], p->v[0], p->v[2]);
                    sum = a.v[1];
                    OVL_VEC3_OP("vadd", sum, sum, p->v[0]);
                    count++;
                }
                limit = D_01B007C0;
                i++;
            } while (i < limit);
        }
        base = p->v[2];

        sum = a.v[1];
        inverse = 1.0f / count;
        VU0_LQC2(31, 0, sum);
        VU0_LQC2(29, 0, p->v[0]);
        VU0_QMTC2(30, inverse);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, p->v[0]);
        dst = center;
        OVL_VEC3_OP("vadd", dst, base, p->v[0]);
        dst[3] = 1.0f;
        sceVu0SubVector(w->target, v, start);
        w->position = 0.0f;
        w->stage++;
        break;
    }
    case 11:
        w->position += 0.1f;
        sceVu0ScaleVector(v, w->target, w->position);
        sceVu0AddVector(w->tracking.position, w->start, v);
        w->tracking.position[3] = 1.0f;
        if (w->position >= 0.9f) {
            sceVu0AddVector(w->tracking.position, w->start, w->target);
            w->tracking.position[3] = 1.0f;
            w->stage = 60;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 60: {
        Args *p;

        if (!(w->effects[1].flags & 4)) {
            release8 = &w->effects[1];
            EgoNdPart_free(&release8);
        }
        release9 = &w->effects[1];
        func_01B15B38(&release9);
        sceVu0CopyMatrix(w->matrix, Ch_GetRootGlobalMatrix(w->actor.actor, 0));
        sceVu0ScaleVector(w->matrix[0], w->matrix[0], 62500.0f);
        sceVu0ScaleVector(w->matrix[1], w->matrix[1], 62500.0f);
        sceVu0ScaleVector(w->matrix[2], w->matrix[2], 62500.0f);
        sceVu0InversMatrix(w->matrix, w->matrix);
        p = &a;
        for (i = 0; i < 20; i++)
            func_01B07730(&w->children[i], &w->actor, i, w->tracking.position, w->matrix);
        {
            float initialX = 2.0f;
            float finalX = 5.0f;
            float initialY = 6.0f;
            float finalY = 14.0f;
            float initialGain = 1.0f;
            /* DEBT(ORDER): Keep the target load between the two horizontal scale stores. */
            volatile PulseArgs_09621_scene *ordered = &p->pulse;
            /* DEBT(REG): Reuse f0 for duration after storing the final horizontal scale. */
            register float duration __asm__("$f0");
            void *target;
            /* DEBT(FAKE): The dummy output schedules all five constants before the first store. */
            __asm__("" : "=m"(p->pulse.finalX)
                : "f"(finalX), "f"(initialX), "f"(initialY), "f"(finalY), "f"(initialGain));
            ordered->finalX = finalX;
            target = *(void *volatile *)&w->pulseTarget;
            ordered->initialX = initialX;
            ordered->initialY = initialY;
            ordered->finalY = finalY;
            ordered->initialGain = initialGain;
            /* DEBT(ORDER): Delay the reload of f0 until the initial gain is stored. */
            __asm__("" : "+m"(p->pulse.initialGain) : : "$f0");
            duration = 20.0f;
            /* DEBT(FAKE): Keep the duration load ahead of clearing the final gain. */
            __asm__("" : "=m"(a.pulse.finalGain));
            *(volatile float *)&a.pulse.finalGain = 0.0f;
            *(void *volatile *)&a.pulse.target = target;
            p->pulse.duration = duration;
            a.pulse.flags = 0;
        }
        func_01B0B758(&p->pulse);
        w->stage++;
    }
    case 61: {
        int bits = 20000;
        for (i = 0; i < 20; i++) {
            Child_09621_scene *c = &w->children[i];
            bits &= c->state;
        }
        if (bits) {
            w->stage = 10000;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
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
        EgoNode_detach(&release18);
        release19 = &w->tracking;
        func_01B0B3A8(&release19);
        release20 = &w->actor;
        func_01B0DF60(&release20);
        release21 = &w->actor;
        func_01B0DE58(&release21);
        Ch_Dispose(w->actor.actor);
        release22 = task->task;
        EgoListItm_unlink(&release22);
        w->stage = 20000;
        break;
    }
    w->delay--;
}
