#include "common.h"

#include "ovl_resident.h"
extern u8 D_01B00B08[], D_01B008E0[], D_01B00850[];

extern void func_01B268E8(void *);
extern void func_01B26778(void *);
extern void func_01B28DB8(void *);
extern void func_01B28D10(void *);
extern void EgoListItm_unlink(void *);
extern void func_01B2CCC8(void *);
extern void total_annihilation_missile_start(void *, void *, void *, int, int, void *, void *, void *, float);

#include "../../types/Targets.h"
#include "externs.h"

typedef struct {
    u8 pad[0x18];
    u32 state;
    int wait, remaining, sequence, pending;
    int weights[3];
    float probs[3];
    void *unknown;
    Targets *targets;
    void *owner;
    float position[4];
    struct {
        u8 prefix[0x18];
        u32 state;
        u8 tail[0x884];
    } slots[16];
    u8 rotation[0x30], binding[0x50];
    u8 matrix[0x150], controller[0x30];
} Emitter_09431;

typedef struct {
    void *node;
    Emitter_09431 *obj;
} Event;

typedef struct {
    u8 padding[0x640];
    void *volatile handle; /* DEBT(FAKE): volatile field steers load order */
} Resources;
/* Group 11 effect overlays load at this address. */
#define EFFECT_RESOURCES ((Resources *)0x01B00000)
void total_annihilation_barrage_task(Event *ctx)
{
    float point[4];
    void *msg[8];
    void *cleanup[8];
    Event *event = ctx;
    Emitter_09431 *obj = event->obj;

    int i;
    int target;
    int random;
    int useWeights;
    int side;
    /* DEBT(TYPE): pinned $2 holds Resources* / u8* in case 0 and bitmask u32 in case 10000. */
    register union { Resources *res; u8 *p; u32 u; } tmp_v0 __asm__("$2");
    int angle;
    int doubled;
    void *particle;
    float strength;
    float probability;
again:
    switch (obj->state) {
    case 0: {
        void **args;
        void *value;
        u8 *control;
        u8 *style;
        register u8 *type __asm__("$5");

        if (obj->wait > 0)
            break;
        tmp_v0.res = EFFECT_RESOURCES;
        value = tmp_v0.res->handle;
        style = D_01B00B08;
        tmp_v0.p = D_01B008E0;
        type = D_01B00850;
        args = msg;
        args[1] = style;
        args[2] = tmp_v0.p;
        args[3] = type;
        control = obj->controller;
        msg[4] = value;
        args[5] = (void *)1;
        msg[0] = control;
        func_01B2B428(args);
        msg[0] = control;
        *(u32 *)(obj->controller + 0x2C) |= 6;
        *(u32 *)&msg[1] = 0;
        func_01B2B3F0(args);
        obj->state = 10;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 10:
        obj->remaining = 0x70;
        obj->state = 11;
        obj->wait = 0;
    /* fall through */
    case 11:
        if (obj->wait > 0)
            break;
        i = obj->sequence % 16;
        if (obj->slots[i].state != 0x2000)
            break;
        side = i & 1;
        random = MsRnd();
        useWeights = obj->pending > 0;
        if (useWeights) {
            probability = frnd() - 0.99f;
            target = 0;
            while (target < obj->targets->count - 1 && !(probability < obj->probs[target])) {
                probability -= obj->probs[target];
                target++;
            }
            obj->pending--;
        } else {
            target = random % obj->targets->count;
        }
        angle = random & 0x3FFF;
        doubled = side + side;
        sceVu0CopyVector(point, obj->position);
        sceVu0ApplyMatrix(point, obj->matrix + 0xA0, point);
        particle = &obj->slots[i];
        strength = (frnd() + 0.2f) - 0.99f;

        total_annihilation_missile_start(particle, point, obj->rotation, angle, doubled - 1,
                      obj->targets->entry[target].node, obj->matrix, obj->owner, strength);
        obj->sequence++;
        if (obj->remaining <= 0) {
            obj->state = 10000;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (useWeights) {
            obj->weights[target]--;
            for (i = 0; i < obj->targets->count; i++) {
                obj->probs[i] = (float)obj->weights[i] / obj->pending;
            }
        }
        obj->wait = MsRnd() % 8 + 4;
        break;
    case 10000: {
        u8 *cursor;

        side = 0x2000;
        cursor = (u8 *)&obj->slots[0].state;
        for (i = 15; i >= 0; i--) {
            int word;
            tmp_v0.u = side & 0x2000;
            word = *(u32 *)cursor;
            side = (int)tmp_v0.u & word;
            cursor += sizeof(obj->slots[0]);
        }
    }
        if (side) {
            cleanup[0] = obj->binding;
            func_01B268E8(&cleanup[0]);
            cleanup[1] = obj->binding;
            func_01B26778(&cleanup[1]);
            cleanup[2] = obj->rotation;
            func_01B27968(&cleanup[2]);
            cleanup[3] = obj->rotation;
            func_01B278C0(&cleanup[3]);
            cleanup[4] = obj->matrix;
            func_01B28DB8(&cleanup[4]);
            cleanup[5] = obj->matrix;
            func_01B28D10(&cleanup[5]);
            cleanup[6] = event->node;
            EgoListItm_unlink(&cleanup[6]);
            cleanup[7] = event->node;
            func_01B2CCC8(&cleanup[7]);
            obj->state = 20000;
        }
        break;
    }

    obj->wait--;
    obj->remaining--;
}
