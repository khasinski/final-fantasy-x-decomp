#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B00710[], D_01B006A0[];
extern float D_01B00720[];
extern u8 D_01B008B0[], D_01B00B28[], D_01B2E0A8[];
extern void *D_01B2E0D4;
extern s32 D_01B00730;
extern void *D_01B00640;
extern void func_01B261F0(void *);
extern void func_01B28CC0(void *);
extern void func_01B2BC98(void *);
extern void func_01B2A670(void *);
extern void func_01B2A5C8(void *);
extern void func_01B28DB8(void *);
extern void func_01B28D10(void *);
extern void func_01B26338(void *);
extern void func_01B26240(void *);
extern void EgoListItm_unlink(void *);
extern void func_01B2CCC8(void *);

/* Group 11 effect overlays are loaded at this address. */
#define EFFECT_OVERLAY_BASE ((u8 *)0x01B00000)

typedef struct {
    u8 pad[0x74];
    s32 handle;
    u8 tail[0x28];
} Actor_09431;
typedef struct {
    Actor_09431 actors[8];
    u8 pad[0x20];
    int count;
} Actors;
typedef struct {
    u8 head[0x18];
    u32 state;
    int timer, index;
    void *source;
    Actors *actors;
} Effect_09431;
typedef struct {
    void *node;
    Effect_09431 *object;
} Update_09431;
typedef union {
    void *p[12];
    struct {
        void *src;
        float f1;
        float f2;
        float f3;
        float f4;
        float f5;
        int i6;
    } eff;
    struct {
        void *p[5];
        int i5;
    } ctrl;
} Work_09431;
typedef union {
    void **pp;
    u8 *b;
    int i;
} Reg1D718; /* DEBT(TYPE): splitting $2/$5/$18 into separate int and pointer vars alters reg allocation */
void total_annihilation_dual_laser_task(Update_09431 *ctx)
{
    register Reg1D718 r2 __asm__("$2");
    register Reg1D718 r5 __asm__("$5");
    Reg1D718 r18;
    float point[4], unused[4];
    Work_09431 msg;
    void *drop[12];
    Effect_09431 *obj = ctx->object;
    u8 *effect = (u8 *)obj;
    int i;
    float size;
again:
    switch (obj->state) {
    case 0:
        if (*(u32 *)(effect + 0xBD8) > 0x10 && *(u32 *)(effect + 0x4C38) > 0x10)
            obj->state = 0x10;
        break;
    case 0x10:
        obj->index = 0;
        obj->timer = D_01B00710[0];
        obj->state = 0x11;
    /* fall through */
    case 0x11:
        if (obj->timer > 0)
            break;
        {
            register void **updateArgs __asm__("$19");
            u8 *first;
            register u8 *resourceTemplate __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *matrixType;
            int matrixStride;
            u8 *slot;
            float amount;

            int initialIndex;
            int positionIndex;
            int scaleIndex;

            initialIndex = obj->index;
            first = (u8 *)D_01B006A0 + 0x468;
            r18.pp = msg.p;
            r18.pp[1] = first;
            msg.p[0] = effect + initialIndex * 0x30 + 0x60;
            func_01B261F0(r18.pp);
            positionIndex = obj->index;
            point[0] = D_01B00720[positionIndex];
            point[1] = 0.0f;
            point[2] = 0.0f;
            point[3] = 1.0f;
            sceVu0ApplyMatrix(effect + positionIndex * 0x30 + 0x80, effect + 0x280, point);
            r18.pp[1] = first;
            scaleIndex = obj->index;
            msg.p[0] = effect + scaleIndex * 0x30 + 0xF0;
            func_01B261F0(r18.pp);
            updateArgs = r18.pp;
            r5.i = obj->index;
            slot = effect + r5.i * 0x30;
            *(float *)(slot + 0x110) = 1.0f;
            *(float *)(slot + 0x114) = 1.0f;
            *(float *)(slot + 0x118) = 1.0f;
            if (obj->index >= 2)
                *(float *)(slot + 0x11C) = 0.6f * 0.8f;
            else {
                amount = (frnd() * 0.3f + 0.0f) * 0.8f;
                r5.i = obj->index;
                *(float *)(effect + r5.i * 0x30 + 0x11C) = amount;
            }

            {
                u8 *joint;
                u8 *defaultNode;
                register u8 *sizeNode __asm__("$6");
                matrixStride = 0x150;
                defaultNode = D_01B008B0;
                resourceTemplate = (u8 *)D_01B006A0 + 0x468;
                joint = r5.i * matrixStride + effect + 0x330;
                msg.p[4] = joint;
                sizeNode = r5.i * 0x30 + effect;
                __asm__("" : "+r"(sizeNode)::"memory");
                r2.b = EFFECT_OVERLAY_BASE;
                __asm__("" : "+r"(r2));
                r5.b = sizeNode;
                matrixType = r2.b + 0x8E0;
                sizeNode += 0xF0;
                r2.pp = msg.p + 4;
                __asm__("" : "+r"(r2));
                r5.b += 0x60;
                r2.pp[4] = defaultNode;
                msg.p[7] = r5.b;
                msg.p[9] = sizeNode;
                r2.pp[1] = resourceTemplate;
                r2.pp[2] = matrixType;
            }
            func_01B28CC0(r2.pp);
            {
                int j;
                u8 *node;
                register u8 *type __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *joint;
                u8 *resource;
                u8 *descriptor;

                j = obj->index;
                resource = D_01B2E0D4;
                type = D_01B00B28;
                joint = effect + j * matrixStride + 0x330;

                updateArgs[1] = type;
                msg.p[3] = resource;
                /* DEBT(ORDER): (j * 0x100) + effect flips addu operands due to sll canonicalization */
                node = (u8 *)(sptr)(j * 0x100) + (sptr)effect + 0x880;
                msg.p[0] = node;
                descriptor = D_01B2E0A8;
                msg.p[2] = joint;
                updateArgs[4] = descriptor;
                msg.p[5] = 0;
            }
            func_01B2BC98(updateArgs);
            {
                float x;
                float y;
                float z;
                float w;
                size = *(float *)(effect + obj->index * 0x30 + 0x11C);
                msg.eff.src = obj->source;

                ((Work_09431 *)updateArgs)->eff.f5 = 25.0f;
                x = size * 3.0f;
                point[0] = size;
                y = size * 8.0f;
                msg.eff.i6 = 0;
                z = size * 12.0f;
                w = size * 20.0f;
                msg.eff.f4 = w;
                msg.eff.f1 = x;
                msg.eff.f2 = y;
                msg.eff.f3 = z;
            }
            EgoShake_start(updateArgs);
            r5.i = obj->index;

            if (r5.i == 0) {
                u8 *control;
                u8 *binding;
                u8 *handle;
                handle = D_01B00640;
                binding = effect + 0x30;
                control = effect + 0xB80;
                r18.pp[1] = resourceTemplate;
                r2.i = 2;
                r18.pp[2] = matrixType;
                msg.p[3] = binding;
                msg.p[4] = handle;
                ((Work_09431 *)r18.pp)->ctrl.i5 = r2.i;
                msg.p[0] = control;
                func_01B2B428(r18.pp);
                msg.p[0] = control;
                msg.p[1] = 0;
                func_01B2B3F0(r18.pp);
                r5.i = obj->index;
            }
        }
        {
            int ready;
            r2.i = r5.i + 1;
            obj->index = r2.i;
            ready = r2.i < 3;
            if (!ready) {
                obj->timer = 5;
                obj->state++;
            } else {
                {
                    Actor_09431 *actor;
                    int *effects;
                    Actors *list;
                    int bits;
                    list = obj->actors;
                    for (i = 0; i < list->count; i++) {
                        actor = &list->actors[i];
                        effects = D_01B006A0;
                        bits = MsRnd();
                        MsDamageSetMotion(actor->handle, effects[bits & 1], 1);
                        list = obj->actors;
                    }
                }

                obj->timer = D_01B00710[obj->index];
            }
            break;
        }
    case 0x12:
        if (obj->timer <= 0) {
            for (i = 0; i < obj->actors->count; i++)
                MsSetDamage(D_01B00730, obj->actors->actors[i].handle, 0);
            obj->state = 0x1000;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x1000: {
        int right;
        r2.i = *(int *)(effect + 0xBD8);
        right = *(int *)(effect + 0x4C38);
        r18.i = r2.i & 0x2000;
        r18.i = r18.i & right;
        if (r18.i) {
            drop[0] = effect + 0x720;
            func_01B2A670(&drop[0]);
            drop[1] = effect + 0x720;
            func_01B2A5C8(&drop[1]);
            drop[2] = effect + 0x1B0;
            func_01B27968(&drop[2]);
            drop[3] = effect + 0x1B0;
            func_01B278C0(&drop[3]);
            drop[4] = effect + 0x1E0;
            func_01B28DB8(&drop[4]);
            drop[5] = effect + 0x1E0;
            func_01B28D10(&drop[5]);
            drop[6] = effect + 0x30;
            func_01B26338(&drop[6]);
            drop[7] = effect + 0x30;
            func_01B26240(&drop[7]);
            drop[8] = effect + 0x180;
            func_01B27968(&drop[8]);
            drop[9] = effect + 0x180;
            func_01B278C0(&drop[9]);
            drop[10] = ctx->node;
            EgoListItm_unlink(&drop[10]);
            drop[11] = ctx->node;
            func_01B2CCC8(&drop[11]);
            obj->state = 0x2000;
        }
    } break;
    }
    obj->timer--;
}
