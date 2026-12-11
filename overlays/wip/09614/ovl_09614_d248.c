#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../model_light_fade.h"
#include "../../scene_translation.h"
#include "../../effect_resource_nodes.h"
/* Group 11 effect 09614. State controller at 0x01B0D248. */
#include "../../color_transition.h"
#include "../../character_node_init.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

struct Chr;
struct Oef2Hdr;

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float zStep;    /* 0x1C */
    float yStep;    /* 0x20 */
    u8 pad24[0x04];
    u32 updateCount; /* 0x28 */
    s32 timer;       /* 0x2C */
} EffectController;

typedef struct {
    void *p0;
    EffectController *obj;
} EffectControllerArg;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} Obj42B0;

typedef struct {
    u8 pad00[0x58];
    struct Chr *chr;
    u8 pad5C[0x10];
    s32 w6C;
} Obj4B90;

typedef struct {
    u8 pad00[0x20];
    float vector[4];
} Node30;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[0x04];
} Rot30;


typedef struct {
    ComponentTransformNode *object;
    void *parent;
    void *source;
    Node30 *position;
    Rot30 *rotation;
    Node30 *scale;
} TransformLinkMessage;

typedef struct {
    void *object;
    void *parent;
    s32 value;
} EffectInitMessage;

typedef struct {
    Obj4B90 *object;
    s32 flag;
} EffectFlagMessage;

extern ResourceNode D_01B0AB50[6];
extern void Ch_MotionSetHokan(struct Chr *, s32);
extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void op_et_bindeff(struct Chr *);
extern void *op_oef2_a_get(struct Oef2Hdr *, s32, s32);
extern s32 func_002D0570(s32);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);

extern void func_01B0F038(EffectInitMessage *);
extern void func_01B0F0A0(void *);
extern void func_01B0F188(void *);
extern void func_01B0F720(DirectionalSpriteEmitterInit *);
extern void func_01B111B8(void *);
extern void func_01B111D8(void *);
extern void func_01B11260(void *);
extern void func_01B11830(void *);
extern void func_01B11898(void *);
extern void func_01B11920(void *);
extern void func_01B11B28(ColorTransitionMessage *);
extern void func_01B11B78(ColorTransitionMessage *);
extern void func_01B126C0(void *);
extern void func_01B12730(EffectFlagMessage *);
extern void func_01B12768(void *);
extern void func_01B127D8(void *);
extern void func_01B12810(void *);
extern void func_01B128B8(void *);
extern void func_01B12AB0(void *);
extern void func_01B12AE8(void *);
extern void func_01B12B58(void *);
extern void func_01B12C00(void *);
extern void func_01B12CA8(void *);
extern void func_01B12D88(void *);
extern void func_01B12E30(void *);
extern void func_01B12FB8(CharacterNodeInit *);
extern void func_01B13058(void *);
extern void func_01B13160(void *);
extern void func_01B15D58(ModelLightInit *);
extern void func_01B15E88(LightFadeSetup *);
extern void func_01B15F68(LightFadeWithThreshold *);
extern void func_01B16A10(void *);

extern void func_01B16EE0(SceneTranslationInit *);
extern void func_01B17578(void *);
extern void func_01B18230(TransformLinkMessage *);
extern void func_01B182B8(void *);
extern void func_01B19AE8(void *);
extern void func_01B1A960(ResourceCountdown *);
extern void func_01B1A998(ResourceNodeInit *);
extern void func_01B1B128(void *);
extern void func_01B1B160(void *);
extern void func_01B1B208(AnimationNodeInit *);
extern void func_01B1B258(void *);
extern void func_01B1B360(void *);
extern void func_01B1C260(void *);

extern struct Oef2Hdr *D_01B00960;
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern u8 D_01B00CA0[];
extern u8 D_01B00CC0[];
extern u8 D_01B00CD0[];
extern Rot30 D_01B00D00[];
extern u8 D_01B00D30[];
extern u8 D_01B00F6C;
extern P6Node D_01B00F70;
extern u8 D_01B00FB0[];
extern Obj42B0 D_01B042B0;
extern u8 D_01B044F0[];
extern SceneCharacterTransform D_01B04810;
extern ModelLight D_01B04970;
extern ColorTransition D_01B04A30;
extern Obj4B90 D_01B04AF0;
extern Obj4B90 D_01B04B90;
extern SceneTranslation D_01B04C80[4];
/* Node records are 0x30 bytes apart. State 12 takes its origin at element 9
 * and accesses three neighbours at offsets -0x1B0, -0x180 and +0x30. */
extern Node30 D_01B04DC0[];
extern Rot30 D_01B05120[];
extern Rot30 D_01B05150;
extern Rot30 D_01B051B0;
/* Matrix-bearing effect records, indexed in 0x150-byte strides. */
extern ComponentTransformNode D_01B05210[];
extern AnimationNode D_01B061D0[9];
extern DirectionalSpriteEmitter D_01B06AD0;
extern SceneControllerState D_01B0ACA8; /* Updated by func_01B0B6F8. */
extern u8 D_01B1D5C0[];
extern AnimationPrograms *D_01B1D5EC;

typedef struct {
    Node30 *object;
    void *parent;
} VectorNodeInit;

