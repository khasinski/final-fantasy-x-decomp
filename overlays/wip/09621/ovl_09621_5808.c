/* Parked at LEV 261. Remaining gap: the original's spill slots start at sp+84 (task, &w->bodyTransform and
 * &w->eye) and run to 116, while ours start at sp+96. In ee-gcc 991111, reload1.c gives a slot right after the
 * locals only to pseudos without a register when reload starts (alter_reg at line 789). It then rounds the
 * frame to 16 bytes at the top of each pass (line 871), and every later slot (line 929 and spills) comes after
 * that. Here every spill lands after the rounding, even though the global dump leaves task without a register.
 * Untested lead: the memory-equivalence path at lines 905-929. The original also spills one more pseudo, a
 * single &w->center shared by states 500 and 501 (sp+112). Hoisting addresses to function scope does not help. */
#include "common.h"
#include "effect_resource_nodes.h"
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
    u8 pad00[0x134];
    s32 camera;
    u8 pad138[8];
} CameraNode;

typedef struct {
    u8 pad00[0xF0];
    u32 flags;
    u8 padF4[0xC];
} EffectNode;

typedef struct {
    u8 pad00[0x18];
    u32 stage;
    s32 delay;
    s32 speedX;
    s32 speedY;
    float base;
    float speed;
    float accel;
    u8 pad34[0xC];
    Vec center;
    Vec direction;
    CameraNode camera;
    VectorNode focus;
    VectorNode glow;
    VectorNode flareScale;
    VectorNode flareOffset;
    RotationNode cameraRotation;
    RotationNode bodyRotation;
    ComponentTransformNode cameraTransform;
    ComponentTransformNode bodyTransform;
    ComponentTransformNode flareTransform;
    PositionNode eye;
    PositionNode target;
    EffectNode effect;
    ResourceNode sound;
    void *actor;
    void *pulseTarget;
} Work;

typedef struct {
    void *task;
    Work *work;
} Task;

typedef struct {
    u8 pad00[0x2C];
    float alpha;
    u8 pad30[0xC];
    float targetAlpha;
    u8 pad40[0x20];
    float scalar;
    float targetScalar;
    u8 pad68[8];
    void *source;
} Blur;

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
    struct { void *object; void *value; } pair;
    struct { void *object; int value; } word;
    struct { void *object; void *parent; float value; } camera;
    struct { void *object; float depth; float rate; int mode; } depth;
    struct { void *object; int mode; float colorRate; float scalarRate; } fade;
    struct { void *object; u8 dirty, tick; } update;
    struct { ResourceNode *object; int delay; } start;
    ComponentTransformInit transform;
    AnimationNodeInit effect;
    ResourceNodeInit resource;
    Vec v[3];
    struct { Vec position; Vec sum; Vec origin; } center;
} Args;

extern u8 D_01B00BB0[], D_01B00BD0[], D_01B00BF0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B008E0[],
    D_01B007C8[], D_01B00CE0;
extern Blur D_01B00C60;
extern AnimationPrograms *D_01B17EB4;
extern void *D_01B17EB8;
extern u8 D_01B17E88[];
extern float D_01B17E80;
extern struct Oef2Hdr *D_01B0070C;
extern int D_01B007C0;
extern Vec D_01B00900, D_01B00CF0, D_01B00D10;

extern void func_00118058(int);
extern void func_00118098(int, int);
extern void func_001A81E8(int, float);
extern void func_001B72F0(int, void *);
extern int func_001CE920(int);
extern void func_00293F10(int);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);
extern void func_01B0A6C8(void *);
extern void func_01B0B758(PulseArgs *);
extern void func_01B0BD80(void *);
extern void func_01B0BDA0(void *);
extern void func_01B0BE20(void *);
extern void func_01B0BE38(void *);
extern void func_01B0BFE0(void *);
extern void func_01B0C1C0(void *);
extern void func_01B0C270(void *);
extern void func_01B0C378(void *);
extern void func_01B0C938(void *);
extern void func_01B0D610(void *);
extern void func_01B0DA00(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B110B0(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(void *);
extern void func_01B15240(void *);
extern void func_01B15278(void *);
extern void func_01B15AE8(void *);
extern void func_01B15B38(void *);
extern void func_01B15C40(void *);
extern void func_01B16B40(void *);

#define BARRIER() __asm__ volatile("")
/* DEBT(ORDER): hides where the argument pointer points, so its stores stay ordered against the stores to D_01B00C60
 * and the work block, as in the original */
#define HIDE(x) __asm__("" : "+r"(x))
#define INIT(objectPtr, fn) { \
    a.attach.init.object = objectPtr; \
    p->attach.init.parent = D_01B00BD0; \
    fn(p); \
}

#define FADE(rate) { \
    a.fade.object = &D_01B00C60; \
    p->fade.scalarRate = 1.0f; \
    a.fade.mode = 0; \
    p->fade.colorRate = rate; \
    func_01B0A6C8(p); \
}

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

