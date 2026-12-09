#include "vu0.h"
#include "position_trail.h"
#include "effect_character.h"

/* Constructor 1BFD0 initializes the motion, rotation and transform nodes.
 * 1B880 constructs the trailing effect in-place at offset 0x550. */
typedef struct {
    u8 pad00[0x18];
    u32 phase;
    int timer, index;
    float speed, weight;
    P5Chr *target;
    void *owner;
    u8 pad34[0xC];
    float targetPosition[4];
    P6Node30 position, scale, motion, acceleration;
    P6RotNode30 rotation, angularVelocity;
    P6Obj150 transform;
    u8 trackingComponent[0x150];
    float blend;
    u8 pad414[0xC];
    P6PartObj impactDrawable;
    u8 drawableComponent[0x30];
    PositionTrail trail;
} Effect;

typedef char CheckImpactOffset[(offsetof(Effect, impactDrawable) == 0x420) ? 1 : -1];
typedef char CheckTrailOffset[(offsetof(Effect, trail) == 0x550) ? 1 : -1];

typedef struct {
    void *node;
    Effect *effect;
} Update;

/* 1EC60 stores the first value and the end-minus-start delta of each
 * range on the owner, then uses the final word to enable flag bit 1. */
typedef struct {
    void *owner;
    float firstStart, firstEnd;
    float secondStart, secondEnd;
    float duration;
    int enableSecondFlag;
} ImpactRangeUpdate;

typedef union {
    struct {
        void *prefix[4];
        P6PartArg part;
    } create;
    ImpactRangeUpdate impact;
    P5Args characterPosition;
} Message;

extern P6PartRes *D_01B2E0D4;
extern P6Node D_01B00B28;
extern struct HeapMgr D_01B2E0A8;
extern float func_001ACED8(void);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern float func_002DCEA0(void *, void *);
extern void func_002DCFF8(void *, void *, void *, float);
extern void func_002DD068(void *, void *, float);
extern void func_01B224C0(P5Args *);
extern void func_01B1B880(PositionTrail *, P6Obj150 *);
extern void func_01B20B60(void *);
extern void func_01B209E8(void *);
extern void func_01B26DB8(void *);
extern void func_01B26CC0(void *);
extern void func_01B27F20(void *);
extern void func_01B27E78(void *);
extern void func_01B2BC98(P6PartArg *);
extern void func_01B1EC60(ImpactRangeUpdate *);
extern void func_01B28DB8(void *);
extern void func_01B28D10(void *);
extern void func_01B27968(void *);
extern void func_01B278C0(void *);
extern void func_01B26338(void *);
extern void func_01B26240(void *);
extern void func_01B20900(void *);
extern void func_01B20738(void *);
extern void func_01B2CCF0(void *);
extern void func_01B2CCC8(void *);

/* Return the length of the three spatial components. */
static inline float length_xyz(void *point)
{
    int bits;
    float result;
    VU0_LQC2(31, 0, point);
    VU0_OP("vmul.xyz $vf31, $vf31, $vf31");
    VU0_OP("vaddy.x $vf31, $vf31, $vf31");
    VU0_OP("vaddz.x $vf31, $vf31, $vf31");
    VU0_OP("vsqrt Q, $vf31x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf31, $vf0, Q");
    VU0_QMFC2(bits, 31);
    /* DEBT(FAKE): Handwritten template uses mtc1 to control the emitted instructions. */
    __asm__ volatile("mtc1 %1, %0" : "=f"(result) : "r"(bits));
    return result;
}

