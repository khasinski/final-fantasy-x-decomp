#include "../../model_light_fade.h"
#include "../../scene_translation.h"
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
    u8 pad00[0x20];
    float vector[4];
    u8 pad30[0x20];
    ComponentTransformNode *transform;
    void *particleData;
    u8 pad58[0x88];
    void *pE0;
    u8 padE4[0x1C];
} ParticleInstance; /* size 0x100 */

typedef struct {
    u8 pad00[0x60];
    void *p60;
    void *p64;
} Obj6AD0;

typedef struct {
    u8 pad00[0x1C];
    void *source;
    void *position;
    void *bank6Entry;
    s32 w28;
    u32 flags;
    u8 pad30[4];
    s32 w34;
} ResourceEffect; /* 0x38 */

typedef struct {
    ComponentTransformNode *object;
    void *parent;
    void *source;
    Node30 *position;
    Rot30 *rotation;
    Node30 *scale;
} TransformLinkMessage;

typedef struct {
    ResourceEffect *object;
    void *parent;
    void *source;
    void *position;
    struct Oef2Hdr *resource;
    s32 resourceIndex;
} EffectResourceMessage;

/* 01B1B5E8 indexes both tables with the same particle program number. */
typedef struct {
    u8 pad00[0x10];
    u32 **programs;
    u8 pad14[0x0C];
    float vectors[0][4]; /* Starting vector for each particle program. */
} ParticleDefinitionTable;

typedef struct {
    ParticleInstance *object;
    void *parent;
    ComponentTransformNode *transform;
    ParticleDefinitionTable *definitions;
    void *particleData;
    s32 index;
} ParticleStartMessage;

typedef struct {
    void *object;
    void *parent;
    s32 value;
} EffectInitMessage;

typedef struct {
    Obj4B90 *object;
    s32 flag;
} EffectFlagMessage;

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
extern void func_01B0F720(void *);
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
extern void func_01B15D58(void *);
extern void func_01B15E88(LightFadeSetup *);
extern void func_01B15F68(LightFadeWithAlpha *);
extern void func_01B16A10(void *);

extern void func_01B16EE0(SceneTranslationInit *);
extern void func_01B17578(void *);
extern void func_01B18230(TransformLinkMessage *);
extern void func_01B182B8(void *);
extern void func_01B19AE8(void *);
extern void func_01B1A960(void *);
extern void func_01B1A998(EffectResourceMessage *);
extern void func_01B1B128(void *);
extern void func_01B1B160(void *);
extern void func_01B1B208(ParticleStartMessage *);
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
extern SceneTranslation D_01B04C80;
extern SceneTranslation D_01B04CD0;
/* Node records are 0x30 bytes apart. State 12 takes its origin at element 9
 * and accesses three neighbours at offsets -0x1B0, -0x180 and +0x30. */
extern Node30 D_01B04DC0[];
extern Rot30 D_01B05120[];
extern Rot30 D_01B05150;
extern Rot30 D_01B051B0;
/* Matrix-bearing effect records, indexed in 0x150-byte strides. */
extern ComponentTransformNode D_01B05210[];
extern ParticleInstance D_01B061D0;
extern ParticleInstance D_01B062D0;
extern ParticleInstance D_01B064D0;
extern ParticleInstance D_01B065D0;
extern ParticleInstance D_01B066D0[];
extern ParticleInstance D_01B068D0;
extern ParticleInstance D_01B069D0;
extern Obj6AD0 D_01B06AD0;
extern ResourceEffect D_01B0AB50;
extern ResourceEffect D_01B0AB88;
extern ResourceEffect D_01B0ABC0;
extern ResourceEffect D_01B0ABF8;
extern ResourceEffect D_01B0AC30;
extern ResourceEffect D_01B0AC68;
extern s32 D_01B0ACC0;
extern u8 D_01B1D5C0[];
extern ParticleDefinitionTable *D_01B1D5EC;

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