void func_01B05808(Task *task)
{
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4;
    Work *w = task->work;
    int i, count;

again:
    switch (w->stage) {
    case 0: {
        Args *p;
        ComponentTransformInit *q;

        func_00293F10(0);
        p = &a;
        a.attach.init.object = &w->glow;
        p->attach.init.parent = D_01B00BD0;
        func_01B10B58(p);
        p->pair.object = w->actor;
        a.pair.value = w->glow.value;
        func_01B0DA00(p);
        w->glow.value[3] = 1.0f;
        a.attach.init.object = &w->bodyRotation;
        p->attach.init.parent = D_01B00BD0;
        func_01B116C0(p);
        q = &a.attach.command;
        w->bodyRotation.angles[0] = 0;
        q->object = &w->bodyTransform;
        q->scale = D_01B00910;
        w->bodyRotation.angles[2] = 0;
        q->parent = D_01B00BD0;
        p->attach.command.position = &w->glow;
        w->bodyRotation.angles[1] = 0x10000;
        q->componentData = D_01B00970;
        p->attach.command.rotation = &w->bodyRotation;
        func_01B12B10(q);
        a.attach.init.object = &w->focus;
        p->attach.init.parent = D_01B00BD0;
        func_01B10B58(p);
        w->focus.value[3] = 1.0f;
        a.attach.init.object = &w->cameraRotation;
        p->attach.init.parent = D_01B00BD0;
        func_01B116C0(p);
        a.transform.position = &w->focus;
        a.transform.rotation = &w->cameraRotation;
        p->transform.scale = D_01B00910;
        a.transform.object = &w->cameraTransform;
        p->transform.parent = D_01B00BD0;
        a.transform.componentData = &w->bodyTransform;
        func_01B12B10(p);
        w->cameraTransform.state = 4;
        a.attach.init.source = &w->bodyTransform;
        a.attach.init.object = &w->eye;
        p->attach.init.parent = D_01B00BD0;
        func_01B11028(p);
        a.attach.init.source = &w->cameraTransform;
        a.attach.init.object = &w->target;
        p->attach.init.parent = D_01B00BD0;
        func_01B11028(p);
        p->camera.parent = D_01B00BD0;
        p->camera.value = 600.0f;
        a.camera.object = &w->camera;
        func_01B0C270(p);
        a.word.object = &w->camera;
        D_01B17EB8 = &w->camera;
        a.word.value = 0;
        func_01B0BE20(p);
        a.word.object = &w->camera;
        a.word.value = 0;
        func_01B0BE38(p);
        a.pair.object = &w->camera;
        a.pair.value = &w->eye;
        func_01B0BD80(p);
        a.pair.object = &w->camera;
        a.pair.value = &w->target;
        func_01B0BDA0(p);
        w->stage = 100;
        goto again;
    }
    case 100: {
        Args *p;

        w->eye.offset[0] = w->focus.value[0] = D_01B17E80;
        w->eye.offset[1] = w->focus.value[1] = -25.0f;
        w->eye.offset[2] = w->focus.value[2] = -12.0f;
        w->cameraRotation.angles[0] = 0x3400;
        w->speed = -30.0f;
        w->accel = 2048.0f;
        w->target.offset[2] = w->base = -40.0f;
        w->target.offset[1] = 0.0f;
        D_01B00C60.targetAlpha = 70.0f;
        D_01B00C60.scalar = 0.8f;
        D_01B00C60.targetScalar = 0.9f;
        w->cameraRotation.angles[1] = -0x1000;
        w->cameraRotation.angles[2] = 0;
        D_01B00C60.source = &w->eye;
        p = &a;
        HIDE(p);
        a.fade.object = &D_01B00C60;
        p->fade.colorRate = 0.1f;
        p->fade.scalarRate = 1.0f;
        w->target.offset[0] = 0.0f;
        D_01B00C60.alpha = 0.0f;
        a.fade.mode = 0;
        func_01B0A6C8(p);
        w->delay = 29;
        w->stage++;
    }
    case 101:
        w->target.offset[2] = w->base + w->speed;
        w->cameraRotation.angles[1] = -(int)(4096.0f - (2048.0f - w->accel));
        w->speed *= 0.9f;
        w->accel *= 0.9f;
        if (w->delay <= 0) {
            w->stage = 150;
            goto again;
        }
        break;
    case 150: {
        Args *p;

        p = &a;
        D_01B00C60.alpha = 0.0f;
        D_01B00C60.targetAlpha = 0.0f;
        FADE(1.0f);
        w->cameraRotation.angles[2] = 0;
        w->target.offset[0] = 0.0f;
        w->target.offset[1] = 0.0f;
        w->focus.value[0] = -15.0f;
        w->focus.value[1] = 25.7f;
        w->focus.value[2] = -57.0f;
        w->cameraRotation.angles[0] = -0x400;
        w->cameraRotation.angles[1] = -0x3000;
        w->target.offset[2] = -124.0f;
        func_00118058(1);
        func_00118098(0, 0x5000);
        func_00118098(1, 0x1D000);
        a.word.object = &w->camera;
        p->word.value = 0x600;
        func_01B0BFE0(p);
        w->delay = 140;
        w->stage++;
    }
    case 151:
        w->cameraRotation.angles[1] += 0x10;
        if (w->delay <= 0) {
            w->stage = 160;
            goto again;
        }
        break;
    case 160:
        a.word.object = &w->camera;
        a.word.value = 0;
        func_01B0BFE0(&a.word);
        func_00118058(0);
        w->eye.offset[0] = 5.0f;
        w->speed = -80.0f;
        w->eye.offset[1] = -30.0f;
        w->eye.offset[2] = -3.0f;
        w->cameraRotation.angles[0] = -0x400;
        w->delay = 180;
        w->stage++;
        w->focus.value[0] = 5.0f;
        w->focus.value[1] = -30.0f;
        w->focus.value[2] = -3.0f;
        w->cameraRotation.angles[1] = 0;
        w->cameraRotation.angles[2] = 0;
        w->base = -20.0f;
        w->target.offset[2] = -20.0f;
        w->target.offset[0] = 0.0f;
        w->target.offset[1] = 0.0f;
    case 161:
        w->target.offset[2] = w->base + (-80.0f - w->speed);
        w->cameraRotation.angles[1] -= 8;
        w->speed *= 0.97f;
        if (w->delay <= 0) {
            w->stage++;
            w->delay = 70;
            w->speed = 250.0f;
            w->base = w->target.offset[2];
        }
        break;
    case 162:
        w->speed *= 0.95f;
        w->cameraRotation.angles[1] -= 0x40;
        w->target.offset[2] = w->base - (250.0f - w->speed);
        if (w->delay <= 0) {
            w->stage = 170;
            goto again;
        }
        break;
    case 170: {
        Args *p;

        func_001A81E8(w->camera.camera, 300.0f);
        p = &a;
        p->depth.depth = 300.0f;
        a.depth.object = &w->camera;
        a.depth.rate = 0.0f;
        a.depth.mode = 0;
        func_01B0C1C0(p);
        D_01B00C60.alpha = 60.0f;
        D_01B00C60.targetAlpha = 0.0f;
        D_01B00C60.scalar = 1.0f;
        D_01B00C60.targetScalar = 1.0f;
        FADE(1.0f);
        func_002DD0B0(w->focus.value, D_01B00CF0);
        w->cameraRotation.angles[1] = 0;
        w->cameraRotation.angles[2] = 0;
        w->cameraRotation.angles[0] = -0x2400;
        w->target.offset[0] = 50.0f;
        w->target.offset[1] = -50.0f;
        w->target.offset[2] = 500.0f;
        INIT(&w->flareOffset, func_01B10B58);
        a.update.object = &w->target;
        a.update.tick = D_01B00CE0 + 1;
        func_01B110B0(p);
        func_002DD0B0(w->flareOffset.value, w->target.position);
        w->flareScale.value[0] = 1.0f;
        w->flareScale.value[1] = 1.0f;
        w->flareScale.value[2] = 1.0f;
        w->flareScale.value[3] = 0.28f;
        INIT(&w->flareScale, func_01B10B58);
        w->flareScale.value[2] = 1.0f;
        a.transform.object = &w->flareTransform;
        p->transform.componentData = D_01B00970;
        w->flareScale.value[1] = 1.0f;
        w->flareScale.value[0] = 1.0f;
        p->transform.parent = D_01B00BD0;
        w->flareScale.value[3] = 0.28f;
        a.transform.position = &w->flareOffset;
        p->transform.rotation = D_01B00940;
        a.transform.scale = &w->flareScale;
        func_01B12B10(p);
        start_effect(&a.effect, &p->effect, (AnimationNode *)&w->effect, &w->flareTransform, 3);
        func_01B15AE8(p);

        w->delay = 50;
        w->stage++;
    }
    case 171:
        if (w->delay <= 0) {
            Args *p = &a;
            p->pulse.initialY = 4.0f;
            p->pulse.finalY = 8.0f;
            a.pulse.initialGain = 0.0f;
            p->pulse.initialX = 4.0f;
            p->pulse.finalX = 8.0f;
            a.pulse.target = w->pulseTarget;
            p->pulse.finalGain = 1.0f;
            p->pulse.duration = 35.0f;
            a.pulse.flags = 0;
            func_01B0B758(&p->pulse);
            w->delay = 70;
            w->stage++;
        }
        v[1] = 100.0f;
        v[2] = -20.0f;
        v[0] = 0.0f;
        v[3] = 0.0f;
        func_002DCE08(v, w->cameraTransform.matrix, v);
        func_002DD020(w->eye.offset, D_01B00CF0, v);
        break;
    case 172:
        if (w->delay < 41) {
            Args *p = &a;
            p->pulse.initialGain = 1.0f;
            p->pulse.initialX = 4.0f;
            p->pulse.initialY = 4.0f;
            p->pulse.finalX = 8.0f;
            p->pulse.finalY = 8.0f;
            a.pulse.finalGain = 0.0f;
            a.pulse.flags = 0;
            p->pulse.duration = 30.0f;
            p->pulse.target = w->pulseTarget;
            func_01B0B758(&a.pulse);
            w->stage++;
        }
    case 173:
        v[1] = 100.0f;
        v[2] = -20.0f;
        v[0] = 0.0f;
        v[3] = 0.0f;
        func_002DCE08(v, w->cameraTransform.matrix, v);
        func_002DD020(w->eye.offset, D_01B00CF0, v);
        if (w->delay <= 0) {
            w->stage = 410;
            goto again;
        }
        break;
    case 410: {
        Args *p;

        func_001A81E8(w->camera.camera, 380.0f);
        p = &a;
        p->depth.depth = 380.0f;
        a.depth.object = &w->camera;
        a.depth.rate = 0.0f;
        a.depth.mode = 0;
        func_01B0C1C0(p);
        w->delay = 40;
        w->stage++;
        w->cameraRotation.angles[1] = 0x1000;
        w->cameraRotation.angles[2] = 0;
        w->focus.value[2] = 0.0f;
        w->cameraRotation.angles[0] = 0x1000;
        w->focus.value[1] = -250.0f;
        w->target.offset[0] = w->eye.offset[2] = w->eye.offset[0] = w->target.offset[1] = w->focus.value[0] = 0.0f;
        w->eye.offset[1] = -250.0f;
        w->base = -50.0f;
        w->target.offset[2] = -50.0f;
        ((ResourceNodeInit *)&a)->parent = D_01B00BB0;
        w->speed = -3.0f;
        ((ResourceNodeInit *)&a)->source = D_01B00970;
        p->resource.resource = D_01B0070C;
        a.resource.index = 2;
        p->resource.target = D_01B008E0;
        a.resource.object = &w->sound;
        func_01B15278(p);
        w->sound.flags |= 6;
        a.start.object = &w->sound;
        a.start.delay = 0;
        func_01B15240(p);
    }
    case 411:
        if (w->delay < 40) {
            release0 = &w->effect;
            func_01B15C40(&release0);
            release1 = &w->effect;
            func_01B15B38(&release1);
            w->stage++;
        }
    case 412:
        w->base += w->speed;
        w->target.offset[2] = w->base;
        w->speed *= 0.98f;
        if (w->delay <= 0) {
            Args *p = &a;
            HIDE(p);
            a.depth.object = &w->camera;
            a.depth.depth = 600.0f;
            p->depth.rate = 0.95f;
            a.depth.mode = 0;
            func_01B0C1C0(p);
            w->delay = 40;
            w->stage++;
            w->speedX = 0;
            w->speedY = 0;
        }
        break;
    case 413:
        w->base += w->speed;
        w->target.offset[2] = w->base;
        w->speed *= 0.98f;
        w->speedX += 0x10;
        w->cameraRotation.angles[0] += w->speedX;
        if (w->cameraRotation.angles[0] >= 0x2E00)
            w->cameraRotation.angles[0] = 0x2E00;
        w->speedY += 4;
        w->cameraRotation.angles[1] -= w->speedY;
        if (w->cameraRotation.angles[1] <= 0x600)
            w->cameraRotation.angles[1] = 0x600;
        if (w->delay <= 0) {
            w->delay = 30;
            w->base = w->target.offset[2];
            w->stage = 414;
            w->speed = 250.0f;
            w->accel = -w->speed;
        }
        break;
    case 414:
        w->cameraRotation.angles[0] += 0x100;
        if (w->cameraRotation.angles[0] >= 0x2E00)
            w->cameraRotation.angles[0] = 0x2E00;
        w->cameraRotation.angles[1] -= 0x40;
        if (w->cameraRotation.angles[1] <= 0x600)
            w->cameraRotation.angles[1] = 0x600;
        w->accel *= 0.9f;
        w->target.offset[2] = w->base - (w->speed + w->accel);
        if (w->delay <= 0) {
            w->stage = 500;
            goto again;
        }
        break;
    case 500: {
        Args *p;
        float *center;
        float inverse;

        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = -280.0f;
        v[3] = 0.0f;
        count = 0;
        func_002DCE08(v, w->cameraTransform.matrix, v);
        func_002DD020(w->focus.value, w->focus.value, v);
        center = w->center;
        func_002DD020(w->eye.offset, w->eye.offset, v);
        w->target.offset[2] -= -280.0f;
        p = &a;
        func_002DD0B0(a.center.origin, D_01B00900);
        a.center.sum[0] = 0.0f;
        a.center.sum[1] = 0.0f;
        a.center.sum[2] = 0.0f;
        p->center.sum[3] = 1.0f;
        for (i = 0; i < D_01B007C0; i++) {
            if (func_001CE920(D_01B007C8[i])) {
                func_001B72F0(D_01B007C8[i], a.center.position);
                OVL_VEC3_OP("vsub", p->center.position, p->center.position, p->center.origin);
                OVL_VEC3_OP("vadd", a.center.sum, p->center.sum, p->center.position);
                count++;
            }
        }
        inverse = 1.0f / count;
        VU0_LQC2(31, 0, a.center.sum);
        VU0_LQC2(29, 0, p->center.position);
        VU0_QMTC2(30, inverse);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, p->center.position);
        OVL_VEC3_OP("vadd", center, p->center.origin, p->center.position);
        center[3] = 1.0f;
        func_002DD038(center, center, w->bodyTransform.matrix[3]);
        w->center[3] = 1.0f;
        func_002DD038(w->direction, w->focus.value, center);
        w->stage++;
        w->speedX = 0;
        w->base = 1.0f;
        w->delay = 290;
    }
    case 501:
        w->base -= 0.005f;
        if (w->base <= 0.0f) {
            w->base = 0.0f;
            w->stage++;
        }
        func_002DD068(v, w->direction, w->base);
        func_002DD020(w->focus.value, w->center, v);
        func_002DD0B0(w->eye.offset, w->focus.value);
    case 502:
        w->speedX += 3;
        if (w->speedX >= 0x80)
            w->speedX = 0x80;
        w->cameraRotation.angles[1] += w->speedX;
        if (w->delay <= 0) {
            w->stage = 600;
            goto again;
        }
        break;
    case 600: {
        Args *p;

        p = &a;
        D_01B00C60.alpha = 0.0f;
        D_01B00C60.targetAlpha = 0.0f;
        FADE(1.0f);
        w->cameraRotation.angles[0] = 0;
        w->cameraRotation.angles[1] = 0x3600;
        w->focus.value[1] = -80.0f;
        w->cameraRotation.angles[2] = -0x2400;
        w->focus.value[2] = 0.0f;
        w->target.offset[0] = w->eye.offset[2] = w->eye.offset[0] = w->target.offset[1] = w->focus.value[0] = 0.0f;
        w->target.offset[2] = -200.0f;
        w->eye.offset[1] = -80.0f;
        p->word.object = w->actor;
        a.word.value = 0;
        func_01B0D610(&a.word);
        w->delay = 90;
        w->stage++;
    }
    case 601:
        if (w->delay <= 0) {
            w->stage = 10000;
            goto again;
        }
        break;
    case 10000:
        w->delay = 0;
        w->stage = 10001;
    case 10001:
        if (w->delay <= 0) {
            release2 = &w->camera;
            func_01B0C938(&release2);
            release3 = &w->camera;
            func_01B0C378(&release3);
            release4 = task->task;
            func_01B16B40(&release4);
        }
        break;
    }
    func_002DD0B0(D_01B00D10, w->eye.position);
    w->delay--;
}