void ovl_09431_homing_update(Update *ctx)
{
    float point[4], direction[4];
    Message msg;
    void *parts[18];
    Effect *obj = ctx->effect;
    float distance, scale;

again:
    switch (obj->phase) {
    case 0:
        obj->phase++;
        /* fall through */
    case 1:
        if (obj->rotation.v.x <= 0x4000) {
            obj->phase = 0x10;
            goto again;
        }
        break;
    case 0x10:
        obj->angularVelocity.v.x = 0;
        obj->angularVelocity.v.y = (u32)obj->index << 13;
        obj->acceleration.v.y = -0.25f;
        obj->speed = func_001ACED8() - 0.5f;
        obj->phase++;
        /* fall through */
    case 0x11:
        if (-obj->speed <= obj->motion.v.y)
            break;
        obj->phase = 0x20;
        goto again;
    case 0x20:
        msg.characterPosition.c = obj->target;
        msg.characterPosition.a[0].fp = obj->targetPosition;
        func_01B224C0(&msg.characterPosition);
        point[0] = 0.0f;
        point[1] = -12.0f / obj->transform.n2->v.w;
        point[2] = 0.0f;
        point[3] = 0.0f;
        func_002DCE08(point, obj->transform.mA0, point);
        obj->motion.v.x += point[0];
        obj->motion.v.z += point[2];
        {
            /* DEBT(REG): Keep vector in $3 for the length_xyz operands. */
            register void *vector __asm__("$3") = &obj->motion.v;
            /* DEBT(ORDER): Keep vector live across this point. */
            __asm__("" : "+r"(vector));
            obj->speed = length_xyz(vector);
        }
        obj->weight = 1.0f;
        func_01B1B880(&obj->trail, &obj->transform);
        obj->phase++;
        break;
    case 0x21:
        obj->speed += 0.7f;
        func_002DD038(point, obj->targetPosition, &obj->position.v);
        distance = length_xyz(point);
        func_002DCEC8(point, point);
        func_002DCEC8(direction, &obj->motion.v);
        if (func_002DCEA0(point, direction) < 0.0f || distance <= 15.0f) {
            obj->phase = 0x50;
            goto again;
        }
        scale = obj->weight;
        obj->weight = scale * 0.75f;
        obj->blend = 1.0f - scale;
        func_002DCFF8(point, direction, point, 0.75f);
        func_002DCEC8(point, point);
        func_002DD068(point, point, obj->speed);
        obj->motion.v.x = point[0];
        obj->motion.v.y = point[1];
        obj->motion.v.z = point[2];
        break;
    case 0x50:
        parts[0] = obj->drawableComponent;
        func_01B20B60(&parts[0]);
        parts[1] = obj->drawableComponent;
        func_01B209E8(&parts[1]);
        parts[2] = &obj->acceleration;
        func_01B26DB8(&parts[2]);
        parts[3] = &obj->acceleration;
        func_01B26CC0(&parts[3]);
        {
            float zero = 0.0f;
            obj->motion.v.z = zero;
            obj->motion.v.y = zero;
            obj->motion.v.x = zero;
            obj->motion.v.w = zero;
        }
        parts[4] = &obj->angularVelocity;
        func_01B27F20(&parts[4]);
        parts[5] = &obj->angularVelocity;
        func_01B27E78(&parts[5]);
        {
            P6PartArg *create;
            void *owner;
            float factor = ((func_001ACED8() - 0.99f) * 0.8f + 0.4f) * 1000.0f;
            /* DEBT(REG): Keep resource in $9 for the assignment from D_01B2E0D4. */
            register P6PartRes *resource __asm__("$9");
            float newScale = obj->scale.v.w * factor;
            P6Node *parent;
            /* DEBT(REG): Keep part in $7 for the assignment from &obj->transform. */
            register P6Obj150 *part __asm__("$7");
            /* DEBT(REG): Keep the particle heap in $6 for the assignment from D_01B2E0A8. */
            register struct HeapMgr *heap __asm__("$6");
            /* DEBT(REG): Keep the particle index in $8 through initialization. */
            register int particleIndex __asm__("$8");
            resource = D_01B2E0D4;
            /* DEBT(ORDER): Keep resource live across this point. */
            __asm__("" : "+r"(resource));
            msg.create.part.res = resource;
            create = &msg.create.part;
            particleIndex = 5;
            part = &obj->transform;
            /* DEBT(ORDER): Keep part live across this point. */
            __asm__("" : "+r"(part));
            {
                P6PartObj *node = &obj->impactDrawable;
                /* DEBT(ORDER): Keep node live across this point. */
                __asm__("" : "+r"(node));
                msg.create.part.obj = node;
            }
            /* DEBT(ORDER): Keep create live across this point. */
            __asm__("" : "+r"(create));
            parent = &D_01B00B28;
            /* DEBT(ORDER): Keep parent live across this point. */
            __asm__("" : "+r"(parent));
            heap = &D_01B2E0A8;
            /* DEBT(ORDER): Require the heap pointer at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(heap));
            create->transform = part;
            create->heap = heap;
            create->idx = particleIndex;
            create->parent = parent;
            obj->scale.v.w = newScale;
            func_01B2BC98(create);
            owner = obj->owner;
            distance = obj->scale.v.w;
            msg.impact.firstEnd = distance * 3.0f;
            msg.impact.secondStart = distance * 3.0f;
            msg.impact.secondEnd = distance * 7.0f;
            msg.impact.firstStart = distance;
            msg.impact.duration = 20.0f;
            msg.impact.owner = owner;
            msg.impact.enableSecondFlag = 0;
            func_01B1EC60(&msg.impact);
        }
        obj->timer = 20;
        obj->phase++;
        break;
    case 0x51:
        if (obj->timer <= 0) {
            obj->trail.state = 0x1000;
            obj->phase = 0x1000;
            goto again;
        }
        break;
    case 0x1000:
        if ((obj->impactDrawable.flags & 4) && (obj->trail.state & 0x2000)) {
            parts[6] = &obj->transform;
            func_01B28DB8(&parts[6]);
            parts[7] = &obj->transform;
            func_01B28D10(&parts[7]);
            parts[8] = &obj->rotation;
            func_01B27968(&parts[8]);
            parts[9] = &obj->rotation;
            func_01B278C0(&parts[9]);
            parts[10] = &obj->scale;
            func_01B26338(&parts[10]);
            parts[11] = &obj->scale;
            func_01B26240(&parts[11]);
            parts[12] = obj->trackingComponent;
            func_01B20900(&parts[12]);
            parts[13] = obj->trackingComponent;
            func_01B20738(&parts[13]);
            parts[14] = &obj->position;
            func_01B26338(&parts[14]);
            parts[15] = &obj->position;
            func_01B26240(&parts[15]);
            parts[16] = ctx->node;
            func_01B2CCF0(&parts[16]);
            parts[17] = ctx->node;
            func_01B2CCC8(&parts[17]);
            obj->phase = 0x2000;
        }
        break;
    }
    obj->timer = (s32)((u32)obj->timer - 1u);
}
