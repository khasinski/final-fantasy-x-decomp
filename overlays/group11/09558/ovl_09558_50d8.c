#include "p8_particle_setup.h"
#include "scene.h"
#include "ovl_resident.h"

typedef struct {
    void *task;
    EffectScene *work;
} SceneTask_09558_50d8;

extern struct Oef2Hdr *D_01B007A8;
extern s32 D_01B007BC;
extern u8 D_01B008E0[];
extern u8 D_01B00970[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB8[];
typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} FadeState;

extern FadeState D_01B00BE0;
extern u8 D_01B00CA0[];
extern u8 D_01B11100[];

struct AtelRumbleBank;
extern void func_01B07868(void *);
extern void func_01B062B8(void *);
extern void func_01B0B2C0(void *);
extern void func_01B074B0(void *);
extern void func_01B06F70(void *);
extern void func_01B0BE28(void *);
extern void func_01B077F8(void *);
extern void func_01B0CAE0(void *);
extern void func_01B07590(void *);
extern void func_01B0A608(void *);
extern void func_01B0A738(void *);
extern void func_01B0E3D0(void *);
extern void func_01B0E398(void *);
extern void func_01B0A818(void *);
extern void func_01B06498(void *);
extern void func_01B063C8(void *);
extern void func_01B07A10(void *);
extern void func_01B07908(void *);
extern void func_01B0FC98(void *);

