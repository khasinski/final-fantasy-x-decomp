#include "vu0.h"

typedef struct {
    u8 pad00[0x18];
    u32 phase;
    int timer, index;
    float speed, weight;
    void *source, *target;
    u8 pad34[0x78];
    float impactScale;
    u8 padB0[0x20];
    float velocity[4];
} Effect;

typedef struct {
    void *node;
    Effect *effect;
} Update;

typedef union {
    int i[12];
    float f[12];
    void *p[12];
} Message;

extern void *D_01B2E0D4;
extern u8 D_01B00B28[], D_01B2E0A8[];
extern float func_001ACED8(void);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern float func_002DCEA0(void *, void *);
extern void func_002DCFF8(void *, void *, void *, float);
extern void func_002DD068(void *, void *, float);
extern void func_01B224C0(void *);
extern void func_01B1B880(void *, void *);
extern void func_01B20B60(void *);
extern void func_01B209E8(void *);
extern void func_01B26DB8(void *);
extern void func_01B26CC0(void *);
extern void func_01B27F20(void *);
extern void func_01B27E78(void *);
extern void func_01B2BC98(void *);
extern void func_01B1EC60(void *);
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
static inline float length_xyz(float *point)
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
    u8 *effect = (u8 *)obj;
    float distance, scale;

