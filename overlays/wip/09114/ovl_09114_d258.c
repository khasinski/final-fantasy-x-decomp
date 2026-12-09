#include "../../color_and_scalar_fade.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_translation.h"

struct Chr;
struct Oef2Hdr;

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[4];
    float zStep;      /* 0x20 */
    float yStep;      /* 0x24 */
    u8 pad28[4];
    u32 totalFrames;        /* 0x2C */
    s32 stateFrames;        /* 0x30 */
} ObjD258;

typedef struct {
    void *node;
    ObjD258 *obj;
} ArgD258;

typedef struct {
    u8 pad00[0x20];
    float vector[4];
} ObjVec20;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
} ObjRot20;




typedef struct {
    SceneCharacterTransform transform;
    u8 pad158[8];
} JointAttachment;

typedef union {
    TransformNodeInit joint;
    SceneTranslationInit translation;
    ComponentTransformInit component;
    struct {
        u8 pad00[0x10];
        ComponentTransformInit message;
    } component70;
    P5Args character;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
    } p;
    AnimationNodeInit particle;
    ResourceNodeInit resource;
    ResourceCountdown countdown;
    struct {
        void *p0;
        void *p4;
        void *p8;
        s32 wC;
        void *p10;
        s32 w14;
    } pwp;
    struct {
        void *p0;
        void *p4;
        void *p8;
        u16 hC;
        u16 hE;
        void *p10;
        void *p14;
    } h;
    struct {
        void *p0;
        s32 w4;
        s32 w8;
    } w;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } wp;
    ColorTransitionMessage color;
    LightFadeWithAlpha lightAlpha;
    LightFadeSetup light;
    ColorAndScalarFade colorFade;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b;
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
        ResourceNodeInit message;
    } resource70;
    struct {
        u8 pad00[0x10];
        CharacterNodeInit characterInit;
    } m70c;
    struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
    } m70w1;
    struct {
        u8 pad00[0x10];
        void *p0;
        u8 b4;
    } m70b;
} Msg60;

extern s32 D_01B00044;
extern struct Oef2Hdr *D_01B00960;
extern u8 D_01B00964;
extern u8 D_01B00970[];
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern u8 D_01B00CA0[];
extern u8 D_01B00CC0[];
extern u8 D_01B00CD0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D30[];
extern P6Node D_01B00F70;
extern u8 D_01B00FB0[];
extern ObjVec20 D_01B00FF0;
extern u8 D_01B011D0[];
extern ColorAndScalarTarget D_01B042B0;
extern u8 D_01B044F0[];
extern u8 D_01B04510[];
typedef struct {
    u8 pad00[0x30];
    float values[4];
    SceneTranslation *source;
    u8 pad44[0x0C];
} PositionLink;

extern PositionLink D_01B04570[2];
extern u8 D_01B04610[];
extern u8 D_01B04630[];
typedef struct {
    u8 pad00[0x30];
    float position[4];
    u8 pad40[4];
    float progress;
    float step;
} PositionTransition;

extern PositionTransition D_01B04650;
extern JointAttachment D_01B046B0[2];
extern ModelLight D_01B04970;
extern ColorTransition D_01B04A30;
extern P5Chr D_01B04AF0;
extern P5Chr D_01B04B90;
extern SceneTranslation D_01B04C30;
extern SceneTranslation D_01B04C80;
extern SceneTranslation D_01B04CD0;
extern ObjVec20 D_01B04DC0[18];
extern ObjRot20 D_01B05120;
extern ObjRot20 D_01B05150;
extern ObjRot20 D_01B05180;
extern ObjRot20 D_01B051B0;
extern ComponentTransformNode D_01B05210[12];
extern AnimationNode D_01B061D0[9];
extern u8 D_01B06AD0[];
extern ResourceNode D_01B0AB50[6];

extern s32 D_01B0ACC0;
extern u8 D_01B1EB50[];
extern AnimationPrograms *D_01B1EB7C;

extern void Ch_MotionSetHokan(struct Chr *, int);
extern void func_0014D3F0(int, int, int);
extern int MsGetWeaponHandle(int, int);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void func_00282060(void *, s32, s32);
extern void op_et_bindeff(struct Chr *);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern int func_002D02E8(struct Oef2Hdr *, u16, u16, int);
extern s32 func_002D0570(s32);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);

extern void func_01B0F810(void *);
extern void func_01B0F878(void *);
extern void func_01B0F960(void *);
extern void func_01B0FEF8(void *);
extern void func_01B119D8(void *);
extern void func_01B11A98(void *);
extern void func_01B11C78(void *);
extern void func_01B11CE0(void *);
extern void func_01B11F30(void *);
extern void func_01B121B0(void *);
extern void func_01B121D0(void *);
extern void func_01B12258(void *);
extern void func_01B12828(void *);
extern void func_01B12890(ColorAndScalarFade *);
extern void func_01B12918(void *);
extern void func_01B12B20(ColorTransitionMessage *);
extern void func_01B12B70(ColorTransitionMessage *);
extern void func_01B13648(void *);
extern void func_01B136B8(void *);
extern void func_01B13728(void *);
extern void func_01B137D0(void *);
extern void func_01B13808(void *);
extern void func_01B138B0(void *);
extern void func_01B13AA8(void *);
extern void func_01B13AE0(P5Args *);
extern void func_01B13B50(void *);
extern void func_01B13BF8(void *);
extern void func_01B13CA0(void *);
extern void func_01B13D80(P5Args *);
extern void func_01B13E28(void *);
extern void func_01B13FB0(CharacterNodeInit *);
extern void func_01B14050(void *);
extern void func_01B14158(void *);
extern void func_01B16D50(void *);
extern void func_01B16E80(LightFadeSetup *);
extern void func_01B16F60(LightFadeWithAlpha *);
extern void func_01B17A08(void *);
extern void func_01B17ED8(void *);
extern void func_01B18468(SceneTranslationInit *);
extern void func_01B18B00(void *);
extern void func_01B197B8(ComponentTransformInit *);
extern void func_01B19840(void *);
extern void func_01B1B070(TransformNodeInit *);
extern void func_01B1BEE8(ResourceCountdown *);
extern void func_01B1BF20(ResourceNodeInit *);
extern void func_01B1C6B0(void *);
extern void func_01B1C6E8(void *);
extern void func_01B1C790(AnimationNodeInit *);
extern void func_01B1C7E0(void *);
extern void func_01B1C8E8(void *);
extern void func_01B1D7E8(void *);