void func_01B050D8(SceneTask_09558_50d8 *a0) {
    u32 r_3_1;
    /* DEBT(PADDING): Keep the message union at sp + 0x10. */
    u8 pad00[0x10];
    union {
        void *p[12];
        struct {
            CharacterNode *node;
            void *parent;
            s32 id;
            u8 mode;
        } character;
        struct {
            void *reserved[4];
            struct ActorInit {
                void *actor;
                void *parent;
                s32 id;
                void *data;
                u8 mode;
            } message;
        } actorInit;
        struct FadeMessage {
            void *state;
            void *context;
            float step;
            float target;
        } fade;
    } a10;
    void *m40[1];
    void *m44[1];
    void *m48[1];
    void *m4C[1];
    void *m50[1];
    EffectScene *fp = a0->work;
    (void)pad00;

loop:
    switch (fp->state) {
    case 0:
        func_0014D3F0(7, 0, func_002B49A0(D_01B007A8, 5, 0));
        {
            void **p = a10.p;
            CharacterNode *character = &fp->character;
            P6Node30 *origin = &fp->origin;
            P6Node30 *scale = &fp->scale;
            P6Node30 *rotation = &fp->rotation;
            u8 *context = fp->context;
            u8 *parent = D_01B00B98;
            u8 *root;
            volatile FadeState *fade; /* DEBT(FAKE): volatile pointer only steers field store order */
            u8 *model;

            *(volatile void **)&p[1] = parent;
            a10.character.node = character;
            a10.character.id = D_01B007BC;
            a10.character.mode = 0;
            func_01B07868(p);

            {
                struct ActorInit *actor = &a10.actorInit.message;
                *(volatile void **)&actor->parent = parent;
                a10.actorInit.message.actor = fp->actor;
                a10.actorInit.message.id = D_01B007BC;
                a10.actorInit.message.data = 0;
                a10.actorInit.message.mode = 0;
                func_01B062B8(actor);
            }

            a10.p[0] = origin;
            *(volatile void **)&p[1] = parent;
            func_01B0B2C0(p);

            a10.p[0] = character;
            a10.p[1] = &fp->origin.v;
            func_01B074B0(p);
            fp->origin.v.w = 1.0f;

            a10.p[0] = scale;
            *(volatile void **)&p[1] = parent;
            func_01B0B2C0(p);

            a10.p[0] = character;
            a10.p[1] = &fp->scale.v;
            func_01B06F70(p);

            a10.p[0] = rotation;
            *(volatile void **)&p[1] = parent;
            func_01B0BE28(p);

            a10.p[0] = character;
            a10.p[1] = &fp->rotation.v;
            func_01B077F8(p);

            root = D_01B00970;
            a10.p[LINK_ORIGIN] = origin;
            *(void *volatile *)&a10.p[LINK_TRANSFORM] = &fp->source;
            *(void *volatile *)&a10.p[LINK_SCALE] = scale;
            p[LINK_SOURCE] = root;
            p[LINK_PARENT] = parent;
            a10.p[LINK_ROTATION] = rotation;
            func_01B0CAE0(p);

            a10.p[0] = &fp->targetOrigin;
            *(volatile void **)&p[1] = parent;
            func_01B0B2C0(p);

            a10.p[0] = context;
            a10.p[1] = &fp->targetOrigin.v;
            func_01B07590(p);
            fp->targetOrigin.v.w = 1.0f;

            a10.p[0] = &fp->targetScale;
            *(volatile void **)&p[1] = parent;
            func_01B0B2C0(p);

            a10.p[0] = context;
            a10.p[1] = &fp->targetScale.v;
            func_01B06F70(p);

            a10.p[LINK_TRANSFORM] = &fp->target;
            a10.p[LINK_ORIGIN] = &fp->targetOrigin;
            *(volatile void **)&p[LINK_SOURCE] = root;
            a10.p[LINK_ROTATION] = rotation;
            a10.p[LINK_SCALE] = &fp->targetScale;
            *(volatile void **)&p[LINK_PARENT] = parent;
            func_01B0CAE0(p);

            fade = &D_01B00BE0;
            *(volatile void **)&p[1] = D_01B00BB8;
            a10.p[0] = (void *)fade;
            func_01B0A608(p);

            fade->f30 = 0.5f;
            a10.fade.state = (void *)fade;
            ((volatile struct FadeMessage *)p)->step = 0.03f; /* DEBT(FAKE): volatile cast steers store order */
            fade->f6C = 0.5f;
            fade->f68 = 0.5f;
            fade->f64 = 0.5f;
            fade->f60 = 0.5f;
            fade->f38 = 0.5f;
            fade->f34 = 0.5f;
            a10.fade.context = 0;
            func_01B0A738(p);

            {
                void *v7a8 = D_01B007A8;
                void **a0_arg;
                /* DEBT(ORDER): Preserve resource loads before the model setup message. */
                __asm__("" : "+r"(v7a8));
                model = D_01B00CA0;
                /* DEBT(ORDER): Preserve resource loads before the model setup message. */
                __asm__("");
                *(volatile void **)&p[1] = parent;
                a0_arg = p;
                *(volatile void **)&p[3] = D_01B008E0;
                a10.p[4] = v7a8;
                {
                    void *source = &fp->source;
                    a10.p[0] = model;
                    a10.p[2] = source;
                }
                a10.p[5] = 0;
                func_01B0E3D0(a0_arg);
            }

            a10.p[0] = model;
            a10.p[1] = 0;
            func_01B0E398(p);

            func_01B03E30(&fp->animation, character);
            func_01B04080(&fp->model, character, &fp->source, (MdcHdr *)D_01B11100, 0x20000);
            fp->state = 10;
            goto loop; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
    case 10:
        if (fp->frame < 40) {
            break;
        }
        func_01B04320(&fp->attached, &fp->source);
        fp->state += 1;
        break;
    case 11:
        if (fp->frame < 40) {
            break;
        }
        fp->state = 30;
        goto loop; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    case 30:
        func_01B05018(&fp->emitter, &fp->source, &fp->target, fp->context, &fp->rotation);
        fp->timer = 39;
        fp->state += 1;
        /* fallthrough */
    case 31:
        if (fp->timer > 0) {
            break;
        }
        fp->animation.state = 10;
        fp->timer = 90;
        fp->state += 1;
        break;
    case 32:
        if (fp->timer > 0) {
            break;
        }
        fp->emitter.state = 10000;
        fp->attached.state = 20;
        fp->state = 20;
        goto loop; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    case 20:
        fp->timer = 20;
        fp->state = 21;
        /* fallthrough */
    case 21:
        if (fp->timer > 0) {
            break;
        }
        {
            FadeState *fade = &D_01B00BE0;
            float f1 = 1.0f;
            float f2 = 0.02f;
            struct FadeMessage *pf = &a10.fade;
            a10.fade.state = (void *)fade;
            pf->step = f2;
            pf->target = f1;
            fade->f68 = f1;
            fade->f64 = f1;
            fade->f60 = f1;
            fade->f38 = f1;
            fade->f34 = f1;
            fade->f30 = f1;
            fade->f6C = f1;
            a10.fade.context = 0;
            func_01B0A818(pf);
        }
        fp->state = 10000;
        goto loop; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    case 10000:
        {
            u32 t;
            {
                r_3_1 = fp->animation.state & 20000;
                t = r_3_1 & fp->attached.state;
            }
            t &= fp->emitter.state;
            {
                r_3_1 = t & fp->model.state;
                if (r_3_1 != 0) {
                    u8 *s0 = fp->actor;
                    CharacterNode *s1 = &fp->character;
                    m40[0] = s0;
                    func_01B06498(m40);
                    m44[0] = s0;
                    func_01B063C8(m44);
                    m48[0] = s1;
                    func_01B07A10(m48);
                    m4C[0] = s1;
                    func_01B07908(m4C);
                    m50[0] = a0->task;
                    func_01B0FC98(m50);
                }
            }
        }
        break;
    }
    fp->frame += 1;
    fp->timer -= 1;
}