typedef union {
    LightFadeSetup light;
    LightFadeWithAlpha lightAlpha;
    SceneTranslationInit translation;
    VectorNodeInit vectorNode;
    struct {
        u8 pad00[0x10];
        union {
            VectorNodeInit vectorNode;
            RotationNodeInit rotationNode;
            CharacterVectorQuery characterVector;
        } record;
    } m70node;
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
    struct {
        u8 pad00[0x10];
        TransformLinkMessage link;
    } m70link;
    ParticleStartMessage particle;
    EffectResourceMessage a9;
    EffectFlagMessage flagMessage;
    struct {
        u8 pad00[0x10];
        EffectFlagMessage message;
    } m70flag;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } w1;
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
    struct {
        void *p0;
        void *p4;
        void *p8;
        u16 hC;
        u16 hE;
        void *p10;
        void *p14;
    } f7;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } m70;
    struct {
        u8 pad00[0x10];
        EffectResourceMessage message;
    } m70a;
    struct {
        u8 pad00[0x10];
        CharacterNodeInit characterInit;
    } m70c;
    struct {
        u8 pad00[0x10];
        void *object;
        u8 value;
    } m70byte;
    struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
    } m70w;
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

static inline void setEffectResource(EffectResourceMessage *message, ResourceEffect *object,
                                     void *parent, void *source, void *position,
                                     struct Oef2Hdr *resource, s32 index)
{
    message->object = object;
    message->parent = parent;
    message->source = source;
    message->position = position;
    message->resource = resource;
    message->resourceIndex = index;
}

