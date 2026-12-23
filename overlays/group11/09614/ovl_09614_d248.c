#include "ffx/oef2.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../model_light_fade.h"
#include "../../scene_translation.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_transform.h"
/* Group 11 effect 09614. State controller at 0x01B0D248. */
#include "../../color_transition.h"
#include "../../character_node_init.h"

#include "ovl_resident.h"
#include "externs.h"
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
    ComponentTransformNode *object;
    void *parent;
    void *source;
    SceneVectorNode *position;
    SceneRotationNode *rotation;
    SceneVectorNode *scale;
} TransformLinkMessage;

typedef struct {
    void *object;
    void *parent;
    s32 value;
} EffectInitMessage_09614;

typedef struct {
    Obj4B90 *object;
    s32 flag;
} EffectFlagMessage;

extern ResourceNode D_01B0AB50[6];
extern void Ch_MotionSetHokan(struct Chr *, s32);
extern s32 MsEffectCheckMotion(s32);
extern void op_et_bindeff(struct Chr *);
extern int op_oef2_tex_clut_cue_check(s32);

extern void EgoChrDraw_init_simple(EffectInitMessage_09614 *);
extern void func_01B0F0A0(void *);
extern void EgoChrDraw_detach(void *);
extern void EgoAncBld_init_directional(EgoAncBldDirectionalInit *);
extern void EgoThTgt_clear_active(void *);
extern void EgdBlur2_init(void *);
extern void func_01B11260(void *);
extern void func_01B11830(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoFlash_start_fade(ColorTransitionMessage *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
extern void func_01B12730(EffectFlagMessage *);
extern void func_01B12768(void *);
extern void func_01B127D8(void *);
extern void func_01B12810(void *);
extern void func_01B12AB0(void *);
extern void func_01B12B58(void *);
extern void func_01B12C00(void *);
extern void func_01B12CA8(void *);
extern void func_01B12D88(void *);
extern void func_01B12FB8(CharacterNodeInit *);
extern void func_01B13058(void *);
extern void func_01B13160(void *);
extern void func_01B15D58(ModelLightInit *);
extern void EgoBgVal_start_fade(LightFadeSetup *);
extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);

extern void func_01B16EE0(SceneTranslationInit *);
extern void func_01B18230(TransformLinkMessage *);
extern void func_01B19AE8(void *);
extern void func_01B1A960(ResourceCountdown *);
extern void func_01B1A998(ResourceNodeInit *);
extern void func_01B1B128(void *);
extern void func_01B1B160(void *);
extern void func_01B1B208(AnimationNodeInit *);
extern void func_01B1B258(void *);
extern void EgoNdPart_free(void *);

extern struct Oef2Hdr *D_01B00960;
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00CA0[];
extern u8 D_01B00CC0[];
extern u8 D_01B00CD0[];
extern SceneRotationNode D_01B00D00[];
extern u8 D_01B00D30[];
extern EgoNode D_01B00F70;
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
extern SceneVectorNode D_01B04DC0[];
extern SceneRotationNode D_01B05120[];
extern SceneRotationNode D_01B05150;
extern SceneRotationNode D_01B051B0;
/* Matrix-bearing effect records, indexed in 0x150-byte strides. */
extern ComponentTransformNode D_01B05210[];
/* DEBT(ORDER): Keep a separate relocation for node 3 in the first state 12 transform. */
extern ComponentTransformNode D_01B05600[];
extern AnimationNode D_01B061D0[9];
extern EgoAncBldDirectional D_01B06AD0;
extern SceneControllerState D_01B0ACA8; /* Updated by func_01B0B6F8. */
extern u8 D_01B1D5C0[];
extern AnimationPrograms *D_01B1D5EC;

typedef struct {
    SceneRotationNode *object;
    void *parent;
} RotationNodeInit_09614;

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
} Msg_p_09614;
typedef struct {
    void *p0;
    s32 w4;
    void *p8;
} Msg_w1;
typedef struct {
    void *p0;
    void *p4;
    float f8;
    float fC;
} Msg_f1;

typedef struct {
    AnimationNode *object;
    void *parent;
    ComponentTransformNode *transform;
    AnimationPrograms *resource;
    u8 *data;
    s32 index;
} AnimationDataCommand;

/* DEBT(ORDER): Taking the address of a command member preserves the EE
 * store order when filling overlapping records in the same workspace. */
typedef union {
    LightFadeSetup light;
    ModelLightInit lightInit;
    LightFadeWithThreshold lightThreshold;
    SceneTranslationInit translation;
    VectorNodeInit vectorNode;
    Msg_p_09614 p;
    EffectInitMessage_09614 init;
    TransformLinkMessage link;
    AnimationNodeInit particle;
    AnimationDataCommand animationData;
    ResourceCountdown countdown;
    ResourceNodeInit a9;
    EffectFlagMessage flagMessage;
    Msg_w1 w1;
    struct {
        void *p0;
        s32 w4;
    } w;
    struct {
        void *p0;
        u8 b4;
    } b;
    RotationNodeInit_09614 rotationNode;
    CharacterVectorQuery characterVector;
    CharacterNodeInit characterInit;
    EffectFlagMessage flag;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b1;
    Msg_f1 f1;
    ColorTransitionMessage color;
    EgoAncBldDirectionalInit emitter;
} MsgU;

/* The shared message area: records start at its head or 0x10 bytes in. */
typedef union {
    MsgU h;
    struct {
        u8 pad00[0x10];
        MsgU r;
    } at10;
} Msg60_09614;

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