void ovl_09114_d258(ArgD258 *update)
{
    float mat00[16];
    float vec40[4];
    float vec50[4];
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
    void *mDC;
    void *mE0;
    void *mE4;
    void *mE8;
    void *mEC;
    void *mF0;
    /* DEBT(REG): Keep p4f70 in $16 for the assignment from &D_01B04DC0[9]. */
    register ObjVec20 *p4f70 __asm__("$16");
    ObjVec20 *p5090;
    /* DEBT(REG): Keep p50c0 in $18 for the assignment from p4f70 + 7. */
    register ObjVec20 *p50c0 __asm__("$18");
    /* DEBT(REG): Keep p50f0 in $19 for the assignment from p4f70 + 8. */
    register ObjVec20 *p50f0 __asm__("$19");
    ColorTransition *p4a30;
    AnimationNode *p62d0;
    ComponentTransformNode *p5f30;
    ObjD258 *s8;
    ComponentTransformNode *p5600;
    u8 *p44f0;
    P5Chr *p4af0;
    P5Chr *p4b90;
    SceneTranslation *p4c80;
    SceneTranslation *p4cd0;
    ObjRot20 *p5120;
    ObjRot20 *p51b0;
    ComponentTransformNode *p5210;
    ComponentTransformNode *p5360;

    if (D_01B00044 < 4) {
        return;
    }

    p4f70 = &D_01B04DC0[9];
    s8 = update->obj;
    p5090 = p4f70 + 6;
    p62d0 = &D_01B061D0[1];
    p50c0 = p4f70 + 7;
    p50f0 = p4f70 + 8;
    p5600 = &D_01B05210[3];
    p5f30 = p5600 + 7;
    p4a30 = &D_01B04A30;
    p44f0 = D_01B044F0;
    p4af0 = &D_01B04AF0;
    p4b90 = &D_01B04B90;
    p4c80 = &D_01B04C80;
    p4cd0 = &D_01B04CD0;
    p5120 = &D_01B05120;
    p51b0 = &D_01B051B0;
    p5210 = &D_01B05210[0];
    p5360 = &D_01B05210[1];
    /* DEBT(ORDER): Keep both effect and vector addresses live across the state dispatch. */
    __asm__("" : "+r"(p62d0), "+r"(p50f0));
    /* DEBT(ORDER): Keep p4a30 live across this point. */
    __asm__("" : "+r"(p4a30));
    /* DEBT(ORDER): Require p4f70, p5f30 at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(p4f70), "r"(p5f30));

retry:
    switch (s8->state) {
    case 0: {
        ResourceNode *effect = &D_01B0AB50[0];
        func_0014D3F0(7, 0, (int)op_oef2_a_get(D_01B00960, 5, 0));
        m60.translation.parent = &D_01B00F70;
        m60.translation.source = p5600;
        m60.translation.object = &D_01B04C80;
        func_01B18468(&m60.translation);
        D_01B04C80.translation[2] = 70.0f;
        D_01B04C80.translation[1] = -50.0f;
        m60.resource70.message.parent = &D_01B00F70;
        m60.resource70.message.source = D_01B00D30;
        m60.resource70.message.target = D_01B00CA0;
        m60.resource70.message.resource = D_01B00960;
        D_01B04C80.translation[0] = 0.0f;
        m60.resource70.message.object = effect;
        m60.resource70.message.index = 0;
        func_01B1BF20(&m60.resource70.message);
        m60.countdown.object = effect;
        m60.countdown.frames = 0;
        effect->flags |= 6;
        func_01B1BEE8(&m60.countdown);
        m60.p.p0 = &D_01B04970;
        m60.p.p4 = D_01B00FB0;
        func_01B16D50(&m60);
        s8->state = 10;
    }
    case 10: {
        LightFadeSetup *fade = &m60.light;
        D_01B04970.color[0] = 0.5f;
        D_01B04970.factors[3] = 0.5f;
        D_01B04970.factors[2] = 0.5f;
        D_01B04970.factors[1] = 0.5f;
        D_01B04970.factors[0] = 0.5f;
        D_01B04970.color[2] = 0.5f;
        D_01B04970.color[1] = 0.5f;
        fade->object = &D_01B04970;
        fade->rate = 0.02f;
        fade->mode = 0;
        func_01B16E80(fade);
        s8->state++;
        break;
    }

    case 11:
        s8->state = 12;
        break;

    case 12:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            AnimationNode *particle = &D_01B061D0[0];
            ObjVec20 *t23 = &D_01B04DC0[10];
            ObjVec20 *t20 = p4f70 - 9;
            ObjVec20 *t17 = p4f70 - 8;
            func_001CE050(D_01B00B90, 0xD9);
            m60.m70.p0 = p4f70;
            m60.m70.p4 = &D_01B00F70;
            func_01B17A08(&m60.m70.p0);
            p4f70->vector[3] = 1.0f;
            p4f70->vector[0] = D_01B04C80.translation[0];
            p4f70->vector[1] = p4c80->translation[1] + 5.0f;
            p4f70->vector[2] = D_01B04C80.translation[2] + 45.0f;
            m60.m70.p0 = p51b0;
            m60.m70.p4 = &D_01B00F70;
            func_01B18B00(&m60.m70.p0);
            p51b0->w24 = 0;
            p51b0->w20 = -0x1800;
            p51b0->w28 = 0;
            m60.m70.p0 = t23;
            m60.m70.p4 = &D_01B00F70;
            func_01B17A08(&m60.m70.p0);
            m60.component70.message.rotation = p51b0;
            m60.component70.message.scale = t23;
            m60.component70.message.object = &D_01B05210[4];
            m60.component70.message.parent = &D_01B00F70;
            m60.component70.message.position = p4f70;
            m60.component70.message.componentData = p5600;
            func_01B197B8(&m60.component70.message);
            m60.m70c.characterInit.parent = &D_01B00F70;
            m60.m70c.characterInit.object = p4b90;
            m60.m70c.characterInit.characterId = D_01B00B84;
            m60.m70c.characterInit.flags = 0;
            func_01B13FB0(&m60.m70c.characterInit);
            m60.m70.p4 = &D_01B05210[4];
            m60.m70.p0 = p4b90;
            func_01B138B0(&m60.m70.p0);
            m60.m70b.p0 = p4b90;
            m60.m70b.b4 = 0xFF;
            func_01B137D0(&m60.m70.p0);
            m60.m70.p4 = 0;
            m60.m70.p0 = &D_01B04B90;
            func_01B13728(&m60.m70.p0);
            m60.m70w1.p0 = p4b90;
            m60.m70w1.w4 = 0xB0;
            func_01B13B50(&m60.m70.p0);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = p4f70[1].vector;
            func_01B136B8(&m60.m70.p0);
            m60.p.p0 = t20;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p4 = t20->vector;
            m60.p.p0 = p4af0;
            func_01B13CA0(&m60);
            t20->vector[3] = 1.0f;
            vec40[0] = -0.5f;
            vec40[1] = 0.0f;
            t20->vector[1] -= 5.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            func_002DD0C0(mat00, p5600->matrix);
            func_002DD0B0(&mat00[12], D_01B00CC0);
            func_002DCE08(vec40, mat00, vec40);
            m60.p.p0 = t17;
            m60.p.p4 = &D_01B00F70;
            t20->vector[0] += vec40[0];
            t20->vector[2] += vec40[2];
            func_01B17A08(&m60);
            m60.component.object = p5210;
            t17->vector[2] = 1.0f;
            t17->vector[3] = 0.175f;
            m60.component.parent = &D_01B00F70;
            m60.component.componentData = D_01B00D30;
            m60.component.position = t20;
            m60.component.rotation = p5120;
            m60.component.scale = t17;
            t17->vector[0] = 1.0f;
            t17->vector[1] = 1.0f;
            func_01B197B8(&m60.component);
            m60.particle.object = particle;
            p5210->state = 1;
            m60.particle.parent = D_01B00FB0;
            m60.particle.transform = p5210;
            m60.particle.resource = D_01B1EB7C;
            m60.particle.data = D_01B1EB50;
            m60.particle.index = 0;
            func_01B1C790(&m60.particle);
            s8->stateFrames = 0;
            s8->state = 30;
        }
        break;

    case 30:
        if (s8->stateFrames >= 80) {
            ResourceNode *effect = &D_01B0AB50[1];
            ObjVec20 *t18 = &D_01B04DC0[3];
            m60.p.p0 = &D_01B04DC0[2];
            D_01B0ACC0 = 160;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            m60.p.p4 = D_01B04DC0[2].vector;
            m60.p.p0 = p4af0;
            func_01B13BF8(&m60);
            p4f70[-7].vector[3] = 1.0f;
            m60.p.p0 = t18;
            m60.p.p4 = &D_01B00F70;
            D_01B04DC0[2].vector[1] -= 3.0f;
            func_01B17A08(&m60);
            m60.component.object = p5360;
            t18->vector[0] = 1.0f;
            t18->vector[3] = 0.35f;
            m60.component.componentData = D_01B00D30;
            m60.component.position = &D_01B04DC0[2];
            m60.component.rotation = p5120;
            m60.component.scale = t18;
            t18->vector[2] = 1.0f;
            t18->vector[1] = 1.0f;
            m60.component.parent = &D_01B00F70;
            func_01B197B8(&m60.component);
            m60.particle.object = p62d0;
            p5360->state = 1;
            m60.particle.parent = D_01B00FB0;
            m60.particle.resource = D_01B1EB7C;
            m60.particle.data = D_01B1EB50;
            m60.particle.transform = p5360;
            m60.particle.index = 1;
            func_01B1C790(&m60.particle);
            m60.resource.parent = &D_01B00F70;
            m60.resource.source = p5360;
            m60.resource.target = D_01B00CA0;
            m60.resource.resource = D_01B00960;
            m60.resource.index = 1;
            m60.resource.object = effect;
            func_01B1BF20(&m60.resource);
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 31:
        if (s8->stateFrames >= 80) {
            func_001CE050(D_01B00B90, 0xDA);
            s8->state++;
        }
        break;

    case 32:
        if (s8->stateFrames >= 90) {
            Msg60 *command = &m60;
            command->p.p8 = D_01B04DC0;
            command->p.p4 = D_01B00FB0;
            command->p.pC = D_01B00D30;
            command->p.p0 = &D_01B042B0;
            func_01B121D0(command);
            D_01B042B0.channels.targetColor[0] = 128.0f;
            D_01B042B0.channels.targetColor[3] = 64.0f;
            D_01B042B0.channels.currentScalar = 1.0f;
            D_01B042B0.channels.targetScalar = 0.9f;
            command->colorFade.object = &D_01B042B0;
            command->colorFade.scalarRate = 0.05f;
            D_01B042B0.channels.currentColor[2] = 64.0f;
            D_01B042B0.channels.currentColor[1] = 64.0f;
            D_01B042B0.channels.currentColor[0] = 64.0f;
            D_01B042B0.channels.currentColor[3] = 0.0f;
            D_01B042B0.channels.targetColor[2] = 128.0f;
            D_01B042B0.channels.targetColor[1] = 128.0f;
            command->colorFade.mode = 0;
            command->colorFade.colorRate = 0.05f;
            func_01B12890(&command->colorFade);
            s8->state = 60;
        }
        break;

    case 60:
        if (s8->stateFrames >= 117) {
            Msg60 *command = &m60;
            command->p.p0 = p4a30;
            command->p.p4 = D_01B00FB0;
            func_01B12918(command);
            p4a30->current.r = 0.0f;
            p4a30->target.r = 255.0f;
            p4a30->target.a = 128.0f;
            command->color.transition = p4a30;
            command->color.step = 0.125f;
            command->color.repetitions = 1;
            p4a30->current.b = 0.0f;
            p4a30->current.g = 0.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.b = 255.0f;
            p4a30->target.g = 255.0f;
            func_01B12B20(&command->color);
            s8->stateFrames = 0;
            s8->state++;
        }
    case 61:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            func_001CE050(D_01B00B90, 0xDB);
            s8->state++;
        }
        break;

    case 62:
        if (s8->stateFrames >= 8) {
            Msg60 *command = &m60;
            p4a30->current.r = 255.0f;
            p4a30->target.a = 128.0f;
            command->color.transition = p4a30;
            command->color.step = 1.0f / 18.0f;
            D_01B0ACC0 = 180;
            p4a30->current.b = 255.0f;
            p4a30->current.g = 255.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.b = 0.0f;
            p4a30->target.g = 0.0f;
            p4a30->target.r = 0.0f;
            command->color.repetitions = 1;
            func_01B12B20(&command->color);
            m90 = &D_01B042B0;
            func_01B121B0(&m90);
            command->p.p0 = p50c0;
            command->p.p4 = &D_01B00F70;
            func_01B17A08(command);
            p50c0->vector[1] = 0.0f;
            p50c0->vector[2] = -5.0f;
            p50c0->vector[0] = 0.0f;
            p50c0->vector[3] = 1.0f;
            command->p.p0 = p50f0;
            command->p.p4 = &D_01B00F70;
            func_01B17A08(command);
            p50f0->vector[2] = 1.0f;
            p50f0->vector[3] = 0.05f;
            command->component.position = p50c0;
            command->component.componentData = p5600;
            command->component.rotation = D_01B00D00;
            command->component.scale = p50f0;
            p50f0->vector[0] = 1.0f;
            p50f0->vector[1] = 1.0f;
            command->component.object = &D_01B05210[11];
            command->component.parent = &D_01B00F70;
            func_01B197B8(&command->component);
            D_01B05210[11].state = 1;
            command->particle.object = &D_01B061D0[8];
            command->particle.transform = &D_01B05210[11];
            command->particle.resource = D_01B1EB7C;
            command->particle.index = 10;
            command->particle.parent = D_01B00FB0;
            command->particle.data = D_01B1EB50;
            func_01B1C790(&command->particle);
            command->pwp.p8 = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
            command->pwp.p4 = &D_01B00F70;
            command->pwp.wC = 14;
            command->pwp.p0 = D_01B04610;
            func_01B17ED8(command);
            m94 = &D_01B061D0[0];
            func_01B1C8E8(&m94);
            m98 = &D_01B061D0[0];
            func_01B1C7E0(&m98);
            p5210->position = D_01B04610;
            D_01B04DC0[1].vector[3] = 0.025f;
            command->particle.object = &D_01B061D0[0];
            command->particle.parent = D_01B00FB0;
            command->particle.transform = p5210;
            command->particle.resource = D_01B1EB7C;
            command->particle.data = D_01B1EB50;
            command->particle.index = 2;
            func_01B1C790(&command->particle);
            s8->stateFrames = 0;
            s8->state = 50;
        }
        break;

    case 50:
        if (s8->stateFrames >= 20) {
            D_01B0ACC0 = 410;
            s8->state++;
        }
        break;

    case 51:
        if (s8->stateFrames >= 30) {
            func_002D02E8(D_01B00960, 10, 11, 2);
            func_001CE050(D_01B00B90, 0xDC);
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 52:
        if (s8->stateFrames >= 33) {
            AnimationNode *particle = &D_01B061D0[2];
            ComponentTransformNode *transform = &D_01B05210[5];
            ObjVec20 *position = &D_01B04DC0[6];
            ObjVec20 *t19 = &p4f70[-5];
            ObjVec20 *t23 = &D_01B04DC0[11];
            AnimationNode *trailParticle = &D_01B061D0[3];
            func_002DD0B0(D_01B04DC0[0].vector, D_01B04630);
            m60.p.p0 = t19;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            t19->vector[0] = 1.0f;
            t19->vector[1] = 1.0f;
            t19->vector[2] = 1.0f;
            t19->vector[3] = 0.06f;
            m60.p.p0 = &D_01B05180;
            m60.p.p4 = &D_01B00F70;
            func_01B18B00(&m60);
            m60.component.object = &D_01B05210[2];
            D_01B05180.w20 = p5120->w20;
            D_01B05180.w24 = p5120->w24 + 0x8000;
            D_01B05180.w28 = p5120->w28;
            m60.component.scale = t19;
            m60.component.componentData = D_01B00D30;
            m60.component.parent = &D_01B00F70;
            m60.component.position = D_01B04DC0;
            m60.component.rotation = &D_01B05180;
            func_01B197B8(&m60.component);
            m60.particle.resource = D_01B1EB7C;
            m60.particle.index = 6;
            D_01B05210[2].state = 1;
            m60.particle.object = particle;
            m60.particle.parent = D_01B00FB0;
            m60.particle.transform = &D_01B05210[2];
            m60.particle.data = D_01B1EB50;
            func_01B1C790(&m60.particle);
            m60.p.p0 = t23;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            m60.component.object = &D_01B05210[6];
            t23->vector[3] = 0.06f;
            m60.component.componentData = D_01B00D30;
            m60.component.scale = t23;
            t23->vector[0] = 1.0f;
            t23->vector[1] = 1.0f;
            t23->vector[2] = 1.0f;
            m60.component.parent = &D_01B00F70;
            m60.component.position = D_01B04610;
            m60.component.rotation = D_01B00D00;
            func_01B197B8(&m60.component);
            m60.particle.object = &D_01B061D0[4];
            m60.particle.resource = D_01B1EB7C;
            m60.particle.transform = &D_01B05210[6];
            m60.particle.index = 3;
            D_01B05210[6].state = 1;
            m60.particle.data = D_01B1EB50;
            m60.particle.parent = D_01B00FB0;
            func_01B1C790(&m60.particle);
            m60.p.p8 = &D_01B04C80;
            m60.p.p0 = &D_01B04650;
            m60.p.p4 = &D_01B00F70;
            func_01B11F30(&m60);
            func_002DD0B0(D_01B04650.position, p5210->matrix[3]);
            p5210->position = &D_01B04650;
            D_01B04650.step = 0.35f;
            m60.w.p0 = p44f0;
            m60.w.w8 = 0xFF;
            m60.p.p4 = D_01B00FB0;
            func_01B0F810(&m60);
            m60.p.p0 = position;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            position->vector[0] = 0.0f;
            position->vector[2] = 5.0f;
            position->vector[1] = 0.0f;
            position->vector[3] = 1.0f;
            m60.p.p0 = &D_01B05150;
            m60.p.p4 = &D_01B00F70;
            func_01B18B00(&m60);
            D_01B05150.w20 = 0x4000;
            D_01B05150.w24 = 0;
            D_01B05150.w28 = 0;
            m60.p.p0 = &D_01B04DC0[7];
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            m60.component.componentData = p5360;
            D_01B04DC0[7].vector[3] = 1.08f;
            m60.component.position = position;
            m60.component.rotation = &D_01B05150;
            m60.component.scale = &D_01B04DC0[7];
            D_01B04DC0[7].vector[0] = 1.0f;
            D_01B04DC0[7].vector[1] = 1.0f;
            D_01B04DC0[7].vector[2] = 1.0f;
            m60.component.object = transform;
            m60.component.parent = &D_01B00F70;
            func_01B197B8(&m60.component);
            transform->state = 1;
            m60.particle.resource = D_01B1EB7C;
            m60.particle.transform = transform;
            m60.particle.data = D_01B1EB50;
            m60.particle.index = 7;
            m60.particle.object = trailParticle;
            m60.particle.parent = D_01B00FB0;
            func_01B1C790(&m60.particle);
            m60.w.p0 = trailParticle;
            trailParticle->pE0 = D_01B009C0;
            m60.w.w4 = 0x21;
            func_01B1C6B0(&m60);
            m60.joint.position = D_01B00CA0;
            m60.joint.rotation = D_01B00D00;
            m60.joint.scale = D_01B00CD0;
            m60.joint.object = &D_01B046B0[0].transform.node;
            m60.joint.parent = &D_01B00F70;
            func_01B1B070(&m60.joint);
            D_01B046B0[0].transform.character = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
            m60.p.p4 = &D_01B00F70;
            m60.p.p8 = &D_01B04650;
            D_01B046B0[0].transform.joint = 0;
            m60.p.p0 = D_01B04570;
            m60.p.pC = 0;
            func_01B11CE0(&m60);
            D_01B04570[0].values[0] = 30.0f;
            D_01B04570[0].values[1] = 1.0f;
            D_01B04570[0].values[2] = 2.0f;
            func_00282060(D_01B011D0, 2, 0x80);
            m60.p.p4 = D_01B00FB0;
            m60.p.p8 = D_01B04570;
            m60.p.pC = D_01B04610;
            m60.p.p10 = D_01B011D0;
            m60.p.p14 = D_01B00970;
            m60.p.p18 = &D_01B046B0[0];
            m60.p.p0 = D_01B04510;
            func_01B119D8(&m60);
            D_01B0ACC0 = 400;
            D_01B04510[0x34] |= 0x18;
            D_01B04510[0x54] |= 1;
            s8->state = 40;
        }
        break;

    case 40:
        if (func_002D0570(2) == 0 && D_01B04650.progress >= 1.0f) {
            JointAttachment *attachment = &D_01B046B0[1];
            PositionLink *t19 = &D_01B04570[1];
            m9C = &D_01B061D0[0];
            func_01B1C8E8(&m9C);
            mA0 = &D_01B061D0[0];
            func_01B1C7E0(&mA0);
            m60.joint.object = &attachment->transform.node;
            m60.joint.position = D_01B00CA0;
            m60.joint.rotation = D_01B00D00;
            m60.joint.scale = D_01B00CD0;
            m60.joint.parent = &D_01B00F70;
            func_01B1B070(&m60.joint);
            attachment->transform.joint = 0x72;
            attachment->transform.character = p4b90->chr;
            m60.translation.object = p4cd0;
            m60.translation.parent = &D_01B00F70;
            m60.translation.source = &attachment->transform.node;
            func_01B18468(&m60.translation);
            p4cd0->translation[1] = 5.0f;
            m60.translation.source = &D_01B046B0[0].transform.node;
            p4cd0->translation[0] = 0.5f;
            p4cd0->translation[2] = 0.0f;
            m60.translation.object = &D_01B04C30;
            m60.translation.parent = &D_01B00F70;
            func_01B18468(&m60.translation);
            D_01B04C30.translation[1] = 0.0f;
            D_01B04C30.translation[0] = 50.0f;
            D_01B04C30.translation[2] = 0.0f;
            m60.p.p4 = &D_01B00F70;
            m60.p.p8 = &D_01B04C30;
            m60.p.p0 = t19;
            m60.p.pC = D_01B04570;
            func_01B11CE0(&m60);
            t19->values[0] = 120.0f;
            t19->values[1] = 0.5f;
            t19->values[2] = 60.0f;
            ((ObjVec20 *)p5360->scale)->vector[3] = 0.126f;
            *(void **)(D_01B04510 + 0x4C) = t19;
            p5360->position = p4c80;
            p5360->rotation = p5120;
            D_01B04570[0].source = p4cd0;
            m60.b.b5 = D_01B00964;
            m60.b.p0 = p5360;
            func_01B19840(&m60);
            {
                AnimationNodeInit *message = &m60.particle;
                message->object = &D_01B061D0[1];
                message->parent = D_01B00FB0;
                message->transform = p5360;
                message->resource = D_01B1EB7C;
                message->data = D_01B1EB50;
                message->index = 4;
                func_01B1C790(message);
            }
            s8->state++;
        }
        break;

    case 41:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            func_001CE050(D_01B00B90, 0xDD);
            s8->stateFrames = 0;
            s8->state = 70;
        }
        break;

    case 70:
        if (s8->stateFrames >= 40) {
            ResourceNode *effect = &D_01B0AB50[2];
            D_01B0ACC0 = 700;
            op_et_bindeff(p4b90->chr);
            func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00960, 5, 0));
            {
                ResourceNodeInit *message = &m60.resource;
                message->parent = &D_01B00F70;
                message->source = D_01B00D30;
                message->target = &D_01B04C80;
                message->resource = D_01B00960;
                message->index = 2;
                message->object = effect;
                func_01B1BF20(message);
            }
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 71:
        if (s8->stateFrames >= 54) {
            m60.p.p4 = 0;
            m60.p.p0 = p4b90;
            func_01B13808(&m60);
            m60.w.p0 = p4b90;
            m60.w.w4 = 1;
            func_01B13728(&m60);
            m60.p.p0 = p5090;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            m60.component.parent = &D_01B00F70;
            p5090->vector[3] = 0.060000002f;
            m60.component.componentData = D_01B00D30;
            m60.component.position = p4cd0;
            m60.component.rotation = p5120;
            m60.component.scale = p5090;
            p5090->vector[0] = 1.0f;
            p5090->vector[1] = 1.0f;
            p5090->vector[2] = 1.0f;
            m60.component.object = p5f30;
            func_01B197B8(&m60.component);
            p5f30->state = 1;
            {
                AnimationNodeInit *message = &m60.particle;
                message->object = &D_01B061D0[7];
                message->parent = D_01B00FB0;
                message->transform = p5f30;
                message->resource = D_01B1EB7C;
                message->data = D_01B1EB50;
                message->index = 9;
                func_01B1C790(message);
            }
            s8->zStep = 1.0f;
            s8->yStep = 0.01f;
            s8->state++;
        }
        break;

    case 72:
        if (s8->stateFrames >= 112) {
            s8->state++;
        }
    case 73:
        s8->zStep *= 0.95f;
        p4f70->vector[2] -= s8->zStep;
        if (s8->stateFrames >= 116) {
            s8->stateFrames = 0;
            s8->state = 20;
        }
        break;

    case 20:
        m60.w.p0 = p4af0;
        m60.w.w4 = 0xDE;
        func_01B13B50(&m60);
        D_01B0ACC0 = 170;
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 21:
        if (s8->stateFrames >= 2) {
            m60.p.p0 = p62d0;
            m60.p.p4 = 0;
            func_01B1C6E8(&m60);
            m60.p.p4 = 0;
            m60.p.p0 = &D_01B061D0[3];
            func_01B1C6E8(&m60);
            s8->state++;
        }
        break;

    case 22:
        if (s8->stateFrames >= 89) {
            D_01B0ACC0 = 1000;
            s8->state = 100;
        }
        break;

    case 100:
        s8->stateFrames = 0;
        s8->state = 101;
        break;

    case 101:
        if (s8->stateFrames > 0) {
            D_01B00FF0.vector[2] = -50.0f;
            D_01B00FF0.vector[0] = 0.0f;
            D_01B00FF0.vector[1] = -50.0f;
            func_001CE050(D_01B00B90, 0xDF);
            m60.w.p0 = p62d0;
            m60.w.w4 = 1;
            func_01B1C6E8(&m60);
            m60.w.p0 = &D_01B061D0[3];
            m60.w.w4 = 1;
            func_01B1C6E8(&m60);
            func_001CE050((u8)D_01B00B84, 0xB1);
            s8->state++;
        }
        break;

    case 102:
        if (s8->stateFrames >= 12) {
            m60.h.p4 = D_01B00FB0;
            m60.h.p0 = D_01B06AD0;
            m60.h.p10 = (u8 *)&D_01B04C80 + 0x20;
            m60.h.p14 = p5600->matrix[2];
            m60.h.p8 = 0;
            m60.h.hC = 0;
            m60.h.hE = 0;
            func_01B0FEF8(&m60);
            *(void **)(D_01B06AD0 + 0x60) = op_oef2_a_get(D_01B00960, 9, 0);
            *(void **)(D_01B06AD0 + 0x64) = op_oef2_a_get(D_01B00960, 9, 0);
            p4a30->current.r = 180.0f;
            p4a30->target.r = 0.0f;
            p4a30->target.a = 128.0f;
            m60.color.transition = p4a30;
            m60.color.step = 1.0f / 30.0f;
            m60.color.repetitions = 1;
            p4a30->current.b = 180.0f;
            p4a30->current.g = 180.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.b = 0.0f;
            p4a30->target.g = 0.0f;
            func_01B12B70(&m60.color);
            {
                ResourceNodeInit *message = &m60.resource;
                message->parent = &D_01B00F70;
                message->source = D_01B00D30;
                message->target = &D_01B04C80;
                message->resource = D_01B00960;
                message->index = 3;
                message->object = &D_01B0AB50[3];
                func_01B1BF20(message);
            }
            m60.countdown.object = &D_01B0AB50[3];
            m60.countdown.frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 103:
        if (s8->stateFrames >= 12) {
            s8->zStep = 2.0f;
            s8->yStep = -0.5f;
            s8->state = 104;
            s8->stateFrames = 0;
        }
        break;

    case 104:
        p4f70->vector[1] += s8->yStep;
        p4f70->vector[2] -= s8->zStep;
        if (s8->stateFrames >= 30) {
            s8->state = 90;
            goto retry;
        }
        break;

    case 80:
        m60.p.p4 = p4f70->vector;
        m60.p.p0 = p4af0;
        func_01B13E28(&m60);
        D_01B0ACC0 = 800;
        p51b0->w20 = 0;
        s8->stateFrames = 0;
        p4f70->vector[1] -= 60.0f;
        p4f70->vector[2] += 160.0f;
        s8->state++;
        break;

    case 81:
        p4f70->vector[2] -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            s8->state = 90;
        }
        break;

    case 90:
        D_01B0ACC0 = 900;
        func_0014D3F0(7, 2, (int)op_oef2_a_get(D_01B00960, 5, 0));
        s8->state++;
        break;

    case 91:
        mA4 = p62d0;
        func_01B1C8E8(&mA4);
        mA8 = p62d0;
        func_01B1C7E0(&mA8);
        mAC = &D_01B061D0[7];
        func_01B1C8E8(&mAC);
        mB0 = &D_01B061D0[7];
        func_01B1C7E0(&mB0);
        mB4 = &D_01B061D0[4];
        func_01B1C8E8(&mB4);
        mB8 = &D_01B061D0[4];
        func_01B1C7E0(&mB8);
        mBC = D_01B04510;
        func_01B11C78(&mBC);
        mC0 = D_01B04510;
        func_01B11A98(&mC0);
        D_01B00FF0.vector[2] = 30.0f;
        D_01B00FF0.vector[0] = 0.0f;
        D_01B00FF0.vector[1] = 0.0f;
        func_001CE050(D_01B00B90, 0xDF);
        Ch_MotionSetHokan(p4af0->chr, 0);
        mC4 = p4af0;
        func_01B13648(&mC4);
        p4f70->vector[3] = 1.0f;
        p4f70->vector[0] = -10.0f;
        p4f70->vector[2] = -60.0f;
        p51b0->w20 = 0;
        p4f70->vector[1] = 0.0f;
        func_001CE050(D_01B00B84, 0xB3);
        Ch_MotionSetHokan(p4b90->chr, 0);
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 92:
        if (s8->stateFrames >= 32) {
            s32 i;
            s32 *b78 = D_01B00B78;
            AnimationNode *particleCursor = &D_01B061D0[5];
            ComponentTransformNode *p5c90 = &D_01B05210[8];
            ObjVec20 *p4f40 = &D_01B04DC0[8];
            ObjVec20 *position = &p4f70[3];
            m60.p.p0 = p4f40;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            p4f40->vector[2] = 1.0f;
            p4f40->vector[3] = 0.05f;
            p4f40->vector[1] = 1.0f;
            p4f40->vector[0] = 1.0f;
            for (i = 0; i < 2; i++, b78++, position++, particleCursor++, p5c90++) {
                m60.p.p0 = position;
                m60.p.p4 = &D_01B00F70;
                func_01B17A08(&m60);
                m60.wp.p8 = position->vector;
                m60.wp.w4 = *b78;
                m60.wp.p0 = p4b90;
                func_01B13AA8(&m60);
                position->vector[3] = 1.0f;
                m60.component.object = p5c90;
                m60.component.position = position;
                m60.component.parent = &D_01B00F70;
                m60.component.componentData = D_01B00D30;
                m60.component.rotation = D_01B00D00;
                m60.component.scale = p4f40;
                func_01B197B8(&m60.component);
                p5c90->state = 1;
                m60.particle.object = particleCursor;
                m60.particle.transform = p5c90;
                m60.particle.resource = D_01B1EB7C;
                m60.particle.parent = D_01B00FB0;
                m60.particle.data = D_01B1EB50;
                m60.particle.index = 5;
                func_01B1C790(&m60.particle);
            }
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 93:
        if (s8->stateFrames >= 53) {
            Msg60 *command = &m60;
            {
                ResourceNodeInit *message = &command->resource;
                message->object = &D_01B0AB50[5];
                message->parent = &D_01B00F70;
                message->source = p5210;
                message->target = D_01B00CA0;
                message->resource = D_01B00960;
                message->index = 5;
                func_01B1BF20(message);
            }
            command->countdown.object = &D_01B0AB50[5];
            command->countdown.frames = 0;
            func_01B1BEE8(&command->countdown);
            s8->state++;
        }
        break;

    case 94:
        if (s8->stateFrames >= 60) {
            ResourceNode *effect = &D_01B0AB50[4];
            AnimationNodeInit *message = &m60.particle;
            D_01B04CD0.translation[1] = 2.5f;
            D_01B04DC0[1].vector[3] = 0.122499995f;
            D_01B04DC0[1].vector[2] = 1.0f;
            message->object = &D_01B061D0[0];
            message->parent = D_01B00FB0;
            message->resource = D_01B1EB7C;
            message->data = D_01B1EB50;
            message->index = 8;
            p5210->position = p4cd0;
            D_01B04DC0[1].vector[0] = 1.0f;
            D_01B04DC0[1].vector[1] = 1.0f;
            message->transform = p5210;
            func_01B1C790(message);
            {
                ResourceNodeInit *message = &m60.resource;
                message->parent = &D_01B00F70;
                message->source = p5210;
                message->target = D_01B00CA0;
                message->resource = D_01B00960;
                message->index = 4;
                message->object = effect;
                func_01B1BF20(message);
            }
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 95:
        if (s8->stateFrames >= 100) {
            m60.lightAlpha.fade.object = &D_01B04970;
            m60.lightAlpha.fade.rate = 0.05f;
            m60.lightAlpha.alpha = 1.0f;
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            m60.lightAlpha.fade.mode = 0;
            func_01B16F60(&m60.lightAlpha);
            s8->state++;
        }
        break;

    case 96:
        if (s8->stateFrames >= 125) {
            s8->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        s8->stateFrames = 0;
        s8->state = 10001;
    case 10001:
        D_01B0ACC0 = 10000;
        s8->state++;
        break;

    case 10002: {
        /* The two character commands read the battle position and then restore it. */
        float *position = vec40;
        mC8 = &D_01B061D0[0];
        func_01B1C8E8(&mC8);
        mCC = &D_01B061D0[0];
        func_01B1C7E0(&mCC);
        mD0 = p44f0;
        func_01B0F960(&mD0);
        mD4 = p44f0;
        func_01B0F878(&mD4);
        mD8 = &D_01B042B0;
        func_01B12828(&mD8);
        mDC = &D_01B042B0;
        func_01B12258(&mDC);
        {
            P5Args *message = &m60.character;
            message->c = p4af0;
            message->a[0].fp = position;
            func_01B13D80(message);
        }
        {
            P5Args *message = &m60.character;
            message->c = p4af0;
            message->a[0].fp = position;
            func_01B13AE0(message);
        }
        mE0 = p4af0;
        func_01B14158(&mE0);
        mE4 = p4af0;
        func_01B14050(&mE4);
        m60.character.c = p4b90;
        m60.character.a[0].fp = position;
        func_01B13D80(&m60.character);
        m60.character.a[0].fp = position;
        m60.character.c = p4b90;
        func_01B13AE0(&m60.character);
        p4b90->i6C = 0;
        mE8 = p4b90;
        func_01B14158(&mE8);
        mEC = p4b90;
        func_01B14050(&mEC);
        mF0 = update->node;
        func_01B1D7E8(&mF0);
        s8->state = 20000;
        break;
    }
    }

    s8->stateFrames = (s32)((u32)s8->stateFrames + 1U);
    s8->totalFrames++;
}