again:
    switch (obj->phase) {
    case 0:
        obj->phase++;
        /* fall through */
    case 1:
        if (*(int *)(effect + 0x130) <= 0x4000) {
            obj->phase = 0x10;
            goto again;
        }
        break;
    case 0x10:
        *(int *)(effect + 0x160) = 0;
        *(int *)(effect + 0x164) = (u32)obj->index << 13;
        *(float *)(effect + 0x104) = -0.25f;
        obj->speed = func_001ACED8() - 0.5f;
        obj->phase++;
        /* fall through */
    case 0x11:
        if (-obj->speed <= obj->velocity[1])
            break;
        obj->phase = 0x20;
        goto again;
    case 0x20:
        msg.p[0] = obj->source;
        msg.p[1] = effect + 0x40;
        func_01B224C0(&msg);
        point[0] = 0.0f;
        point[1] = -12.0f / *(float *)(*(u8 **)(effect + 0x2B4) + 0x2C);
        point[2] = 0.0f;
        point[3] = 0.0f;
        func_002DCE08(point, effect + 0x210, point);
        obj->velocity[0] += point[0];
        obj->velocity[2] += point[2];
        {
            /* DEBT(REG): Keep vector in $3 for the length_xyz operands. */
            register float *vector __asm__("$3") = obj->velocity;
            /* DEBT(ORDER): Keep vector live across this point. */
            __asm__("" : "+r"(vector));
            obj->speed = length_xyz(vector);
        }
        obj->weight = 1.0f;
        func_01B1B880(effect + 0x550, effect + 0x170);
        obj->phase++;
        break;
    case 0x21:
        obj->speed += 0.7f;
        func_002DD038(point, effect + 0x40, effect + 0x70);
        distance = length_xyz(point);
        func_002DCEC8(point, point);
        func_002DCEC8(direction, obj->velocity);
        if (func_002DCEA0(point, direction) < 0.0f || distance <= 15.0f) {
            obj->phase = 0x50;
            goto again;
        }
        scale = obj->weight;
        obj->weight = scale * 0.75f;
        *(float *)(effect + 0x410) = 1.0f - scale;
        func_002DCFF8(point, direction, point, 0.75f);
        func_002DCEC8(point, point);
        func_002DD068(point, point, obj->speed);
        obj->velocity[0] = point[0];
        obj->velocity[1] = point[1];
        obj->velocity[2] = point[2];
        break;
    case 0x50:
        parts[0] = effect + 0x520;
        func_01B20B60(&parts[0]);
        parts[1] = effect + 0x520;
        func_01B209E8(&parts[1]);
        parts[2] = effect + 0xE0;
        func_01B26DB8(&parts[2]);
        parts[3] = effect + 0xE0;
        func_01B26CC0(&parts[3]);
        {
            float zero = 0.0f;
            obj->velocity[2] = zero;
            obj->velocity[1] = zero;
            obj->velocity[0] = zero;
            obj->velocity[3] = zero;
        }
        parts[4] = effect + 0x140;
        func_01B27F20(&parts[4]);
        parts[5] = effect + 0x140;
        func_01B27E78(&parts[5]);
        {
            void **create;
            /* DEBT(REG): Keep impact in $3 for the assignment from &msg. */
            register Message *impact __asm__("$3");
            float factor = ((func_001ACED8() - 0.99f) * 0.8f + 0.4f) * 1000.0f;
            /* DEBT(REG): Keep resource in $9 for the assignment from D_01B2E0D4. */
            register void *resource __asm__("$9");
            float newScale = obj->impactScale * factor;
            void *type;
            /* DEBT(REG): Keep part in $7 for the assignment from effect + 0x170. */
            register void *part __asm__("$7");
            /* DEBT(REG): Keep descriptor in $6 for the assignment from D_01B2E0A8. */
            register void *descriptor __asm__("$6");
            /* DEBT(REG): Keep count in $8 for the assignment from 5. */
            register int count __asm__("$8");
            resource = D_01B2E0D4;
            /* DEBT(ORDER): Keep resource live across this point. */
            __asm__("" : "+r"(resource));
            msg.p[7] = resource;
            create = &msg.p[4];
            count = 5;
            part = effect + 0x170;
            /* DEBT(ORDER): Keep part live across this point. */
            __asm__("" : "+r"(part));
            {
                void *node = effect + 0x420;
                /* DEBT(ORDER): Keep node live across this point. */
                __asm__("" : "+r"(node));
                msg.p[4] = node;
            }
            /* DEBT(ORDER): Keep create live across this point. */
            __asm__("" : "+r"(create));
            type = D_01B00B28;
            /* DEBT(ORDER): Keep type live across this point. */
            __asm__("" : "+r"(type));
            descriptor = D_01B2E0A8;
            /* DEBT(ORDER): Require descriptor at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(descriptor));
            msg.p[6] = part;
            create[1] = type;
            create[4] = descriptor;
            ((int *)create)[5] = count;
            obj->impactScale = newScale;
            func_01B2BC98(create);
            distance = obj->impactScale;
            impact = &msg;
            msg.f[2] = distance * 3.0f;
            msg.f[3] = distance * 3.0f;
            msg.f[4] = distance * 7.0f;
            msg.f[1] = distance;
            msg.p[0] = obj->target;
            impact->f[5] = 20.0f;
            msg.i[6] = 0;
            func_01B1EC60(impact);
        }
        obj->timer = 20;
        obj->phase++;
        break;
    case 0x51:
        if (obj->timer <= 0) {
            *(int *)(effect + 0x568) = 0x1000;
            obj->phase = 0x1000;
            goto again;
        }
        break;
    case 0x1000:
        if ((*(u32 *)(effect + 0x508) & 4) && (*(u32 *)(effect + 0x568) & 0x2000)) {
            parts[6] = effect + 0x170;
            func_01B28DB8(&parts[6]);
            parts[7] = effect + 0x170;
            func_01B28D10(&parts[7]);
            parts[8] = effect + 0x110;
            func_01B27968(&parts[8]);
            parts[9] = effect + 0x110;
            func_01B278C0(&parts[9]);
            parts[10] = effect + 0x80;
            func_01B26338(&parts[10]);
            parts[11] = effect + 0x80;
            func_01B26240(&parts[11]);
            parts[12] = effect + 0x2C0;
            func_01B20900(&parts[12]);
            parts[13] = effect + 0x2C0;
            func_01B20738(&parts[13]);
            parts[14] = effect + 0x50;
            func_01B26338(&parts[14]);
            parts[15] = effect + 0x50;
            func_01B26240(&parts[15]);
            parts[16] = ctx->node;
            func_01B2CCF0(&parts[16]);
            parts[17] = ctx->node;
            func_01B2CCC8(&parts[17]);
            obj->phase = 0x2000;
        }
        break;
    }
    obj->timer--;
}