void dark_ixion_summon_scene_task(EffectControllerArg *arg)
{
    /* DEBT(TYPE): unpinned int locals alter regalloc/order on pinned $2-$6 */
    typedef union { void *p; u32 u; } RegU;
    register RegU r_2 __asm__("$2");
    register RegU r_3 __asm__("$3");
    register RegU r_4 __asm__("$4");
    register RegU r_5 __asm__("$5");
    register void *r_6 __asm__("$6");
    float mat00[4][4];
    float vec40[4];
    u8 pad50[0x10];
    Msg60_09614 m60;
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
    Obj4B90 *p4b90 = &D_01B04B90;
    SceneTranslation *p4cd0 = &D_01B04C80[1];
    ColorTransition *p4a30 = &D_01B04A30;
    Obj4B90 *p4af0 = &D_01B04AF0;
    SceneVectorNode *p4f70 = &D_01B04DC0[9];
    ComponentTransformNode *p5600 = &D_01B05210[3];

/* Immediate transitions dispatch again before either timer advances. */
retry:
    switch (s->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00960, 5, 0));
        {
            SceneTranslationInit *init;
            SceneTranslationInit *message = &m60.h.translation;
            (&m60.h.translation)->source = p5600;
            message->parent = &D_01B00F70;
            /* DEBT(ORDER): Prepare the translation argument before the object store
             * so the store fills the call delay slot. */
            init = message;
            m60.h.translation.object = &D_01B04C80[0];
            func_01B16EE0(init);
        }
        D_01B04C80[0].translation[1] = -50.0f;
        D_01B04C80[0].translation[0] = 0.0f;
        D_01B04C80[0].translation[2] = 70.0f;
        setEffectResource(&m60.at10.r.a9, &D_01B0AB50[0], &D_01B00F70, D_01B00D30, D_01B00CA0,
                          D_01B00960, 0);
        func_01B1A998(&m60.at10.r.a9);
        D_01B0AB50[0].flags |= 6;
        m60.h.countdown.object = &D_01B0AB50[0];
        m60.h.countdown.frames = 0;
        func_01B1A960(&m60.h.countdown);
        {
            ModelLightInit *message = &m60.h.lightInit;
            (&m60.h.lightInit)->object = &D_01B04970;
            message->parent = (struct EgoNode *)D_01B00FB0;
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
            (&m60.h.light)->object = &D_01B04970;
            message->rate = 0.02f;
            (&m60.h.light)->mode = 0;
            EgoBgVal_start_fade(message);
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
            SceneVectorNode *base = &D_01B04DC0[9];
            SceneVectorNode *p4fa0 = base + 1;
            SceneVectorNode *p4dc0 = base - 9;
            /* DEBT(REG): Keep the scale in s7 across the rotation call, leaving s4 for p4dc0. */
            register SceneVectorNode *nextScale __asm__("$23");
            SceneVectorNode *p4df0 = base - 8;
            SceneRotationNode *rot;
            ComponentTransformNode *x4;
            SceneTranslation *t0;
            MsgU *c;

            /* DEBT(FAKE): Split the rotation address because GCC otherwise uses s3 for both halves. */
            MIPS_HI(r_5.p, D_01B051B0);
            /* DEBT(FAKE): Complete the address in s3 after the other two high halves load. */
            MIPS_LO(rot, r_5.p, D_01B051B0);
            x4 = &D_01B05210[4];
            t0 = &D_01B04C80[0];
            c = &m60.h;
            /* The record area starts 0x10 bytes into the shared message buffer. */
            c = (MsgU *)((u8 *)c + 0x10);
            /* DEBT(ORDER): Store the object before the parent so the next vector
             * address is computed before loading the 45.0f Z offset. */
            ((VectorNodeInit *)&c->vectorNode)->object = base;
            (&c->vectorNode)->parent = &D_01B00F70;
            func_01B16A10(c);
            nextScale = p4fa0;
            base->vector[0] = t0->translation[0];
            base->vector[1] = t0->translation[1] + 5.0f;
            base->vector[2] = t0->translation[2] + 45.0f;
            base->vector[3] = 1.0f;
            (&m60.at10.r.rotationNode)->object = rot;
            (&c->rotationNode)->parent = &D_01B00F70;
            func_01B17578(c);
            /* DEBT(ORDER): Set the first angle before clearing the third. */
            ((volatile SceneRotationNode *)rot)->angles[0] = -0x1800;
            rot->angles[1] = 0;
            ((volatile SceneRotationNode *)rot)->angles[2] = 0;
            (&m60.at10.r.vectorNode)->object = nextScale;
            (&c->vectorNode)->parent = &D_01B00F70;
            func_01B16A10(c);
            m60.at10.r.link.rotation = rot;
            m60.at10.r.link.scale = nextScale;
            m60.at10.r.link.object = x4;
            c->link.parent = &D_01B00F70;
            m60.at10.r.link.position = base;
            m60.at10.r.link.source = D_01B05600;
            func_01B18230(&c->link);
            c->characterInit.parent = &D_01B00F70;
            m60.at10.r.characterInit.object = p4b90;
            m60.at10.r.characterInit.characterId = D_01B00B84;
            m60.at10.r.characterInit.flags = 0;
            func_01B12FB8(&c->characterInit);
            m60.at10.r.p.p0 = p4b90;
            m60.at10.r.p.p4 = x4;
            func_01B128B8(c);
            m60.at10.r.w.p0 = p4b90;
            c->w.w4 = 0xB0;
            func_01B12B58(c);
            m60.at10.r.b.p0 = p4b90;
            m60.at10.r.b.b4 = 0xFF;
            func_01B127D8(c);
            m60.at10.r.flag.object = p4b90;
            m60.at10.r.flag.flag = 0;
            func_01B12730(&c->flag);
            m60.at10.r.characterVector.object = p4b90;
            m60.at10.r.characterVector.output = base[1].vector;
            func_01B126C0(&c->characterVector);
            {
                AnimationNode *slot = &D_01B061D0[0];
                MsgU *d = (MsgU *)((u8 *)c - 0x10);
                m60.h.p.p0 = p4dc0;
                d->p.p4 = &D_01B00F70;
                func_01B16A10(d);
                m60.h.p.p0 = p4af0;
                m60.h.p.p4 = p4dc0->vector;
                func_01B12CA8(d);
                p4dc0->vector[1] -= 5.0f;
                p4dc0->vector[3] = 1.0f;
                vec40[0] = 0.0f;
                vec40[1] = 0.0f;
                vec40[2] = 0.0f;
                vec40[3] = 1.0f;
                sceVu0CopyMatrix(mat00, p5600->matrix);
                sceVu0CopyVector(mat00[3], D_01B00CC0);
                sceVu0ApplyMatrix(vec40, mat00, vec40);
                p4dc0->vector[0] += vec40[0];
                p4dc0->vector[2] += vec40[2];
                m60.h.vectorNode.object = p4df0;
                (&d->vectorNode)->parent = &D_01B00F70;
                func_01B16A10(d);
                /* DEBT(ORDER): Store the object before the scale vector and source. */
                ((volatile TransformLinkMessage *)&d->link)->object = &D_01B05210[0];
                p4df0->vector[0] = 1.0f;
                p4df0->vector[1] = 1.0f;
                p4df0->vector[2] = 1.0f;
                p4df0->vector[3] = 0.175f;
                (&d->link)->parent = &D_01B00F70;
                /* DEBT(ORDER): Keep the rotation address load ahead of the Z store. */
                ((volatile TransformLinkMessage *)&d->link)->source = D_01B00D30;
                m60.h.link.position = p4dc0;
                r_5.p = D_01B05120;
                m60.h.link.rotation = r_5.p;
                m60.h.link.scale = p4df0;
                func_01B18230(&d->link);
                D_01B05210[0].state = 1;
                m60.h.particle.object = slot;
                m60.h.particle.index = 0;
                d->particle.parent = D_01B00FB0;
                m60.h.particle.transform = &D_01B05210[0];
                m60.h.particle.resource = D_01B1D5EC;
                d->particle.data = D_01B1D5C0;
                func_01B1B208(&d->particle);
            }
            s->timer = 0;
            s->state = 30;
        }
        break;

    case 30:
        if (s->timer >= 80) {
            /* DEBT(REG): Keep the shared callback argument in s0 across calls. */
            register MsgU *command __asm__("$16");
            /* DEBT(REG): Keep the position in s1 while the scale address is updated in s2. */
            register SceneVectorNode *p4e20 __asm__("$17");
            SceneVectorNode *p4e50;
            ComponentTransformNode *component;
            AnimationNode *slot;
            int animationIndex;

            EgoNode *parent;

            parent = &D_01B00F70;
            command = &m60.h;
            p4e20 = &D_01B04DC0[2];
            /* DEBT(ORDER): Form the command address after the position address. */
            __asm__("" : "+r"(command));
            (&m60.h.p)->p0 = p4e20;
            /* DEBT(ORDER): Keep the position store ahead of the state update. */
            __asm__("");
            *(u32 *)&D_01B0ACA8.state = 160;
            r_4.p = command;
            component = &D_01B05210[1];
            (&command->vectorNode)->parent = parent;
            /* DEBT(ORDER): Leave the next position calculation in the call delay slot. */
            __asm__("");
            p4e50 = p4e20 + 1;
            func_01B16A10(r_4.p);
            /* DEBT(ORDER): Load the unit scale before the position query. */
            __asm__("" : : "f"(1.0f));
            m60.h.p.p0 = p4af0;
            m60.h.p.p4 = p4e20->vector;
            func_01B12C00(command);
            animationIndex = 1;
            slot = &D_01B061D0[1];
            /* DEBT(ORDER): Keep the slot index live from the position query through resource setup. */
            __asm__("" : "+r"(animationIndex));
            p4e20->vector[1] -= 3.0f;
            /* DEBT(ORDER): Finish the position vector before storing the scale node's parent. */
            *(volatile float *)&p4e20->vector[3] = 1.0f;
            m60.h.p.p0 = p4e50;
            ((volatile Msg_p_09614 *)&command->p)->p4 = parent;
            func_01B16A10(command);
            {
                /* DEBT(REG): Load the width into f0 while f20 holds the unit scale. */
                register float width __asm__("$f0");

                m60.h.link.object = component;
                r_5.p = D_01B05120;
                p4e50->vector[0] = 1.0f;
                width = 0.35f;
                p4e50->vector[3] = width;
                (&command->link)->source = D_01B00D30;
                m60.h.link.rotation = r_5.p;
                m60.h.link.position = p4e20;
                /* DEBT(ORDER): Store position and rotation before publishing the scale pointer. */
                __asm__("" : "+r"(p4e50) : "m"(m60.h.link.position), "m"(m60.h.link.rotation));
            }
            m60.h.link.scale = p4e50;
            p4e50->vector[1] = 1.0f;
            p4e50->vector[2] = 1.0f;
            command->link.parent = parent;
            func_01B18230(&command->link);
            {
                void *root = D_01B00FB0;
                r_6 = *(AnimationPrograms *volatile *)&D_01B1D5EC; /* DEBT(FAKE): volatile read steers load order */
                r_5.p = D_01B1D5C0;

                m60.h.particle.object = slot;
                r_2.u = 1;
                /* DEBT(ORDER): Activate the component before writing the animation parent. */
                ((volatile ComponentTransformNode *)component)->state = r_2.u;
                command->particle.parent = root;
                m60.h.particle.resource = r_6;
                command->particle.data = r_5.p;
                m60.h.particle.transform = component;
                command->particle.index = animationIndex;
            }
            func_01B1B208(&command->particle);
            /* DEBT(ORDER): Keep the controller's saved slot live across animation setup. */
            __asm__("");
            {
                struct Oef2Hdr *resource = D_01B00960;
                command->a9.parent = parent;
                m60.h.a9.source = component;
                command->a9.target = D_01B00CA0;
                m60.h.a9.resource = resource;
                command->a9.index = animationIndex;
                m60.h.a9.object = &D_01B0AB50[1];
            }
            func_01B1A998(&command->a9);
            m60.h.countdown.object = &D_01B0AB50[1];
            m60.h.countdown.frames = 0;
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
            SceneVectorNode *pos = &D_01B04DC0[0];
            MsgU *command = &m60.h;
            MsgU *init;
            r_2.p = D_01B00FB0;
            r_5.p = D_01B00D30;
            m60.h.p.p8 = pos;
            command->p.p4 = r_2.p;
            command->p.pC = r_5.p;
            /* DEBT(ORDER): Prepare the argument after the r_5_1 store so the object
             * pointer can be written in the call delay slot. */
            init = command;
            __asm__("" : "+r"(init) : "r"(&D_01B042B0), "m"(m60.h));
            m60.h.p.p0 = &D_01B042B0;
            EgdBlur2_init(init);
            D_01B042B0.f28 = 64.0f;
            D_01B042B0.f24 = 64.0f;
            D_01B042B0.f20 = 64.0f;
            D_01B042B0.f2C = 0.0f;
            D_01B042B0.f38 = 128.0f;
            D_01B042B0.f34 = 128.0f;
            D_01B042B0.f30 = 128.0f;
            D_01B042B0.f3C = 64.0f;
            D_01B042B0.f60 = 1.0f;
            D_01B042B0.f64 = 0.9f;
            (&m60.h.f1)->p0 = &D_01B042B0;
            (&m60.h.f1)->p4 = NULL;
            (&command->f1)->f8 = 0.05f;
            (&command->f1)->fC = 0.05f;
            ego_color_scalar_fade_start(&m60.h);
            s->state = 60;
        }
        break;

    case 60:
        if (s->timer >= 117) {
            MsgU *command = &m60.h;

            m60.h.p.p0 = p4a30;
            command->p.p4 = D_01B00FB0;
            EgoFlash_init(&m60.h);
            {
                float black = 0.0f;
                ColorTransitionMessage *fade = &m60.h.color;
                setGrayscaleTransition(p4a30, black, 255.0f, 128.0f);
                fade->transition = p4a30;
                fade->step = 0.125f;
                fade->repetitions = 1;
                EgoFlash_start_fade(fade);
            }
            s->timer = 0;
            s->state++;
        }
        break;

    case 61:
        if (s->timer >= 7) {
            MsgU *command = &m60.h;
            struct Chr *character;
            command->p.p0 = &D_01B04810;
            command->p.p4 = &D_01B00F70;
            command->p.p8 = D_01B00CA0;
            command->p.pC = D_01B00D00;
            command->p.p10 = D_01B00CD0;
            func_01B19AE8(command);
            {
                /* DEBT(FAKE): Use a local name for the same actor so its address
                 * is formed here independently of the shared p4b90 pointer. */
                extern Obj4B90 trailActor __asm__("D_01B04B90");
                r_2.p = &trailActor;
                /* DEBT(ORDER): Materialize the actor pointer before accessing the character. */
                __asm__("" : "+r"(r_2.p));
                character = ((Obj4B90 *)r_2.p)->chr;
            }
            {
                r_2.u = 0x72;
                /* DEBT(ORDER): Write the joint and character before the translation links. */
                ((volatile SceneCharacterTransform *)&D_01B04810)->joint = r_2.u;
                ((volatile SceneCharacterTransform *)&D_01B04810)->character = character;
            }
            ((volatile SceneTranslationInit *)&m60.h.translation)->source = &D_01B04810.node;
            ((volatile SceneTranslationInit *)&m60.h.translation)->object = p4cd0; /* DEBT(FAKE): volatile cast steers store order */
            command->translation.parent = &D_01B00F70;
            func_01B16EE0(&command->translation);
            p4cd0->translation[1] = 5.0f;
            /* DEBT(ORDER): Clear Z and set X before publishing the effect object. */
            *(volatile float *)&p4cd0->translation[2] = 0.0f;
            *(volatile float *)&p4cd0->translation[0] = 0.5f;
            /* DEBT(ORDER): Keep Y live while reloading the parent in v1.
             * Exclude a1 to match the register used by the parent store in the delay slot. */
            __asm__("" : "+m"(p4cd0->translation[1]) : "r"(D_01B00FB0) : "$5");
            ((volatile EffectInitMessage_09614 *)&command->init)->object = p44f0;
            (&command->init)->value = 0xFF;
            (&command->init)->parent = D_01B00FB0;
            EgoChrDraw_init_simple(&command->init);
            {
                SceneVectorNode *pos = &D_01B04DC0[6];
                AnimationNode *trail = &D_01B061D0[3];
                AnimationNode *last = &D_01B061D0[8];
                SceneRotationNode *rot = &D_01B05150;
                ComponentTransformNode *xf = &D_01B05210[5];
                SceneVectorNode *p4f10 = pos + 1;
                ComponentTransformNode *p5360 = xf - 4;
                (&command->vectorNode)->object = pos;
                (&command->vectorNode)->parent = &D_01B00F70;
                func_01B16A10(command);
                /* DEBT(ORDER): Write Z, X, Y and W before publishing the rotation node. */
                *(volatile float *)&pos->vector[2] = 5.0f;
                *(volatile float *)&pos->vector[0] = 0.0f;
                *(volatile float *)&pos->vector[1] = 0.0f;
                *(volatile float *)&pos->vector[3] = 1.0f;
                ((volatile Msg_p_09614 *)&m60.h.p)->p0 = rot; /* DEBT(FAKE): volatile cast steers store order */
                command->p.p4 = &D_01B00F70;
                func_01B17578(command);
                rot->angles[0] = 0x4000;
                rot->angles[1] = 0;
                rot->angles[2] = 0;
                {
                    VectorNodeInit *message = &command->vectorNode;
                    message->object = p4f10;
                    message->parent = &D_01B00F70;
                    func_01B16A10(message);
                }
                p4f10->vector[0] = 1.0f;
                p4f10->vector[1] = 1.0f;
                p4f10->vector[2] = 1.0f;
                /* DEBT(ORDER): Finish the trail scale before storing the transform parent. */
                *(volatile float *)&p4f10->vector[3] = 1.08f;
                ((volatile TransformLinkMessage *)&command->link)->parent = &D_01B00F70;
                m60.h.link.object = xf;
                m60.h.link.source = p5360;
                m60.h.link.position = pos;
                m60.h.link.rotation = rot;
                m60.h.link.scale = p4f10;
                func_01B18230(&command->link);
                {
                    int active = 1;
                    int index = 7;

                    r_5.p = D_01B1D5EC;
                    xf->state = active;
                    /* DEBT(ORDER): Keep the activation byte live through the state store. */
                    __asm__("" : : "r"(active));
                    m60.h.particle.resource = r_5.p;
                    /* DEBT(ORDER): Form the data pointer before storing the transform. */
                    __asm__("" : : "r"(D_01B1D5C0));
                    {
                        /* DEBT(FAKE): Name this parent separately so GCC forms its address
                         * here and reloads the next animation table address in a1. */
                        extern u8 trailRoot[] __asm__("D_01B00FB0");
                        r_5.p = trailRoot;
                        m60.h.particle.transform = xf;
                        command->particle.index = index;
                        m60.h.particle.object = trail;
                        command->particle.parent = r_5.p;
                    }
                    command->particle.data = D_01B1D5C0;
                }
                func_01B1B208(&command->particle);
                trail->pE0 = D_01B009C0;
                (&command->w1)->w4 = 0x21;
                command->w1.p0 = trail;
                func_01B1B128(command);
                {
                    EgoVec *scale;
                    void *position;

                    position = &D_01B04C80[0].node;
                    scale = (EgoVec *)p5360->scale;
                    /* DEBT(FAKE): Split the rotation address after preparing the scale and width. */
                    OVL_HI_IN2(r_4.p, D_01B05120, scale, 0.126f);
                    /* DEBT(ORDER): Delay the flag address in a1 until the rotation store. */
                    __asm__("" : "+r"(position) : : "$5");
                    /* DEBT(FAKE): Finish the address in a0 after forming the position pointer. */
                    MIPS_LO(r_4.p, r_4.p, D_01B05120);
                    ((volatile ComponentTransformNode *)p5360)->rotation = r_4.p;
                    /* DEBT(ORDER): Keep the width store between the rotation and position stores. */
                    __asm__("" : "+m"(scale->v.w));
                    *(volatile float *)&scale->v.w = 0.126f;
                    m60.h.b1.p0 = p5360;
                    ((volatile ComponentTransformNode *)p5360)->position = position;
                    r_3.u = *(volatile u8 *)&D_01B00F6C; /* DEBT(FAKE): volatile read steers load order */
                    m60.h.b1.b5 = (u8)r_3.u;
                }
                func_01B182B8(command);
                {
                    /* DEBT(ORDER): Read the program table before publishing the animation slot. */
                    AnimationPrograms *programs = *(AnimationPrograms *volatile *)&D_01B1D5EC;
                    int index = 4;

                    ((volatile AnimationNodeInit *)&m60.h.particle)->object = last;
                    command->particle.parent = D_01B00FB0;
                    m60.h.particle.transform = p5360;
                    m60.h.particle.resource = programs;
                    command->particle.data = D_01B1D5C0;
                    command->particle.index = index;
                }
                func_01B1B208(&command->particle);
            }
            D_01B0ACA8.state = 700;
            s->state++;
        }
        break;

    case 62:
        if (s->timer >= 8) {
            {
                float white = 255.0f;
                float black = 0.0f;
                ColorTransitionMessage *fade = &m60.h.color;
                setGrayscaleTransition(p4a30, white, black, 128.0f);
                fade->transition = p4a30;
                fade->step = 0.05f;
                fade->repetitions = 1;
                EgoFlash_start_fade(fade);
            }
            m90 = &D_01B042B0;
            EgoThTgt_clear_active(&m90);
            {
                MsgU *command = &m60.h;
                /* DEBT(REG): Hold the header in a3 across the parent and source stores. */
                register struct Oef2Hdr *resource __asm__("$7") = D_01B00960;
                u8 *source = D_01B00D30;
                r_2.p = &D_01B00F70;
                r_5.p = &D_01B04C80[0];
                r_6 = (void *)2;
                command->a9.parent = r_2.p;
                command->a9.source = source;
                (&m60.h.a9)->target = r_5.p;
                (&m60.h.a9)->resource = resource;
                (&command->a9)->index = (uptr)r_6;
                (&m60.h.a9)->object = &D_01B0AB50[2];
                func_01B1A998(&command->a9);
                m60.h.countdown.object = &D_01B0AB50[2];
                m60.h.countdown.frames = 0;
                func_01B1A960(&command->countdown);
            }
            m94 = &D_01B061D0[0];
            EgoNdPart_free(&m94);
            s->timer = 0;
            s->state = 50;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 50:
        s->state++;
    case 51:
        s->timer = 0;
        s->state++;
    case 52:
        s->state = 40;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 40:
        if (op_oef2_tex_clut_cue_check(2) == 0) {
            s->state++;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 41:
        s->timer = 0;
        s->state = 70;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 70:
        if (s->timer >= 34) {
            op_et_bindeff(p4b90->chr);
            s->state++;
        }
        break;

    case 71:
        {
            MsgU *first = &m60.h;
            /* DEBT(ORDER): Pass this argument directly in a0 before forming the flag message. */
            __asm__("" : "+r"(first));
            m60.h.p.p4 = NULL;
            m60.h.p.p0 = p4b90;
            func_01B12810(first);
        }
        {
            EffectFlagMessage *msg = &m60.h.flagMessage;
            int flag = 1;
            m60.h.flagMessage.object = p4b90;
            msg->flag = flag;
            func_01B12730(msg);
        }
        s->zStep = 1.0f;
        s->yStep = 0.01f;
        s->state++;
        break;

    case 72:
        s->state++;
    case 73: {
        SceneVectorNode *n = &D_01B04DC0[9];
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
        command->w1.p0 = p4af0;
        command->w1.w4 = 0xDE;
        func_01B12B58(command);
        D_01B0ACA8.state = 170;
        s->timer = 0;
        s->state++;
        break;
    }

    case 21:
        if (s->timer >= 2) {
            {
                MsgU *first = &m60.h;
                m60.h.p.p0 = p62d0;
                /* DEBT(ORDER): Store slot 1 before forming the call argument. */
                __asm__("" : "+r"(first) : "m"(m60.h.p.p0));
                m60.h.p.p4 = NULL;
                func_01B1B160(first);
            }
            {
                MsgU *second = &m60.h;
                /* DEBT(ORDER): Form the slot 3 address alongside the second argument pointer. */
                __asm__("" : "+r"(second) : "r"(&D_01B061D0[3]));
                m60.h.p.p0 = &D_01B061D0[3];
                m60.h.p.p4 = NULL;
                func_01B1B160(second);
            }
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
            /* DEBT(REG): Use the EE stack pointer for the first message address. */
            register u8 *stack __asm__("$29");
            MsgU *command;
            void *matrix;
            float z = -50.0f;
            float w = 1.0f;

            /* DEBT(ORDER): Prepare both addresses before the Z store, leaving v1 for the matrix base. */
            __asm__("" : : "r"(vec40), "r"(p5600) : "$2");
            vec40[2] = z;
            matrix = p5600->matrix;
            r_4.p = vec40;
            /* DEBT(ORDER): Set up the matrix and output arguments before storing W and X.
             * Direct dispatch into state 101 leaves Y untouched. */
            __asm__("" :  : "r"(r_4.p));
            vec40[3] = w;
            vec40[0] = 0.0f;
            sceVu0ApplyMatrix(r_4.p, matrix, vec40);
            vec40[1] -= 50.0f;
            m60.h.p.p0 = p4af0;
            m60.h.p.p4 = NULL;
            /* DEBT(FAKE): This frame places m60 at sp+0x60. Address it directly
             * so the compiler only saves &m60.h in s0 after this call. */
            func_01B12768(stack + 0x60);
            command = &m60.h;
            command->p.p0 = p4af0;
            command->p.p4 = vec40;
            func_01B12AE8(command);
            command->w1.p0 = p62d0;
            command->w1.w4 = 1;
            func_01B1B160(command);
            r_3.p = &D_01B061D0[3];
            command->w1.p0 = r_3.p;
            command->w1.w4 = 1;
            func_01B1B160(command);
            MsEffectSetMotion(D_01B00B84, 0xB1);
            s->state++;
        }
        break;

    case 102:
        if (s->timer >= 12) {
            SceneTranslation *base = &D_01B04C80[0];
            /* DEBT(FAKE): Alias the matrix table so GCC builds its address here instead of reloading p5600. */
            extern ComponentTransformNode rows[] __asm__("D_01B05210");
            EgoNode *root = (EgoNode *)D_01B00FB0;
            ComponentTransformNode *matrix = &rows[3];
            EgoAncBldDirectionalInit *emitter = &m60.h.emitter;
            /* DEBT(ORDER): Form the stack address before completing the matrix and parent addresses. */
            __asm__("" : "=m"(m60.h.emitter.parent) : "r"(emitter));
            /* DEBT(ORDER): Reserve v1 and a1 for the origin and velocity calculations. */
            __asm__("" : : "r"(matrix), "r"(root) : "$3", "$5");
            r_3.p = &base->node.v.x;
            r_5.p = matrix->matrix[2];
            emitter->parent = root;
            m60.h.emitter.storage = NULL;
            m60.h.emitter.capacity = 0;
            m60.h.emitter.stride = 0;
            /* DEBT(ORDER): Prepare the emitter address before publishing the origin.
             * The origin store keeps it between the object and velocity stores. */
            __asm__("" : "=m"(m60.h.emitter.origin) : "r"(&D_01B06AD0));
            m60.h.emitter.object = &D_01B06AD0;
            ((volatile EgoAncBldDirectionalInit *)&m60.h.emitter)->origin = r_3.p;
            m60.h.emitter.velocity = r_5.p;
            EgoAncBld_init_directional(&m60.h.emitter);
            D_01B06AD0.anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            D_01B06AD0.anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            {
                float gray = 180.0f;
                float black = 0.0f;
                ColorTransitionMessage *fade = &m60.h.color;
                setGrayscaleTransition(p4a30, gray, black, 128.0f);
                fade->transition = p4a30;
                fade->step = 1.0f / 30.0f;
                fade->repetitions = 1;
                EgoFlash_start_fade_and_detach(fade);
            }
            {
                ResourceNodeInit *msg = &m60.h.a9;
                msg->parent = &D_01B00F70;
                msg->source = D_01B00D30;
                m60.h.a9.target = base;
                r_6 = D_01B00960;
                m60.h.a9.resource = r_6;
                msg->index = 3;
                m60.h.a9.object = &D_01B0AB50[3];
            }
            func_01B1A998(&m60.h.a9);
            m60.h.countdown.object = &D_01B0AB50[3];
            m60.h.countdown.frames = 0;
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
        SceneVectorNode *n = &D_01B04DC0[9];
        n->vector[1] += s->yStep;
        n->vector[2] -= s->zStep;
        if (s->timer >= 30) {
            s->state = 90;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 80: {
        MsgU *msg = &m60.h;
        float *vec = p4f70->vector;
        /* DEBT(FAKE): Alias the actor so its address is independent of the earlier matrix reload. */
        extern Obj4B90 localActor __asm__("D_01B04AF0");
        r_5.p = &localActor;
        m60.h.p.p4 = vec;
        m60.h.p.p0 = r_5.p;
        func_01B12E30(msg);
        {
            r_4.u = 0;
            r_2.u = 800;
            D_01B0ACA8.state = r_2.u;
            r_2.p = &D_01B051B0;
            /* DEBT(ORDER): Prepare the timer and load Y and Z before clearing the first rotation angle. */
            __asm__("" : : "r"(r_4.u), "f"(p4f70->vector[1]), "f"(p4f70->vector[2]));
            ((SceneRotationNode *)r_2.p)->angles[0] = 0;
            p4f70->vector[1] -= 60.0f;
            p4f70->vector[2] += 160.0f;
            s->timer = r_4.u;
            s->state++;
        }
        break;
    }

    case 81:
        p4f70->vector[2] -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            s->state = 90;
        }
        break;

    case 90:
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00960, 5, 0));
        D_01B0ACA8.state = 900;
        s->state++;
        break;

    case 91:
        m98 = p62d0;
        EgoNdPart_free(&m98);
        m9C = p62d0;
        func_01B1B258(&m9C);
        r_3.p = &D_01B061D0[7];
        mA0 = r_3.p;
        EgoNdPart_free(&mA0);
        /* DEBT(ORDER): Keep both slot addresses live across the message handoff.
         * Exclude v1 so slot 7 is reloaded in a0 before the next call. */
        __asm__("" : "+m"(mA0) : "r"(p68d0), "r"(p62d0) : "$3");
        mA4 = p68d0;
        func_01B1B258(&mA4);
        mA8 = &D_01B061D0[4];
        EgoNdPart_free(&mA8);
        mAC = &D_01B061D0[4];
        func_01B1B258(&mAC);
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 30.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            MsgU *msg = &m60.h;
            m60.h.p.p0 = p4af0;
            msg->p.p4 = vec40;
            func_01B12AE8(&m60.h);
        }
        Ch_MotionSetHokan(p4af0->chr, 0);
        {
            int actor;
            SceneRotationNode *rotation;
            float z;
            /* DEBT(REG): Keep X in f1 while f0 holds Z. */
            register float x __asm__("$f1") = -10.0f;
            actor = D_01B00B84;
            /* DEBT(ORDER): Start the character ID load before materializing X. */
            /* DEBT(ORDER): Reserve v0 for the position after X so v1 loads the ID. */
            __asm__("" : "+f"(x) : : "$2");
            z = -60.0f;
            r_2.p = &D_01B04DC0[9];
            /* DEBT(ORDER): Prepare the position and Z before using the actor ID. */
            __asm__("" : "+r"(actor) : "r"(r_2.p), "f"(z));
            rotation = &D_01B051B0;
            /* DEBT(ORDER): Reuse v1 for the rotation after the ID load and before the vector stores. */
            __asm__("" : "+r"(actor) : "r"(rotation) : "memory");
            ((SceneVectorNode *)r_2.p)->vector[0] = x;
            ((SceneVectorNode *)r_2.p)->vector[1] = 0.0f;
            ((SceneVectorNode *)r_2.p)->vector[2] = z;
            ((SceneVectorNode *)r_2.p)->vector[3] = 1.0f;
            rotation->angles[0] = 0;
            MsEffectSetMotion(actor, 0xB3);
        }
        {
            r_5.p = p4b90;
            /* DEBT(ORDER): Materialize the node address before loading its character pointer. */
            __asm__("" : "+r"(r_5.p));
            Ch_MotionSetHokan(((Obj4B90 *)r_5.p)->chr, 0);
        }
        s->timer = 0;
        s->state++;
        break;

    case 92:
        if (s->timer >= 32) {
            SceneRotationNode *rotation;
            u8 *animationData;
            u8 *animationParent;
            u8 *source;
            s32 i;
            s32 *jointIds;
            SceneVectorNode *scale = &D_01B04DC0[8];
            MsgU *initial = &m60.h;
            m60.h.vectorNode.object = scale;
            initial->vectorNode.parent = &D_01B00F70;
            func_01B16A10(initial);
            scale->vector[2] = 1.0f;
            jointIds = D_01B00B78;
            rotation = D_01B00D00;
            animationData = D_01B1D5C0;
            animationParent = D_01B00FB0;
            source = D_01B00D30;
            scale->vector[3] = 0.05f;
            scale->vector[1] = 1.0f;
            scale->vector[0] = 1.0f;
            for (i = 0; i < 2; i++) {
                MsgU *command = &m60.h;
                SceneVectorNode *position = &D_01B04DC0[12 + i];
                ComponentTransformNode *transform = &D_01B05210[8 + i];
                m60.h.vectorNode.object = position;
                command->vectorNode.parent = &D_01B00F70;
                func_01B16A10(command);
                m60.h.w1.p8 = position->vector;
                m60.h.w1.w4 = *jointIds;
                m60.h.w1.p0 = p4b90;
                func_01B12AB0(command);
                position->vector[3] = 1.0f;
                m60.h.link.object = transform;
                m60.h.link.position = position;
                command->link.parent = &D_01B00F70;
                command->link.source = source;
                command->link.rotation = rotation;
                m60.h.link.scale = scale;
                func_01B18230(&command->link);
                r_2.u = 1;
                transform->state = r_2.u;
                m60.h.particle.resource = D_01B1D5EC;
                m60.h.particle.object = &D_01B061D0[5 + i];
                m60.h.particle.transform = transform;
                command->particle.parent = animationParent;
                command->particle.data = animationData;
                command->particle.index = 5;
                func_01B1B208(&command->particle);
                jointIds++;
            }
            s->timer = 0;
            s->state++;
        }
        break;

    case 93:
        if (s->timer >= 53) {
            MsgU *command;
            ResourceNode *node;
            struct Oef2Hdr *resource;
            void *target;
            command = &m60.h;
            node = &D_01B0AB50[5];
            resource = D_01B00960;
            /* DEBT(ORDER): Complete the header load before setting up the links. */
            __asm__("" : "+r"(resource));
            /* DEBT(ORDER): Keep the command address live across the header load. */
            __asm__("" : "+r"(command) : "r"(resource));
            r_5.p = &D_01B05210[0];
            target = D_01B00CA0;
            /* DEBT(ORDER): Form the target address across the parent store. */
            __asm__("" : "+r"(target));
            command->a9.parent = &D_01B00F70;
            /* DEBT(ORDER): Keep the source in a1 through the parent store. */
            __asm__("" : "+r"(r_5.p));
            r_6 = (void *)5;
            m60.h.a9.source = r_5.p;
            (&command->a9)->target = target;
            (&m60.h.a9)->resource = resource;
            (&command->a9)->index = (uptr)r_6;
            (&m60.h.a9)->object = node;
            func_01B1A998(&command->a9);
            m60.h.countdown.object = node;
            m60.h.countdown.frames = 0;
            func_01B1A960(&command->countdown);
            s->state++;
        }
        break;

    case 94:
        if (s->timer >= 60) {
            MsgU *command = &m60.h;
            ComponentTransformNode *component = &D_01B05210[0];
            SceneVectorNode *scale = &D_01B04DC0[1];
            ResourceNode *node;
            component->position = &p4cd0->node;
            scale->vector[0] = 1.0f;
            scale->vector[1] = 1.0f;
            scale->vector[2] = 1.0f;
            (&m60.h.animationData)->object = &D_01B061D0[0];
            (&m60.h.animationData)->transform = component;
            p4cd0->translation[1] = 2.5f;
            scale->vector[3] = 0.122499995f;
            (&command->animationData)->parent = D_01B00FB0;
            (&m60.h.animationData)->resource = D_01B1D5EC;
            (&command->animationData)->data = D_01B1D5C0;
            (&command->animationData)->index = 8;
            func_01B1B208(&command->particle);
            node = &D_01B0AB50[4];
            {
                r_5.u = 4;
                r_3.p = D_01B00CA0;
                r_6 = D_01B00960;
                command->a9.parent = &D_01B00F70;
                m60.h.a9.source = component;
                (&command->a9)->target = r_3.p;
                (&m60.h.a9)->resource = r_6;
                (&command->a9)->index = r_5.u;
                (&m60.h.a9)->object = node;
            }
            func_01B1A998(&command->a9);
            m60.h.countdown.object = node;
            m60.h.countdown.frames = 0;
            func_01B1A960(&command->countdown);
            s->state++;
        }
        break;

    case 95:
        if (s->timer >= 100) {
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            {
                LightFadeWithThreshold *fade = &m60.h.lightThreshold;
                /* DEBT(ORDER): Address the mode from the stack in the call delay slot. */
                (&m60.h.light)->mode = 0;
                fade->fade.object = &D_01B04970;
                fade->fade.rate = 0.05f;
                fade->endThreshold = 1.0f;
                EgoBgVal_start_fade_with_threshold(fade);
            }
            s->state++;
        }
        break;

    case 96:
        if (s->timer >= 125) {
            s->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        float *position;
        mB0 = &D_01B061D0[0];
        EgoNdPart_free(&mB0);
        mB4 = &D_01B061D0[0];
        func_01B1B258(&mB4);
        mB8 = p44f0;
        EgoChrDraw_detach(&mB8);
        mBC = p44f0;
        func_01B0F0A0(&mBC);
        mC0 = &D_01B042B0;
        func_01B11830(&mC0);
        mC4 = &D_01B042B0;
        func_01B11260(&mC4);
        {
            Msg_p_09614 *msg = (Msg_p_09614 *)&m60.h;
            position = vec40;
            m60.h.p.p0 = p4af0;
            msg->p4 = position;
            func_01B12D88(msg);
            m60.h.p.p0 = p4af0;
            msg->p4 = position;
            func_01B12AE8(msg);
            mC8 = p4af0;
            func_01B13160(&mC8);
            mCC = p4af0;
            func_01B13058(&mCC);
            m60.h.p.p0 = p4b90;
            msg->p4 = position;
            func_01B12D88(msg);
            msg->p4 = position;
            m60.h.p.p0 = p4b90;
            func_01B12AE8(msg);
        }
        p4b90->w6C = 0;
        mD0 = p4b90;
        func_01B13160(&mD0);
        mD4 = p4b90;
        func_01B13058(&mD4);
        mD8 = arg->p0;
        EgoListItm_unlink(&mD8);
        break;
    }
    }

    /* Retail advances the signed frame timer with a wrapping word add. */
    s->timer = (s32)((u32)s->timer + 1U);
    s->updateCount++;
}