static inline void setParticleStart(ParticleStartMessage *message, ParticleInstance *object,
                                    void *parent, ComponentTransformNode *transform, ParticleDefinitionTable *definitions,
                                    void *particleData, s32 index)
{
    message->object = object;
    message->parent = parent;
    message->transform = transform;
    message->definitions = definitions;
    message->particleData = particleData;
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
    ParticleInstance *p62d0 = &D_01B062D0;
    EffectController *s = arg->obj;
    u8 *p44f0 = D_01B044F0;
    ParticleInstance *p68d0 = &D_01B068D0;
    Obj4B90 *p4af0 = &D_01B04AF0;
    Obj4B90 *p4b90 = &D_01B04B90;
    ColorTransition *p4a30 = &D_01B04A30;
    SceneTranslation *p4cd0 = &D_01B04CD0;
    Node30 *p4f70 = &D_01B04DC0[9];

/* Immediate transitions dispatch again before either timer advances. */
retry:
    switch (s->state) {
    case 0:
        func_0014D3F0(7, 0, (s32)op_oef2_a_get(D_01B00960, 5, 0));
        {
            SceneTranslationInit *message = &m60.translation;
            message->parent = &D_01B00F70;
            message->object = &D_01B04C80;
            message->source = &D_01B05210[3];
            func_01B16EE0(&m60.translation);
        }
        D_01B04C80.translation[0] = 0.0f;
        D_01B04C80.translation[1] = -50.0f;
        D_01B04C80.translation[2] = 70.0f;
        setEffectResource(&m60.m70a.message, &D_01B0AB50, &D_01B00F70, D_01B00D30, D_01B00CA0,
                          D_01B00960, 0);
        func_01B1A998(&m60.m70a.message);
        D_01B0AB50.flags |= 6;
        m60.p.p0 = &D_01B0AB50;
        m60.p.p4 = NULL;
        func_01B1A960(&m60);
        m60.p.p0 = &D_01B04970;
        m60.p.p4 = D_01B00FB0;
        func_01B15D58(&m60);
        s->state = 10;
    case 10:
        D_01B04970.color[0] = 0.5f;
        D_01B04970.color[2] = 0.5f;
        D_01B04970.color[1] = 0.5f;
        D_01B04970.factors[0] = 0.5f;
        D_01B04970.factors[1] = 0.5f;
        D_01B04970.factors[2] = 0.5f;
        D_01B04970.factors[3] = 0.5f;
        m60.light.object = &D_01B04970;
        m60.light.mode = 0;
        m60.light.rate = 0.02f;
        func_01B15E88(&m60.light);
        s->state++;
        break;

    case 11:
        s->timer = 0;
        s->state = 12;
        break;

    case 12:
        if (s->timer >= 10) {
            Node30 *p4fa0 = &D_01B04DC0[10];
            Node30 *p4dc0 = &D_01B04DC0[0];
            Node30 *p4df0 = &D_01B04DC0[1];
            m60.m70.p0 = &D_01B04DC0[9];
            m60.m70.p4 = &D_01B00F70;
            func_01B16A10(&m60.m70.p0);
            D_01B04DC0[9].vector[0] = D_01B04C80.translation[0];
            D_01B04DC0[9].vector[2] = D_01B04C80.translation[2] + 45.0f;
            D_01B04DC0[9].vector[1] = D_01B04C80.translation[1] + 5.0f;
            D_01B04DC0[9].vector[3] = 1.0f;
            {
                RotationNodeInit *message = &m60.m70node.record.rotationNode;
                message->object = &D_01B051B0;
                message->parent = &D_01B00F70;
                func_01B17578(message);
            }
            D_01B051B0.w20 = -0x1800;
            D_01B051B0.w24 = 0;
            D_01B051B0.w28 = 0;
            {
                VectorNodeInit *message = &m60.m70node.record.vectorNode;
                message->object = p4fa0;
                message->parent = &D_01B00F70;
                func_01B16A10(message);
            }
            setTransformLink(&m60.m70link.link, &D_01B05210[4], &D_01B00F70, &D_01B05210[3],
                             &D_01B04DC0[9], &D_01B051B0, p4fa0);
            func_01B18230(&m60.m70link.link);
            {
                CharacterNodeInit *character = &m60.m70c.characterInit;
                character->parent = &D_01B00F70;
                character->object = p4b90;
                character->characterId = D_01B00B84;
                character->flags = 0;
                func_01B12FB8(character);
            }
            m60.m70.p0 = p4b90;
            m60.m70.p4 = &D_01B05210[4];
            func_01B128B8(&m60.m70.p0);
            m60.m70w.p0 = p4b90;
            m60.m70w.w4 = 0xB0;
            func_01B12B58(&m60.m70w.p0);
            m60.m70.p0 = p4b90;
            m60.m70byte.value = 0xFF;
            func_01B127D8(&m60.m70.p0);
            m60.m70flag.message.object = p4b90;
            m60.m70flag.message.flag = 0;
            func_01B12730(&m60.m70flag.message);
            {
                CharacterVectorQuery *message = &m60.m70node.record.characterVector;
                message->object = p4b90;
                message->output = p4fa0->vector;
                func_01B126C0(message);
            }
            m60.p.p0 = p4dc0;
            m60.p.p4 = &D_01B00F70;
            func_01B16A10(&m60);
            m60.p.p0 = p4af0;
            m60.p.p4 = p4dc0->vector;
            func_01B12CA8(&m60);
            p4dc0->vector[1] -= 5.0f;
            p4dc0->vector[3] = 1.0f;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            func_002DD0C0(mat00, D_01B05210[3].matrix);
            func_002DD0B0(mat00[3], D_01B00CC0);
            func_002DCE08(vec40, mat00, vec40);
            p4dc0->vector[0] += vec40[0];
            p4dc0->vector[2] += vec40[2];
            {
                VectorNodeInit *message = &m60.vectorNode;
                message->object = p4df0;
                message->parent = &D_01B00F70;
                func_01B16A10(message);
            }
            p4df0->vector[0] = 1.0f;
            p4df0->vector[1] = 1.0f;
            p4df0->vector[2] = 1.0f;
            p4df0->vector[3] = 0.175f;
            setTransformLink(&m60.link, &D_01B05210[0], &D_01B00F70, D_01B00D30, p4dc0,
                             D_01B05120, p4df0);
            func_01B18230(&m60.link);
            D_01B05210[0].state = 1;
            m60.particle.object = &D_01B061D0;
            m60.particle.parent = D_01B00FB0;
            m60.particle.transform = &D_01B05210[0];
            m60.particle.definitions = D_01B1D5EC;
            m60.particle.particleData = D_01B1D5C0;
            m60.particle.index = 0;
            func_01B1B208(&m60.particle);
            s->timer = 0;
            s->state = 30;
        }
        break;

    case 30:
        if (s->timer >= 80) {
            Node30 *p4e50 = &D_01B04DC0[3];
            register Msg60 *command __asm__("$16") = &m60; /* DEBT(REG): The original holds the shared callback argument in s0 across calls. */
            D_01B0ACC0 = 160;
            command->p.p0 = &D_01B04DC0[2];
            m60.p.p4 = &D_01B00F70;
            func_01B16A10(command);
            command->p.p0 = p4af0;
            m60.p.p4 = D_01B04DC0[2].vector;
            func_01B12C00(command);
            D_01B04DC0[2].vector[1] -= 3.0f;
            D_01B04DC0[2].vector[3] = 1.0f;
            command->p.p0 = p4e50;
            m60.p.p4 = &D_01B00F70;
            func_01B16A10(command);
            p4e50->vector[0] = 1.0f;
            p4e50->vector[1] = 1.0f;
            p4e50->vector[2] = 1.0f;
            p4e50->vector[3] = 0.35f;
            setTransformLink(&command->link, &D_01B05210[1], &D_01B00F70, D_01B00D30,
                             &D_01B04DC0[2], D_01B05120, p4e50);
            func_01B18230(&command->link);
            D_01B05210[1].state = 1;
            command->particle.object = p62d0;
            m60.particle.parent = D_01B00FB0;
            m60.particle.transform = &D_01B05210[1];
            m60.particle.definitions = D_01B1D5EC;
            m60.particle.particleData = D_01B1D5C0;
            m60.particle.index = 1;
            func_01B1B208(&command->particle);
            setEffectResource(&command->a9, &D_01B0AB88, &D_01B00F70, &D_01B05210[1], D_01B00CA0,
                              D_01B00960, 1);
            func_01B1A998(&command->a9);
            command->p.p0 = &D_01B0AB88;
            m60.p.p4 = NULL;
            func_01B1A960(command);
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
            m60.p.p4 = D_01B00FB0;
            m60.p.p0 = &D_01B042B0;
            m60.p.p8 = &D_01B04DC0[0];
            m60.p.pC = D_01B00D30;
            func_01B111D8(&m60);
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
            m60.f1.p0 = &D_01B042B0;
            m60.f1.p4 = NULL;
            m60.f1.f8 = 0.05f;
            m60.f1.fC = 0.05f;
            func_01B11898(&m60);
            s->state = 60;
        }
        break;

    case 60:
        if (s->timer >= 117) {
            m60.p.p0 = p4a30;
            m60.p.p4 = D_01B00FB0;
            func_01B11920(&m60);
            setGrayscaleTransition(p4a30, 0.0f, 255.0f, 128.0f);
            m60.color.step = 0.125f;
            m60.color.transition = p4a30;
            m60.color.repetitions = 1;
            func_01B11B28(&m60.color);
            s->timer = 0;
            s->state++;
        }
        break;

    case 61:
        if (s->timer >= 7) {
            Msg60 *command = &m60;
            command->p.p0 = &D_01B04810;
            command->p.p4 = &D_01B00F70;
            command->p.p8 = D_01B00CA0;
            command->p.pC = D_01B00D00;
            command->p.p10 = D_01B00CD0;
            func_01B19AE8(command);
            D_01B04810.character = p4b90->chr;
            D_01B04810.joint = 0x72;
            command->translation.object = p4cd0;
            command->translation.parent = &D_01B00F70;
            command->translation.source = &D_01B04810.node;
            func_01B16EE0(&command->translation);
            p4cd0->translation[0] = 0.5f;
            p4cd0->translation[1] = 5.0f;
            p4cd0->translation[2] = 0.0f;
            command->init.object = p44f0;
            command->init.parent = D_01B00FB0;
            command->init.value = 0xFF;
            func_01B0F038(&command->init);
            {
                Node30 *p4f10 = &D_01B04DC0[7];
                ComponentTransformNode *p5360 = &D_01B05210[1];
                command->p.p0 = &D_01B04DC0[6];
                command->p.p4 = &D_01B00F70;
                func_01B16A10(command);
                D_01B04DC0[6].vector[0] = 0.0f;
                D_01B04DC0[6].vector[1] = 0.0f;
                D_01B04DC0[6].vector[2] = 5.0f;
                D_01B04DC0[6].vector[3] = 1.0f;
                command->p.p0 = &D_01B05150;
                command->p.p4 = &D_01B00F70;
                func_01B17578(command);
                D_01B05150.w20 = 0x4000;
                D_01B05150.w24 = 0;
                D_01B05150.w28 = 0;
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
                setTransformLink(&command->link, &D_01B05210[5], &D_01B00F70, p5360,
                                 &D_01B04DC0[6], &D_01B05150, p4f10);
                func_01B18230(&command->link);
                D_01B05210[5].state = 1;
                setParticleStart(&command->particle, &D_01B064D0, D_01B00FB0, &D_01B05210[5],
                                 D_01B1D5EC, D_01B1D5C0, 7);
                func_01B1B208(&command->particle);
                D_01B064D0.pE0 = D_01B009C0;
                command->w1.p0 = &D_01B064D0;
                command->w1.w4 = 0x21;
                func_01B1B128(command);
                p5360->position = &D_01B04C80.node;
                p5360->rotation = D_01B05120;
                ((P6Node30 *)p5360->scale)->v.w = 0.126f;
                command->b1.p0 = p5360;
                command->b1.b5 = D_01B00F6C;
                func_01B182B8(command);
                command->particle.object = &D_01B069D0;
                command->particle.parent = D_01B00FB0;
                command->particle.transform = p5360;
                command->particle.definitions = D_01B1D5EC;
                command->particle.particleData = D_01B1D5C0;
                command->particle.index = 4;
                func_01B1B208(&command->particle);
            }
            D_01B0ACC0 = 700;
            s->state++;
        }
        break;

    case 62:
        if (s->timer >= 8) {
            setGrayscaleTransition(p4a30, 255.0f, 0.0f, 128.0f);
            m60.color.transition = p4a30;
            m60.color.step = 0.05f;
            m60.color.repetitions = 1;
            func_01B11B28(&m60.color);
            m90 = &D_01B042B0;
            func_01B111B8(&m90);
            m60.a9.parent = &D_01B00F70;
            m60.a9.object = &D_01B0ABC0;
            m60.a9.position = &D_01B04C80;
            m60.a9.source = D_01B00D30;
            m60.a9.resource = D_01B00960;
            m60.a9.resourceIndex = 2;
            func_01B1A998(&m60.a9);
            m60.p.p0 = &D_01B0ABC0;
            m60.p.p4 = NULL;
            func_01B1A960(&m60);
            m94 = &D_01B061D0;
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
        m60.p.p0 = p4b90;
        m60.p.p4 = NULL;
        func_01B12810(&m60);
        m60.flagMessage.object = p4b90;
        m60.flagMessage.flag = 1;
        func_01B12730(&m60.flagMessage);
        s->zStep = 1.0f;
        s->yStep = 0.01f;
        s->state++;
        break;

    case 72:
        s->state++;
    case 73:
        s->zStep *= 0.95f;
        p4f70->vector[2] -= s->zStep;
        if (s->timer >= 116) {
            s->timer = 0;
            s->state = 100;
        }
        break;

    case 20: {
        Msg60 *command = &m60;
        command->w1.p0 = p4af0;
        command->w1.w4 = 0xDE;
        func_01B12B58(command);
        D_01B0ACC0 = 170;
        s->timer = 0;
        s->state++;
        break;
    }

    case 21:
        if (s->timer >= 2) {
            m60.p.p0 = p62d0;
            m60.p.p4 = NULL;
            func_01B1B160(&m60);
            m60.p.p0 = &D_01B064D0;
            m60.p.p4 = NULL;
            func_01B1B160(&m60);
            s->state++;
        }
        break;

    case 22:
        if (s->timer >= 89) {
            D_01B0ACC0 = 1000;
            s->state = 100;
        }
        break;

    case 100:
        D_01B0ACC0 = 1000;
        s->timer = 0;
        s->state++;
        break;

    case 101:
        if (s->timer >= 1) {
            Msg60 *command = &m60;
            vec40[0] = 0.0f;
            /* Retail 0x01B0E198..0x01B0E1B4 writes x, z and w only.
             * State 101 enters directly from dispatch with no write to y. */
            vec40[2] = -50.0f;
            vec40[3] = 1.0f;
            func_002DCE08(vec40, D_01B05210[3].matrix, vec40);
            vec40[1] -= 50.0f;
            command->p.p0 = p4af0;
            command->p.p4 = NULL;
            func_01B12768(command);
            command->p.p4 = vec40;
            command->p.p0 = p4af0;
            func_01B12AE8(command);
            command->w1.p0 = p62d0;
            command->w1.w4 = 1;
            func_01B1B160(command);
            command->w1.p0 = &D_01B064D0;
            command->w1.w4 = 1;
            func_01B1B160(command);
            func_001CE050(D_01B00B84, 0xB1);
            s->state++;
        }
        break;

    case 102:
        if (s->timer >= 12) {
            m60.f7.p0 = &D_01B06AD0;
            m60.f7.p4 = D_01B00FB0;
            m60.f7.p8 = NULL;
            m60.f7.hC = 0;
            m60.f7.hE = 0;
            m60.f7.p14 = D_01B05210[3].matrix[2];
            m60.f7.p10 = &D_01B04C80.node.v.x;
            func_01B0F720(&m60);
            D_01B06AD0.p60 = op_oef2_a_get(D_01B00960, 9, 0);
            D_01B06AD0.p64 = op_oef2_a_get(D_01B00960, 9, 0);
            setGrayscaleTransition(p4a30, 180.0f, 0.0f, 128.0f);
            m60.color.transition = p4a30;
            m60.color.step = 1.0f / 30.0f;
            m60.color.repetitions = 1;
            func_01B11B78(&m60.color);
            m60.a9.object = &D_01B0ABF8;
            m60.a9.parent = &D_01B00F70;
            m60.a9.source = D_01B00D30;
            m60.a9.resource = D_01B00960;
            m60.a9.position = &D_01B04C80;
            m60.a9.resourceIndex = 3;
            func_01B1A998(&m60.a9);
            m60.p.p0 = &D_01B0ABF8;
            m60.p.p4 = NULL;
            func_01B1A960(&m60);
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

    case 104:
        D_01B04DC0[9].vector[1] += s->yStep;
        D_01B04DC0[9].vector[2] -= s->zStep;
        if (s->timer >= 30) {
            s->state = 90;
            goto retry;
        }
        break;

    case 80:
        m60.p.p0 = p4af0;
        m60.p.p4 = p4f70->vector;
        func_01B12E30(&m60);
        D_01B051B0.w20 = 0;
        p4f70->vector[1] -= 60.0f;
        p4f70->vector[2] += 160.0f;
        D_01B0ACC0 = 800;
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
        D_01B0ACC0 = 900;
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
        mA8 = &D_01B065D0;
        func_01B1B360(&mA8);
        mAC = &D_01B065D0;
        func_01B1B258(&mAC);
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 30.0f;
        vec40[3] = 1.0f;
        func_002DCE08(vec40, D_01B05210[3].matrix, vec40);
        m60.p.p0 = p4af0;
        m60.p.p4 = vec40;
        func_01B12AE8(&m60);
        Ch_MotionSetHokan(p4af0->chr, 0);
        p4f70->vector[0] = -10.0f;
        p4f70->vector[1] = 0.0f;
        p4f70->vector[2] = -60.0f;
        p4f70->vector[3] = 1.0f;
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
                VectorNodeInit *message = &m60.vectorNode;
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
                m60.p.p0 = pn;
                m60.p.p4 = &D_01B00F70;
                func_01B16A10(&m60);
                m60.w1.p0 = p4b90;
                m60.w1.w4 = D_01B00B78[i];
                m60.w1.p8 = pn->vector;
                func_01B12AB0(&m60);
                pn->vector[3] = 1.0f;
                {
                    TransformLinkMessage *link = &m60.link;
                    link->object = &D_01B05210[8 + i];
                    link->parent = &D_01B00F70;
                    link->source = D_01B00D30;
                    link->position = pn;
                    link->rotation = D_01B00D00;
                    link->scale = p4f40;
                    func_01B18230(link);
                }
                D_01B05210[8 + i].state = 1;
                m60.particle.object = &D_01B066D0[i];
                m60.particle.parent = D_01B00FB0;
                m60.particle.transform = &D_01B05210[8 + i];
                m60.particle.definitions = D_01B1D5EC;
                m60.particle.particleData = D_01B1D5C0;
                m60.particle.index = 5;
                func_01B1B208(&m60.particle);
            }
            s->timer = 0;
            s->state++;
        }
        break;

    case 93:
        if (s->timer >= 53) {
            register Msg60 *command __asm__("$16") = &m60; /* DEBT(REG): The original holds the shared callback argument in s0 across calls. */
            command->a9.object = &D_01B0AC68;
            m60.a9.parent = &D_01B00F70;
            m60.a9.source = &D_01B05210[0];
            m60.a9.position = D_01B00CA0;
            m60.a9.resource = D_01B00960;
            m60.a9.resourceIndex = 5;
            func_01B1A998(&command->a9);
            command->p.p0 = &D_01B0AC68;
            m60.p.p4 = NULL;
            func_01B1A960(command);
            s->state++;
        }
        break;

    case 94:
        if (s->timer >= 60) {
            register Msg60 *command __asm__("$16") = &m60; /* DEBT(REG): The original holds the shared callback argument in s0 across calls. */
            p4cd0->translation[1] = 2.5f;
            D_01B05210[0].position = &p4cd0->node;
            D_01B04DC0[1].vector[0] = 1.0f;
            D_01B04DC0[1].vector[1] = 1.0f;
            D_01B04DC0[1].vector[2] = 1.0f;
            D_01B04DC0[1].vector[3] = 0.1225f;
            command->particle.object = &D_01B061D0;
            m60.particle.parent = D_01B00FB0;
            m60.particle.transform = &D_01B05210[0];
            m60.particle.definitions = D_01B1D5EC;
            m60.particle.particleData = D_01B1D5C0;
            m60.particle.index = 8;
            func_01B1B208(&command->particle);
            command->a9.object = &D_01B0AC30;
            m60.a9.parent = &D_01B00F70;
            m60.a9.source = &D_01B05210[0];
            m60.a9.position = D_01B00CA0;
            m60.a9.resource = D_01B00960;
            m60.a9.resourceIndex = 4;
            func_01B1A998(&command->a9);
            command->p.p0 = &D_01B0AC30;
            m60.p.p4 = NULL;
            func_01B1A960(command);
            s->state++;
        }
        break;

    case 95:
        if (s->timer >= 100) {
            Msg60 *command = &m60;
            D_01B04970.color[0] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[3] = 1.0f;
            {
                LightFadeWithAlpha *fade = &m60.lightAlpha;
                fade->fade.object = &D_01B04970;
                fade->fade.mode = 0;
                fade->fade.rate = 0.05f;
                fade->alpha = 1.0f;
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
        D_01B0ACC0 = 10000;
        s->state++;
        break;

    case 10002: {
        float *position = vec40;
        mB0 = &D_01B061D0;
        func_01B1B360(&mB0);
        mB4 = &D_01B061D0;
        func_01B1B258(&mB4);
        mB8 = p44f0;
        func_01B0F188(&mB8);
        mBC = p44f0;
        func_01B0F0A0(&mBC);
        mC0 = &D_01B042B0;
        func_01B11830(&mC0);
        mC4 = &D_01B042B0;
        func_01B11260(&mC4);
        m60.p.p0 = p4af0;
        m60.p.p4 = position;
        func_01B12D88(&m60);
        m60.p.p0 = p4af0;
        m60.p.p4 = position;
        func_01B12AE8(&m60);
        mC8 = p4af0;
        func_01B13160(&mC8);
        mCC = p4af0;
        func_01B13058(&mCC);
        m60.p.p0 = p4b90;
        m60.p.p4 = position;
        func_01B12D88(&m60);
        m60.p.p0 = p4b90;
        m60.p.p4 = position;
        func_01B12AE8(&m60);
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