typedef struct {
    Rot30 *object;
    void *parent;
} RotationNodeInit;

typedef struct {
    Obj4B90 *object;
    float *output;
} CharacterVectorQuery;

typedef struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
} Msg_p;
typedef struct {
        void *p0;
        s32 w4;
        void *p8;
} Msg_w1;
typedef struct {
        void *p0;
        s32 w4;
} Msg_w;
typedef struct {
        void *p0;
        u8 b4;
} Msg_b;
typedef struct {
        void *p0;
        u8 b4;
        u8 b5;
} Msg_b1;
typedef struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
} Msg_f1;

typedef union {
    LightFadeSetup light;
    ModelLightInit lightInit;
    LightFadeWithThreshold lightThreshold;
    SceneTranslationInit translation;
    VectorNodeInit vectorNode;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } p;
    EffectInitMessage init;
    TransformLinkMessage link;
    AnimationNodeInit particle;
    ResourceCountdown countdown;
    ResourceNodeInit a9;
    EffectFlagMessage flagMessage;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } w1;
    struct {
        void *p0;
        s32 w4;
    } w;
    struct {
        void *p0;
        u8 b4;
    } b;
    RotationNodeInit rotationNode;
    CharacterVectorQuery characterVector;
    CharacterNodeInit characterInit;
    EffectFlagMessage flag;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b1;
    struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
    } f1;
    ColorTransitionMessage color;
    DirectionalSpriteEmitterInit emitter;
} MsgU;

/* The shared message area: records start at its head or 0x10 bytes in. */
typedef union {
    MsgU h;
    struct {
        u8 pad00[0x10];
        MsgU r;
    } at10;
} Msg60;

static inline void setTransformLink(TransformLinkMessage *link, ComponentTransformNode *object,
                                    void *parent, void *source, Node30 *position,
                                    Rot30 *rotation, Node30 *scale)
{
    link->object = object;
    link->parent = parent;
    link->source = source;
    link->position = position;
    link->rotation = rotation;
    link->scale = scale;
}

static inline void setEffectResource(ResourceNodeInit *message, ResourceNode *object,
                                     void *parent, void *source, void *position,
                                     struct Oef2Hdr *resource, s32 index)
{
    message->object = object;
    message->parent = parent;
    message->source = source;
    message->target = position;
    message->resource = resource;
    message->index = index;
}

static inline void setParticleStart(AnimationNodeInit *message, AnimationNode *object,
                                    void *parent, ComponentTransformNode *transform, AnimationPrograms *definitions,
                                    void *particleData, s32 index)
{
    message->object = object;
    message->parent = parent;
    message->transform = transform;
    message->resource = definitions;
    message->data = particleData;
    message->index = index;
}

static inline void setGrayscaleTransition(ColorTransition *transition, float current,
                                          float target, float alpha)
{
    transition->current.b = current;
    transition->current.g = current;
    transition->current.r = current;
    transition->current.a = alpha;
    transition->target.b = target;
    transition->target.g = target;
    transition->target.r = target;
    transition->target.a = alpha;
}

void ovl_09614_d248(EffectControllerArg *arg)
{
    float mat00[4][4];
    float vec40[4];
    u8 pad50[0x10];
    Msg60 m60;
    void *m90;
    void *m94;
    void *m98;
    void *m9C;
    void *mA0;
    void *mA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    void *mB8;
    void *mBC;
    void *mC0;
    void *mC4;
    void *mC8;
    void *mCC;
    void *mD0;
    void *mD4;
    void *mD8;
    AnimationNode *p62d0 = &D_01B061D0[1];
    EffectController *s = arg->obj;
    u8 *p44f0 = D_01B044F0;
    AnimationNode *p68d0 = &D_01B061D0[7];
    Obj4B90 *p4af0 = &D_01B04AF0;
    Obj4B90 *p4b90 = &D_01B04B90;
    ColorTransition *p4a30 = &D_01B04A30;
    /* DEBT(REG): The original keeps this translation in s3 for the whole function; unpinned,
     * global allocation trades it with the shared high half of the vector pool address. */
    register SceneTranslation *p4cd0 __asm__("$19") = &D_01B04C80[1];
    Node30 *p4f70 = &D_01B04DC0[9];
    ComponentTransformNode *p5600 = &D_01B05210[3];

/* Immediate transitions dispatch again before either timer advances. */
retry:
    switch (s->state) {
    case 0:
        func_0014D3F0(7, 0, (s32)op_oef2_a_get(D_01B00960, 5, 0));
        {
            SceneTranslationInit *message = &m60.h.translation;
            message->parent = &D_01B00F70;
            ((SceneTranslationInit *)&m60.h)->source = p5600;
            ((SceneTranslationInit *)&m60.h)->object = &D_01B04C80[0];
            func_01B16EE0(message);
        }
        D_01B04C80[0].translation[1] = -50.0f;
        D_01B04C80[0].translation[0] = 0.0f;
        D_01B04C80[0].translation[2] = 70.0f;
        setEffectResource(&m60.at10.r.a9, &D_01B0AB50[0], &D_01B00F70, D_01B00D30, D_01B00CA0,
                          D_01B00960, 0);
        func_01B1A998(&m60.at10.r.a9);
        D_01B0AB50[0].flags |= 6;
        ((ResourceCountdown *)&m60.h)->object = &D_01B0AB50[0];
        ((ResourceCountdown *)&m60.h)->frames = 0;
        func_01B1A960(&m60.h.countdown);
        {
            ModelLightInit *message = &m60.h.lightInit;
            ((ModelLightInit *)&m60.h)->object = &D_01B04970;
            message->parent = (struct P6Node *)D_01B00FB0;
            func_01B15D58(message);
        }
        s->state = 10;
    case 10:
        {
            LightFadeSetup *message = &m60.h.light;
            D_01B04970.factors[3] = 0.5f;
            D_01B04970.factors[2] = 0.5f;
            D_01B04970.factors[1] = 0.5f;
            D_01B04970.factors[0] = 0.5f;
            D_01B04970.color[2] = 0.5f;
            D_01B04970.color[1] = 0.5f;
            D_01B04970.color[0] = 0.5f;
            ((LightFadeSetup *)&m60.h)->object = &D_01B04970;
            message->rate = 0.02f;
            ((LightFadeSetup *)&m60.h)->mode = 0;
            func_01B15E88(message);
        }
        s->state++;
        break;

    case 11:
        s->timer = 0;
        s->state = 12;
        break;

    case 12:
        if (s->timer >= 10) {
            /* DEBT(REG): The original gives this vector s2 ahead of the rotation; here local
             * allocation ties the rotation's high half into it and lets it win s2. */
            register Node30 *base __asm__("$18") = &D_01B04DC0[9];
            Node30 *p4fa0 = base + 1;
            Node30 *p4dc0 = base - 9;
            Node30 *p4df0 = base - 8;
            Rot30 *rot = &D_01B051B0;
            ComponentTransformNode *x4 = &D_01B05210[4];
            SceneTranslation *t0 = &D_01B04C80[0];
            MsgU *c = &m60.h;
            /* The record area starts 0x10 bytes into the shared message buffer. */
            c = (MsgU *)((u8 *)c + 0x10);
            m60.at10.r.vectorNode.object = base;
            c->vectorNode.parent = &D_01B00F70;
            func_01B16A10(c);
            base->vector[2] = t0->translation[2] + 45.0f;
            base->vector[1] = t0->translation[1] + 5.0f;
            base->vector[0] = t0->translation[0];
            base->vector[3] = 1.0f;
            ((RotationNodeInit *)&m60.at10.r)->object = rot;
            ((RotationNodeInit *)c)->parent = &D_01B00F70;
            func_01B17578(c);
            rot->w20 = -0x1800;
            rot->w24 = 0;
            rot->w28 = 0;
            ((VectorNodeInit *)&m60.at10.r)->object = p4fa0;
            ((VectorNodeInit *)c)->parent = &D_01B00F70;
            func_01B16A10(c);
            ((TransformLinkMessage *)&m60.at10.r)->rotation = rot;
            ((TransformLinkMessage *)&m60.at10.r)->scale = p4fa0;
            m60.at10.r.link.object = x4;
            c->link.parent = &D_01B00F70;
            ((TransformLinkMessage *)&m60.at10.r)->position = base;
            ((TransformLinkMessage *)&m60.at10.r)->source = p5600;
            func_01B18230(&c->link);
            ((CharacterNodeInit *)c)->parent = &D_01B00F70;
            ((CharacterNodeInit *)&m60.at10.r)->object = p4b90;
            ((CharacterNodeInit *)&m60.at10.r)->characterId = D_01B00B84;
            ((CharacterNodeInit *)&m60.at10.r)->flags = 0;
            func_01B12FB8(&c->characterInit);
            ((Msg_p *)&m60.at10.r)->p0 = p4b90;
            ((Msg_p *)&m60.at10.r)->p4 = x4;
            func_01B128B8(c);
            ((Msg_w *)&m60.at10.r)->p0 = p4b90;
            ((Msg_w *)c)->w4 = 0xB0;
            func_01B12B58(c);
            ((Msg_b *)&m60.at10.r)->p0 = p4b90;
            ((Msg_b *)&m60.at10.r)->b4 = 0xFF;
            func_01B127D8(c);
            ((EffectFlagMessage *)&m60.at10.r)->object = p4b90;
            ((EffectFlagMessage *)&m60.at10.r)->flag = 0;
            func_01B12730(&c->flag);
            ((CharacterVectorQuery *)&m60.at10.r)->object = p4b90;
            ((CharacterVectorQuery *)&m60.at10.r)->output = base[1].vector;
            func_01B126C0(&c->characterVector);
            {
            MsgU *d = (MsgU *)((u8 *)c - 0x10);
            ((Msg_p *)&m60.h)->p0 = p4dc0;
            ((Msg_p *)d)->p4 = &D_01B00F70;
            func_01B16A10(d);
            ((Msg_p *)&m60.h)->p0 = p4af0;
            ((Msg_p *)&m60.h)->p4 = p4dc0->vector;
            func_01B12CA8(d);
            p4dc0->vector[1] -= 5.0f;
            p4dc0->vector[3] = 1.0f;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            func_002DD0C0(mat00, p5600->matrix);
            func_002DD0B0(mat00[3], D_01B00CC0);
            func_002DCE08(vec40, mat00, vec40);
            p4dc0->vector[0] += vec40[0];
            p4dc0->vector[2] += vec40[2];
            ((VectorNodeInit *)&m60.h)->object = p4df0;
            ((VectorNodeInit *)d)->parent = &D_01B00F70;
            func_01B16A10(d);
            ((TransformLinkMessage *)&m60.h)->object = &D_01B05210[0];
            p4df0->vector[0] = 1.0f;
            p4df0->vector[1] = 1.0f;
            p4df0->vector[2] = 1.0f;
            p4df0->vector[3] = 0.175f;
            ((TransformLinkMessage *)d)->parent = &D_01B00F70;
            d->link.source = D_01B00D30;
            ((TransformLinkMessage *)&m60.h)->position = p4dc0;
            ((TransformLinkMessage *)&m60.h)->rotation = D_01B05120;
            ((TransformLinkMessage *)&m60.h)->scale = p4df0;
            func_01B18230(&d->link);
            D_01B05210[0].state = 1;
            ((AnimationNodeInit *)&m60.h)->object = &D_01B061D0[0];
            ((AnimationNodeInit *)&m60.h)->transform = &D_01B05210[0];
            ((AnimationNodeInit *)&m60.h)->resource = D_01B1D5EC;
            ((AnimationNodeInit *)d)->data = D_01B1D5C0;
            ((AnimationNodeInit *)d)->parent = D_01B00FB0;
            ((AnimationNodeInit *)&m60.h)->index = 0;
            func_01B1B208(&d->particle);
            }
            s->timer = 0;
            s->state = 30;
        }
        break;

    case 30:
        if (s->timer >= 80) {
            Node30 *p4e50 = &D_01B04DC0[3];
            register MsgU *command __asm__("$16") = &m60.h; /* DEBT(REG): The original holds the shared callback argument in s0 across calls. */
            D_01B0ACA8.state = 160;
            ((Msg_p *)command)->p0 = &D_01B04DC0[2];
            ((Msg_p *)&m60.h)->p4 = &D_01B00F70;
            func_01B16A10(command);
            ((Msg_p *)command)->p0 = p4af0;
            ((Msg_p *)&m60.h)->p4 = D_01B04DC0[2].vector;
            func_01B12C00(command);
            D_01B04DC0[2].vector[1] -= 3.0f;
            D_01B04DC0[2].vector[3] = 1.0f;
            ((Msg_p *)command)->p0 = p4e50;
            ((Msg_p *)&m60.h)->p4 = &D_01B00F70;
            func_01B16A10(command);
            p4e50->vector[0] = 1.0f;
            p4e50->vector[1] = 1.0f;
            p4e50->vector[2] = 1.0f;
            p4e50->vector[3] = 0.35f;
            setTransformLink(&command->link, &D_01B05210[1], &D_01B00F70, D_01B00D30,
                             &D_01B04DC0[2], D_01B05120, p4e50);
            func_01B18230(&command->link);
            D_01B05210[1].state = 1;
            ((AnimationNodeInit *)command)->object = p62d0;
            ((AnimationNodeInit *)&m60.h)->parent = D_01B00FB0;
            ((AnimationNodeInit *)&m60.h)->transform = &D_01B05210[1];
            ((AnimationNodeInit *)&m60.h)->resource = D_01B1D5EC;
            ((AnimationNodeInit *)&m60.h)->data = D_01B1D5C0;
            ((AnimationNodeInit *)&m60.h)->index = 1;
            func_01B1B208(&command->particle);
            setEffectResource(&command->a9, &D_01B0AB50[1], &D_01B00F70, &D_01B05210[1], D_01B00CA0,
                              D_01B00960, 1);
            func_01B1A998(&command->a9);
            ((ResourceCountdown *)command)->object = &D_01B0AB50[1];
            ((ResourceCountdown *)&m60.h)->frames = 0;
            func_01B1A960(&command->countdown);
            s->timer = 0;
            s->state++;
        }
        break;

    case 31:
        if (s->timer >= 80) {
            s->state = 32;
        }
        break;

    case 32:
        if (s->timer >= 90) {
            ((Msg_p *)&m60.h)->p4 = D_01B00FB0;
            ((Msg_p *)&m60.h)->p0 = &D_01B042B0;
            ((Msg_p *)&m60.h)->p8 = &D_01B04DC0[0];
            ((Msg_p *)&m60.h)->pC = D_01B00D30;
            func_01B111D8(&m60.h);
            D_01B042B0.f20 = 64.0f;
            D_01B042B0.f24 = 64.0f;
            D_01B042B0.f28 = 64.0f;
            D_01B042B0.f2C = 0.0f;
            D_01B042B0.f30 = 128.0f;
            D_01B042B0.f34 = 128.0f;
            D_01B042B0.f38 = 128.0f;
            D_01B042B0.f3C = 64.0f;
            D_01B042B0.f60 = 1.0f;
            D_01B042B0.f64 = 0.9f;
            ((Msg_f1 *)&m60.h)->p0 = &D_01B042B0;
            ((Msg_f1 *)&m60.h)->p4 = NULL;
            ((Msg_f1 *)&m60.h)->f8 = 0.05f;
            ((Msg_f1 *)&m60.h)->fC = 0.05f;
            func_01B11898(&m60.h);
            s->state = 60;
        }
        break;

    case 60:
        if (s->timer >= 117) {
            ((Msg_p *)&m60.h)->p0 = p4a30;
            ((Msg_p *)&m60.h)->p4 = D_01B00FB0;
            func_01B11920(&m60.h);
            setGrayscaleTransition(p4a30, 0.0f, 255.0f, 128.0f);
            ((ColorTransitionMessage *)&m60.h)->step = 0.125f;
            ((ColorTransitionMessage *)&m60.h)->transition = p4a30;
            ((ColorTransitionMessage *)&m60.h)->repetitions = 1;
            func_01B11B28(&m60.h.color);
            s->timer = 0;
            s->state++;
        }
        break;

    case 61:
        if (s->timer >= 7) {
            MsgU *command = &m60.h;
            ((Msg_p *)command)->p0 = &D_01B04810;
            ((Msg_p *)command)->p4 = &D_01B00F70;
            ((Msg_p *)command)->p8 = D_01B00CA0;
            ((Msg_p *)command)->pC = D_01B00D00;
            ((Msg_p *)command)->p10 = D_01B00CD0;
            func_01B19AE8(command);
            D_01B04810.joint = 0x72;
            D_01B04810.character = p4b90->chr;
            command->translation.object = p4cd0;
            command->translation.parent = &D_01B00F70;
            command->translation.source = &D_01B04810.node;
            func_01B16EE0(&command->translation);
            p4cd0->translation[1] = 5.0f;
            p4cd0->translation[2] = 0.0f;
            p4cd0->translation[0] = 0.5f;
            ((EffectInitMessage *)command)->object = p44f0;
            ((EffectInitMessage *)command)->parent = D_01B00FB0;
            ((EffectInitMessage *)command)->value = 0xFF;
            func_01B0F038(&command->init);
            {
                Node30 *pos = &D_01B04DC0[6];
                ComponentTransformNode *xf = &D_01B05210[5];
                Rot30 *rot = &D_01B05150;
                AnimationNode *trail = &D_01B061D0[3];
                Node30 *p4f10 = pos + 1;
                ComponentTransformNode *p5360 = xf - 4;
                ((Msg_p *)command)->p0 = pos;
                ((Msg_p *)command)->p4 = &D_01B00F70;
                func_01B16A10(command);
                pos->vector[0] = 0.0f;
                pos->vector[1] = 0.0f;
                pos->vector[2] = 5.0f;
                pos->vector[3] = 1.0f;
                ((Msg_p *)command)->p4 = &D_01B00F70;
                ((Msg_p *)command)->p0 = rot;
                func_01B17578(command);
                rot->w20 = 0x4000;
                rot->w24 = 0;
                rot->w28 = 0;
                {
                    VectorNodeInit *message = &command->vectorNode;
                    message->object = p4f10;
                    message->parent = &D_01B00F70;
                    func_01B16A10(message);
                }
                p4f10->vector[0] = 1.0f;
                p4f10->vector[1] = 1.0f;
                p4f10->vector[2] = 1.0f;
                p4f10->vector[3] = 1.08f;
                command->link.parent = &D_01B00F70;
                m60.h.link.object = xf;
                m60.h.link.source = p5360;
                m60.h.link.position = pos;
                m60.h.link.rotation = rot;
                m60.h.link.scale = p4f10;
                func_01B18230(&command->link);
                xf->state = 1;
                m60.h.particle.object = trail;
                command->particle.parent = D_01B00FB0;
                m60.h.particle.transform = xf;
                m60.h.particle.resource = D_01B1D5EC;
                command->particle.data = D_01B1D5C0;
                command->particle.index = 7;
                func_01B1B208(&command->particle);
                trail->pE0 = D_01B009C0;
                ((Msg_w1 *)command)->p0 = trail;
                ((Msg_w1 *)command)->w4 = 0x21;
                func_01B1B128(command);
                p5360->rotation = D_01B05120;
                ((P6Node30 *)p5360->scale)->v.w = 0.126f;
                p5360->position = &D_01B04C80[0].node;
                ((Msg_b1 *)&m60.h)->p0 = p5360;
                ((Msg_b1 *)&m60.h)->b5 = D_01B00F6C;
                func_01B182B8(command);
                m60.h.particle.resource = D_01B1D5EC;
                m60.h.particle.object = &D_01B061D0[8];
                command->particle.parent = D_01B00FB0;
                m60.h.particle.transform = p5360;
                command->particle.data = D_01B1D5C0;
                command->particle.index = 4;
                func_01B1B208(&command->particle);
            }
            D_01B0ACA8.state = 700;
            s->state++;
        }
        break;

    case 62:
        if (s->timer >= 8) {
            setGrayscaleTransition(p4a30, 255.0f, 0.0f, 128.0f);
            ((ColorTransitionMessage *)&m60.h)->transition = p4a30;
            ((ColorTransitionMessage *)&m60.h)->step = 0.05f;
            ((ColorTransitionMessage *)&m60.h)->repetitions = 1;
            func_01B11B28(&m60.h.color);
            m90 = &D_01B042B0;
            func_01B111B8(&m90);
            ((ResourceNodeInit *)&m60.h)->parent = &D_01B00F70;
            ((ResourceNodeInit *)&m60.h)->object = &D_01B0AB50[2];
            ((ResourceNodeInit *)&m60.h)->target = &D_01B04C80[0];
            ((ResourceNodeInit *)&m60.h)->source = D_01B00D30;
            ((ResourceNodeInit *)&m60.h)->resource = D_01B00960;
            ((ResourceNodeInit *)&m60.h)->index = 2;
            func_01B1A998(&m60.h.a9);
            ((ResourceCountdown *)&m60.h)->object = &D_01B0AB50[2];
            ((ResourceCountdown *)&m60.h)->frames = 0;
            func_01B1A960(&m60.h.countdown);
            m94 = &D_01B061D0[0];
            func_01B1B360(&m94);
            s->timer = 0;
            s->state = 50;
            goto retry;
        }
        break;

    case 50:
        s->state++;
    case 51:
        s->timer = 0;
        s->state++;
    case 52:
        s->state = 40;
        goto retry;

    case 40:
        if (func_002D0570(2) == 0) {
            s->state++;
            goto retry;
        }
        break;

    case 41:
        s->timer = 0;
        s->state = 70;
        goto retry;

    case 70:
        if (s->timer >= 34) {
            op_et_bindeff(p4b90->chr);
            s->state++;
        }
        break;

    case 71:
        ((Msg_p *)&m60.h)->p0 = p4b90;
        ((Msg_p *)&m60.h)->p4 = NULL;
        func_01B12810(&m60.h);
        ((EffectFlagMessage *)&m60.h)->object = p4b90;
        ((EffectFlagMessage *)&m60.h)->flag = 1;
        func_01B12730(&m60.h.flagMessage);
        s->zStep = 1.0f;
        s->yStep = 0.01f;
        s->state++;
        break;

    case 72:
        s->state++;
    case 73: {
        Node30 *n = &D_01B04DC0[9];
        s->zStep *= 0.95f;
        n->vector[2] -= s->zStep;
        if (s->timer >= 116) {
            s->timer = 0;
            s->state = 100;
        }
        break;
    }

    case 20: {
        MsgU *command = &m60.h;
        ((Msg_w1 *)command)->p0 = p4af0;
        ((Msg_w1 *)command)->w4 = 0xDE;
        func_01B12B58(command);
        D_01B0ACA8.state = 170;
        s->timer = 0;
        s->state++;
        break;
    }

    case 21:
        if (s->timer >= 2) {
            ((Msg_p *)&m60.h)->p0 = p62d0;
            ((Msg_p *)&m60.h)->p4 = NULL;
            func_01B1B160(&m60.h);
            ((Msg_p *)&m60.h)->p0 = &D_01B061D0[3];
            ((Msg_p *)&m60.h)->p4 = NULL;
            func_01B1B160(&m60.h);
            s->state++;
        }
        break;

    case 22:
        if (s->timer >= 89) {
            D_01B0ACA8.state = 1000;
            s->state = 100;
        }
        break;

    case 100:
        D_01B0ACA8.state = 1000;
        s->timer = 0;
        s->state++;
        break;

    case 101:
        if (s->timer >= 1) {
            MsgU *command = &m60.h;
            vec40[0] = 0.0f;
            /* Retail 0x01B0E198..0x01B0E1B4 writes x, z and w only.
             * State 101 enters directly from dispatch with no write to y. */
            vec40[2] = -50.0f;
            vec40[3] = 1.0f;
            func_002DCE08(vec40, p5600->matrix, vec40);
            vec40[1] -= 50.0f;
            ((Msg_p *)command)->p0 = p4af0;
            ((Msg_p *)command)->p4 = NULL;
            func_01B12768(command);
            ((Msg_p *)command)->p0 = p4af0;
            ((Msg_p *)command)->p4 = vec40;
            func_01B12AE8(command);
            ((Msg_w1 *)command)->p0 = p62d0;
            ((Msg_w1 *)command)->w4 = 1;
            func_01B1B160(command);
            command->w1.p0 = &D_01B061D0[3];
            command->w1.w4 = 1;
            func_01B1B160(command);
            func_001CE050(D_01B00B84, 0xB1);
            s->state++;
        }
        break;

    case 102:
        if (s->timer >= 12) {
            ((DirectionalSpriteEmitterInit *)&m60.h)->parent = (P6Node *)D_01B00FB0;
            ((DirectionalSpriteEmitterInit *)&m60.h)->storage = NULL;
            ((DirectionalSpriteEmitterInit *)&m60.h)->capacity = 0;
            ((DirectionalSpriteEmitterInit *)&m60.h)->stride = 0;
            ((DirectionalSpriteEmitterInit *)&m60.h)->velocity = p5600->matrix[2];
            ((DirectionalSpriteEmitterInit *)&m60.h)->origin = &D_01B04C80[0].node.v.x;
            ((DirectionalSpriteEmitterInit *)&m60.h)->object = &D_01B06AD0;
            func_01B0F720(&m60.h.emitter);
            D_01B06AD0.anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            D_01B06AD0.anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            setGrayscaleTransition(p4a30, 180.0f, 0.0f, 128.0f);
            ((ColorTransitionMessage *)&m60.h)->transition = p4a30;
            ((ColorTransitionMessage *)&m60.h)->step = 1.0f / 30.0f;
            ((ColorTransitionMessage *)&m60.h)->repetitions = 1;
            func_01B11B78(&m60.h.color);
            ((ResourceNodeInit *)&m60.h)->object = &D_01B0AB50[3];
            ((ResourceNodeInit *)&m60.h)->parent = &D_01B00F70;
            ((ResourceNodeInit *)&m60.h)->source = D_01B00D30;
            ((ResourceNodeInit *)&m60.h)->resource = D_01B00960;
            ((ResourceNodeInit *)&m60.h)->target = &D_01B04C80[0];
            ((ResourceNodeInit *)&m60.h)->index = 3;
            func_01B1A998(&m60.h.a9);
            ((ResourceCountdown *)&m60.h)->object = &D_01B0AB50[3];
            ((ResourceCountdown *)&m60.h)->frames = 0;
            func_01B1A960(&m60.h.countdown);
            s->state++;
        }
        break;

    case 103:
        if (s->timer >= 12) {
            s->zStep = 2.0f;
            s->yStep = -0.5f;
            s->timer = 0;
            s->state = 104;
        }
        break;

    case 104: {
        Node30 *n = &D_01B04DC0[9];
        n->vector[1] += s->yStep;
        n->vector[2] -= s->zStep;
        if (s->timer >= 30) {
            s->state = 90;
            goto retry;
        }
        break;
    }

    case 80:
        ((Msg_p *)&m60.h)->p0 = p4af0;
        ((Msg_p *)&m60.h)->p4 = p4f70->vector;
        func_01B12E30(&m60.h);
        D_01B051B0.w20 = 0;
        p4f70->vector[1] -= 60.0f;
        p4f70->vector[2] += 160.0f;
        D_01B0ACA8.state = 800;
        s->timer = 0;
        s->state++;
        break;

    case 81:
        p4f70->vector[2] -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            s->state = 90;
        }
        break;

    case 90:
        func_0014D3F0(7, 1, (s32)op_oef2_a_get(D_01B00960, 5, 0));
        D_01B0ACA8.state = 900;
        s->state++;
        break;

    case 91:
        m98 = p62d0;
        func_01B1B360(&m98);
        m9C = p62d0;
        func_01B1B258(&m9C);
        mA0 = p68d0;
        func_01B1B360(&mA0);
        mA4 = p68d0;
        func_01B1B258(&mA4);
        mA8 = &D_01B061D0[4];
        func_01B1B360(&mA8);
        mAC = &D_01B061D0[4];
        func_01B1B258(&mAC);
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 30.0f;
        vec40[3] = 1.0f;
        func_002DCE08(vec40, p5600->matrix, vec40);
        ((Msg_p *)&m60.h)->p0 = p4af0;
        ((Msg_p *)&m60.h)->p4 = vec40;
        func_01B12AE8(&m60.h);
        Ch_MotionSetHokan(p4af0->chr, 0);
        {
            Node30 *n = &D_01B04DC0[9];
            n->vector[0] = -10.0f;
            n->vector[1] = 0.0f;
            n->vector[2] = -60.0f;
            n->vector[3] = 1.0f;
        }
        D_01B051B0.w20 = 0;
        func_001CE050(D_01B00B84, 0xB3);
        Ch_MotionSetHokan(p4b90->chr, 0);
        s->timer = 0;
        s->state++;
        break;

    case 92:
        if (s->timer >= 32) {
            s32 i;
            Node30 *p4f40 = &D_01B04DC0[8];
            {
                VectorNodeInit *message = &m60.h.vectorNode;
                message->object = p4f40;
                message->parent = &D_01B00F70;
                func_01B16A10(message);
            }
            p4f40->vector[0] = 1.0f;
            p4f40->vector[1] = 1.0f;
            p4f40->vector[2] = 1.0f;
            p4f40->vector[3] = 0.05f;
            for (i = 0; i < 2; i++) {
                Node30 *pn = p4f40 + 4 + i;
                ((Msg_p *)&m60.h)->p0 = pn;
                ((Msg_p *)&m60.h)->p4 = &D_01B00F70;
                func_01B16A10(&m60.h);
                ((Msg_w1 *)&m60.h)->p0 = p4b90;
                ((Msg_w1 *)&m60.h)->w4 = D_01B00B78[i];
                ((Msg_w1 *)&m60.h)->p8 = pn->vector;
                func_01B12AB0(&m60.h);
                pn->vector[3] = 1.0f;
                {
                    TransformLinkMessage *link = &m60.h.link;
                    link->object = &D_01B05210[8 + i];
                    link->parent = &D_01B00F70;
                    link->source = D_01B00D30;
                    link->position = pn;
                    link->rotation = D_01B00D00;
                    link->scale = p4f40;
                    func_01B18230(link);
                }
                ((AnimationNodeInit *)&m60.h)->transform = &D_01B05210[8 + i];
                D_01B05210[8 + i].state = 1;
                ((AnimationNodeInit *)&m60.h)->object = &D_01B061D0[5 + i];
                ((AnimationNodeInit *)&m60.h)->parent = D_01B00FB0;
                ((AnimationNodeInit *)&m60.h)->resource = D_01B1D5EC;
                ((AnimationNodeInit *)&m60.h)->data = D_01B1D5C0;
                ((AnimationNodeInit *)&m60.h)->index = 5;
                func_01B1B208(&m60.h.particle);
            }
            s->timer = 0;
            s->state++;
        }
        break;

    case 93:
        if (s->timer >= 53) {
            register MsgU *command __asm__("$16") = &m60.h; /* DEBT(REG): The original holds the shared callback argument in s0 across calls. */
            ((ResourceNodeInit *)&m60.h)->parent = &D_01B00F70;
            ((ResourceNodeInit *)&m60.h)->resource = D_01B00960;
            ((ResourceNodeInit *)&m60.h)->source = &D_01B05210[0];
            ((ResourceNodeInit *)&m60.h)->target = D_01B00CA0;
            ((ResourceNodeInit *)command)->object = &D_01B0AB50[5];
            ((ResourceNodeInit *)&m60.h)->index = 5;
            func_01B1A998(&command->a9);
            ((ResourceCountdown *)command)->object = &D_01B0AB50[5];
            ((ResourceCountdown *)&m60.h)->frames = 0;
            func_01B1A960(&command->countdown);
            s->state++;
        }
        break;

    case 94:
        if (s->timer >= 60) {
            register MsgU *command __asm__("$16") = &m60.h; /* DEBT(REG): The original holds the shared callback argument in s0 across calls. */
            D_01B05210[0].position = &p4cd0->node;
            D_01B04DC0[1].vector[0] = 1.0f;
            D_01B04DC0[1].vector[1] = 1.0f;
            D_01B04DC0[1].vector[2] = 1.0f;
            ((AnimationNodeInit *)&m60.h)->resource = D_01B1D5EC;
            ((AnimationNodeInit *)command)->object = &D_01B061D0[0];
            p4cd0->translation[1] = 2.5f;
            D_01B04DC0[1].vector[3] = 0.122499995f;
            ((AnimationNodeInit *)&m60.h)->parent = D_01B00FB0;
            ((AnimationNodeInit *)&m60.h)->transform = &D_01B05210[0];
            ((AnimationNodeInit *)&m60.h)->data = D_01B1D5C0;
            ((AnimationNodeInit *)&m60.h)->index = 8;
            func_01B1B208(&command->particle);
            ((ResourceNodeInit *)command)->object = &D_01B0AB50[4];
            ((ResourceNodeInit *)&m60.h)->parent = &D_01B00F70;
            ((ResourceNodeInit *)&m60.h)->source = &D_01B05210[0];
            ((ResourceNodeInit *)&m60.h)->target = D_01B00CA0;
            ((ResourceNodeInit *)&m60.h)->resource = D_01B00960;
            ((ResourceNodeInit *)&m60.h)->index = 4;
            func_01B1A998(&command->a9);
            ((ResourceCountdown *)command)->object = &D_01B0AB50[4];
            ((ResourceCountdown *)&m60.h)->frames = 0;
            func_01B1A960(&command->countdown);
            s->state++;
        }
        break;

    case 95:
        if (s->timer >= 100) {
            MsgU *command = &m60.h;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            {
                LightFadeWithThreshold *fade = &m60.h.lightThreshold;
                fade->fade.object = &D_01B04970;
                fade->fade.mode = 0;
                fade->fade.rate = 0.05f;
                fade->endThreshold = 1.0f;
                func_01B15F68(fade);
            }
            s->state++;
        }
        break;

    case 96:
        if (s->timer >= 125) {
            s->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        s->timer = 0;
        s->state = 10001;
    case 10001:
        D_01B0ACA8.state = 10000;
        s->state++;
        break;

    case 10002: {
        float *position = vec40;
        mB0 = &D_01B061D0[0];
        func_01B1B360(&mB0);
        mB4 = &D_01B061D0[0];
        func_01B1B258(&mB4);
        mB8 = p44f0;
        func_01B0F188(&mB8);
        mBC = p44f0;
        func_01B0F0A0(&mBC);
        mC0 = &D_01B042B0;
        func_01B11830(&mC0);
        mC4 = &D_01B042B0;
        func_01B11260(&mC4);
        ((Msg_p *)&m60.h)->p0 = p4af0;
        ((Msg_p *)&m60.h)->p4 = position;
        func_01B12D88(&m60.h);
        ((Msg_p *)&m60.h)->p0 = p4af0;
        ((Msg_p *)&m60.h)->p4 = position;
        func_01B12AE8(&m60.h);
        mC8 = p4af0;
        func_01B13160(&mC8);
        mCC = p4af0;
        func_01B13058(&mCC);
        ((Msg_p *)&m60.h)->p0 = p4b90;
        ((Msg_p *)&m60.h)->p4 = position;
        func_01B12D88(&m60.h);
        ((Msg_p *)&m60.h)->p0 = p4b90;
        ((Msg_p *)&m60.h)->p4 = position;
        func_01B12AE8(&m60.h);
        p4b90->w6C = 0;
        mD0 = p4b90;
        func_01B13160(&mD0);
        mD4 = p4b90;
        func_01B13058(&mD4);
        mD8 = arg->p0;
        func_01B1C260(&mD8);
        break;
    }
    }

    /* Retail advances the signed frame timer with a wrapping word add. */
    s->timer = (s32)((u32)s->timer + 1U);
    s->updateCount++;
}
