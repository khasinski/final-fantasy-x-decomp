#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../blur_node.h"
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
    SceneCharacterTransform transform;
    u8 pad158[8];
} JointAttachment;

typedef struct {
        u8 pad00[0x10];
        ComponentTransformInit message;
} Msg_component70;
typedef struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
} Msg_p;
typedef struct {
        void *p0;
        void *p4;
        void *p8;
        s32 wC;
        void *p10;
        s32 w14;
} Msg_pwp;
typedef struct {
        void *p0;
        s32 w4;
        s32 w8;
} Msg_w;
typedef struct {
        void *p0;
        s32 w4;
        void *p8;
} Msg_wp;
typedef struct {
        void *p0;
        u8 b4;
        u8 b5;
} Msg_b;
typedef struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
} Msg_m70;
typedef struct {
        u8 pad00[0x10];
        ResourceNodeInit message;
} Msg_resource70;
typedef struct {
        u8 pad00[0x10];
        CharacterNodeInit characterInit;
} Msg_m70c;
typedef struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
} Msg_m70w1;
typedef struct {
        u8 pad00[0x10];
        void *p0;
        u8 b4;
} Msg_m70b;

typedef union {
    TransformNodeInit joint;
    SceneTranslationInit translation;
    ComponentTransformInit component;
    struct {
        u8 pad00[0x10];
        ComponentTransformInit message;
    } component70;
    P5Args character;
    CharacterNodeInit characterInit;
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
    DirectionalSpriteEmitterInit emitter;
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
    LightFadeWithThreshold lightThreshold;
    LightFadeSetup light;
    ModelLightInit lightInit;
    ColorAndScalarFade colorFade;
    BlurNodeInit blur;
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
extern ComponentTransformNode D_01B00D30;
extern P6Node D_01B00F70;
extern P6Node D_01B00FB0;
extern P6Node30 D_01B00FF0;
extern u8 D_01B011D0[];
extern BlurNode D_01B042B0;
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
extern SceneTranslation D_01B04C80[4];
extern P6Node30 D_01B04DC0[18];
extern P6RotNode30 D_01B05120;
extern P6RotNode30 D_01B05150;
extern P6RotNode30 D_01B05180;
extern P6RotNode30 D_01B051B0;
extern ComponentTransformNode D_01B05210[12];
extern AnimationNode D_01B065D0;
extern AnimationNode D_01B069D0;
extern ComponentTransformNode D_01B06080;
extern ComponentTransformNode D_01B058A0;
extern ComponentTransformNode D_01B059F0;
extern AnimationNode D_01B061D0[9];
extern DirectionalSpriteEmitter D_01B06AD0;
extern ResourceNode D_01B0AB50[6];

extern SceneControllerState D_01B0ACA8; /* Updated by func_01B0B778. */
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
extern void func_01B0FEF8(DirectionalSpriteEmitterInit *);
extern void func_01B119D8(void *);
extern void func_01B11A98(void *);
extern void func_01B11C78(void *);
extern void func_01B11CE0(void *);
extern void func_01B11F30(void *);
extern void func_01B121B0(void *);
extern void func_01B121D0(BlurNodeInit *);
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
extern void func_01B16D50(ModelLightInit *);
extern void func_01B16E80(LightFadeSetup *);
extern void func_01B16F60(LightFadeWithThreshold *);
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

#define p5210 (&D_01B05210[0])
#define p4c80 (&D_01B04C80[0])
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
    /* DEBT(REG): Keep the vector base in s0 for the adjacent node offsets. */
    register P6Node30 *p4f70 __asm__("$16");
    /* DEBT(REG): Carry the sixth node after the base in s7 through dispatch. */
    register P6Node30 *p5090 __asm__("$23");
    /* DEBT(REG): Keep the seventh node after the base in s2 across calls. */
    register P6Node30 *p50c0 __asm__("$18");
    /* DEBT(REG): Keep the eighth node after the base in s3 across calls. */
    register P6Node30 *p50f0 __asm__("$19");
    /* DEBT(REG): Carry the color transition in s4 across dispatch. */
    register ColorTransition *p4a30 __asm__("$20");
    /* DEBT(REG): Retain the animation node in s5 for the release calls. */
    register AnimationNode *p62d0 __asm__("$21");
    /* DEBT(REG): Keep the transform in s6 through the state 71 setup. */
    register ComponentTransformNode *p5f30 __asm__("$22");
    ObjD258 *s8;
    ComponentTransformNode *p5600;
    u8 *p44f0;
    P5Chr *p4af0;
    P5Chr *p4b90;
    SceneTranslation *p4cd0;
    P6RotNode30 *p5120;
    P6RotNode30 *p51b0;
    ComponentTransformNode *p5360;

    if (D_01B00044 < 4) {
        return;
    }

    p4a30 = &D_01B04A30;
    p4f70 = &D_01B04DC0[9];
    s8 = update->obj;
    p5090 = p4f70 + 6;
    p62d0 = &D_01B061D0[1];
    p50c0 = p4f70 + 7;
    p50f0 = p4f70 + 8;
    p5600 = &D_01B05210[3];
    p5f30 = p5600 + 7;
    p44f0 = D_01B044F0;
    p4af0 = &D_01B04AF0;
    p4b90 = &D_01B04B90;
    p4cd0 = &D_01B04C80[1];
    p5120 = &D_01B05120;
    p51b0 = &D_01B051B0;
    p5360 = &D_01B05210[1];
    /* DEBT(ORDER): Keep p4a30 live across this point. */
    __asm__("" : "+r"(p4a30));

retry:
    switch (s8->state) {
    case 0: {
        Msg60 *m;
        SceneTranslation *t;
        ResourceNode *e;
        func_0014D3F0(7, 0, (int)op_oef2_a_get(D_01B00960, 5, 0));
        m = &m60;
        ((SceneTranslationInit *)m)->parent = &D_01B00F70;
        ((SceneTranslationInit *)&m60)->source = p5600;
        ((SceneTranslationInit *)&m60)->object = t = &D_01B04C80[0];
        func_01B18468(&m->translation);
        t->translation[1] = -50.0f;
        t->translation[2] = 70.0f;
        {
            ResourceNodeInit *r = &((Msg_resource70 *)&m60)->message;
            ((Msg_resource70 *)&m60)->message.object = e = &D_01B0AB50[0];
            r->parent = &D_01B00F70;
            r->source = &D_01B00D30;
            r->target = D_01B00CA0;
            ((Msg_resource70 *)&m60)->message.resource = D_01B00960;
            t->translation[0] = 0.0f;
            ((Msg_resource70 *)&m60)->message.index = 0;
            func_01B1BF20(r);
        }
        ((ResourceCountdown *)&m60)->object = e;
        ((ResourceCountdown *)&m60)->frames = 0;
        e->flags |= 6;
        func_01B1BEE8(&m->countdown);
        ((ModelLightInit *)&m60)->object = &D_01B04970;
        ((ModelLightInit *)m)->parent = &D_01B00FB0;
        func_01B16D50(&m->lightInit);
        s8->state = 10;
    }
    case 10: {
        Msg60 *m = &m60;
        D_01B04970.color[0] = 0.5f;
        D_01B04970.factors[3] = 0.5f;
        D_01B04970.factors[2] = 0.5f;
        D_01B04970.factors[1] = 0.5f;
        D_01B04970.factors[0] = 0.5f;
        D_01B04970.color[2] = 0.5f;
        D_01B04970.color[1] = 0.5f;
        ((LightFadeSetup *)&m60)->object = &D_01B04970;
        ((LightFadeSetup *)m)->rate = 0.02f;
        ((LightFadeSetup *)&m60)->mode = 0;
        func_01B16E80(&m->light);
        s8->state++;
        break;
    }

    case 11:
        s8->state = 12;
        break;

    case 12:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            P6Node30 *pos = &D_01B04DC0[9];
            Msg60 *m;
            P6Node *f70;
            ComponentTransformNode *xf4;
            SceneTranslation *c80;
            /* DEBT(REG): The original rematerializes the rotation into s3; here it shares
             * the function-wide high half and would otherwise take a later register. */
            register P6RotNode30 *rot __asm__("$19");
            P6Node30 *t23;
            P6Node30 *t20;
            P6Node30 *t17;
            AnimationNode *particle;
            ComponentTransformNode *xf;
            func_001CE050(D_01B00B90, 0xD9);
            f70 = &D_01B00F70;
            m = (Msg60 *)&((Msg_m70 *)&m60)->p0;
            ((Msg_m70 *)&m60)->p0 = pos;
            xf4 = &D_01B05210[4];
            c80 = &D_01B04C80[0];
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            rot = &D_01B051B0;
            pos->v.w = 1.0f;
            t23 = pos + 1;
            pos->v.y = c80->translation[1] + 5.0f;
            t20 = pos - 9;
            pos->v.z = c80->translation[2] + 45.0f;
            pos->v.x = c80->translation[0];
            t17 = pos - 8;
            ((Msg_m70 *)&m60)->p0 = rot;
            ((Msg_p *)m)->p4 = f70;
            func_01B18B00(m);
            rot->v.y = 0;
            rot->v.x = -0x1800;
            rot->v.z = 0;
            ((Msg_m70 *)&m60)->p0 = t23;
            m->p.p4 = f70;
            func_01B17A08(m);
            ((Msg_component70 *)&m60)->message.rotation = rot;
            ((Msg_component70 *)&m60)->message.scale = t23;
            ((Msg_component70 *)&m60)->message.componentData = p5600;
            ((Msg_component70 *)&m60)->message.object = xf4;
            ((ComponentTransformInit *)m)->parent = f70;
            ((Msg_component70 *)&m60)->message.position = pos;
            func_01B197B8(&m->component);
            ((CharacterNodeInit *)m)->parent = f70;
            ((Msg_m70c *)&m60)->characterInit.object = p4b90;
            ((Msg_m70c *)&m60)->characterInit.characterId = D_01B00B84;
            ((Msg_m70c *)&m60)->characterInit.flags = 0;
            func_01B13FB0(&m->characterInit);
            ((Msg_m70 *)&m60)->p0 = p4b90;
            ((Msg_m70 *)&m60)->p4 = xf4;
            func_01B138B0(m);
            ((Msg_m70b *)&m60)->p0 = p4b90;
            ((Msg_m70b *)&m60)->b4 = 0xFF;
            func_01B137D0(m);
            ((Msg_m70 *)&m60)->p0 = p4b90;
            ((Msg_m70 *)&m60)->p4 = 0;
            func_01B13728(m);
            ((Msg_m70w1 *)&m60)->p0 = p4b90;
            ((Msg_w *)m)->w4 = 0xB0;
            func_01B13B50(m);
            ((Msg_m70 *)&m60)->p0 = p4b90;
            ((Msg_m70 *)&m60)->p4 = &pos[1].v;
            func_01B136B8(m);
            m = &m60;
            ((Msg_p *)&m60)->p0 = t20;
            particle = &D_01B061D0[0];
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            ((Msg_p *)&m60)->p4 = &t20->v;
            ((Msg_p *)&m60)->p0 = p4af0;
            func_01B13CA0(m);
            t20->v.w = 1.0f;
            vec40[0] = -0.5f;
            vec40[1] = 0.0f;
            t20->v.y -= 5.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            func_002DD0C0(mat00, p5600->matrix);
            func_002DD0B0(&mat00[12], D_01B00CC0);
            func_002DCE08(vec40, mat00, vec40);
            ((Msg_p *)&m60)->p0 = t17;
            ((Msg_p *)m)->p4 = f70;
            t20->v.x += vec40[0];
            t20->v.z += vec40[2];
            func_01B17A08(m);
            xf = &D_01B05210[0];
            m60.component.object = xf;
            t17->v.z = 1.0f;
            t17->v.w = 0.175f;
            m->component.parent = f70;
            ((ComponentTransformInit *)m)->componentData = &D_01B00D30;
            ((ComponentTransformInit *)&m60)->position = t20;
            ((ComponentTransformInit *)&m60)->rotation = p5120;
            t17->v.x = 1.0f;
            ((ComponentTransformInit *)&m60)->scale = t17;
            t17->v.y = 1.0f;
            func_01B197B8(&m->component);
            ((AnimationNodeInit *)&m60)->object = particle;
            xf->state = 1;
            ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->transform = xf;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            ((AnimationNodeInit *)m)->data = D_01B1EB50;
            ((AnimationNodeInit *)&m60)->index = 0;
            func_01B1C790(&m->particle);
            s8->stateFrames = 0;
            s8->state = 30;
        }
        break;

    case 30:
        if (s8->stateFrames >= 80) {
            Msg60 *m = &m60;
            P6Node30 *pos = &D_01B04DC0[2];
            ComponentTransformNode *xf = &D_01B05210[1];
            AnimationNode *particle = &D_01B061D0[1];
            P6Node30 *scale;
            ResourceNode *effect;
            ((Msg_p *)&m60)->p0 = pos;
            D_01B0ACA8.state = 160;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            func_01B17A08(m);
            ((Msg_p *)&m60)->p4 = &pos->v;
            ((Msg_p *)&m60)->p0 = p4af0;
            func_01B13BF8(m);
            scale = pos + 1;
            pos->v.w = 1.0f;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            ((Msg_p *)&m60)->p0 = scale;
            pos->v.y -= 3.0f;
            func_01B17A08(m);
            m60.component.object = xf;
            scale->v.x = 1.0f;
            scale->v.w = 0.35f;
            ((ComponentTransformInit *)&m60)->position = pos;
            ((ComponentTransformInit *)&m60)->rotation = p5120;
            ((ComponentTransformInit *)&m60)->scale = scale;
            m->component.componentData = &D_01B00D30;
            scale->v.z = 1.0f;
            scale->v.y = 1.0f;
            m->component.parent = &D_01B00F70;
            func_01B197B8(&m->component);
            effect = &D_01B0AB50[1];
            ((AnimationNodeInit *)&m60)->object = particle;
            xf->state = 1;
            ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            ((AnimationNodeInit *)m)->data = D_01B1EB50;
            ((AnimationNodeInit *)&m60)->transform = xf;
            ((AnimationNodeInit *)m)->index = 1;
            func_01B1C790(&m->particle);
            ((ResourceNodeInit *)&m60)->source = xf;
            ((ResourceNodeInit *)m)->target = D_01B00CA0;
            ((ResourceNodeInit *)m)->parent = &D_01B00F70;
            ((ResourceNodeInit *)&m60)->resource = D_01B00960;
            ((ResourceNodeInit *)m)->index = 1;
            ((ResourceNodeInit *)&m60)->object = effect;
            func_01B1BF20(&m->resource);
            ((ResourceCountdown *)&m60)->object = effect;
            ((ResourceCountdown *)&m60)->frames = 0;
            func_01B1BEE8(&m->countdown);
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
            command->blur.position = D_01B04DC0;
            command->blur.parent = &D_01B00FB0;
            command->blur.transform = &D_01B00D30;
            command->blur.object = &D_01B042B0;
            func_01B121D0(&command->blur);
            D_01B042B0.fade.targetColor[0] = 128.0f;
            D_01B042B0.fade.targetColor[3] = 64.0f;
            D_01B042B0.fade.currentScalar = 1.0f;
            D_01B042B0.fade.targetScalar = 0.9f;
            command->colorFade.object = &D_01B042B0;
            command->colorFade.scalarRate = 0.05f;
            D_01B042B0.fade.currentColor[2] = 64.0f;
            D_01B042B0.fade.currentColor[1] = 64.0f;
            D_01B042B0.fade.currentColor[0] = 64.0f;
            D_01B042B0.fade.currentColor[3] = 0.0f;
            D_01B042B0.fade.targetColor[2] = 128.0f;
            D_01B042B0.fade.targetColor[1] = 128.0f;
            command->colorFade.mode = 0;
            command->colorFade.colorRate = 0.05f;
            func_01B12890(&command->colorFade);
            s8->state = 60;
        }
        break;

    case 60:
        if (s8->stateFrames >= 117) {
            Msg60 *command = &m60;
            ((Msg_p *)command)->p0 = p4a30;
            ((Msg_p *)command)->p4 = &D_01B00FB0;
            func_01B12918(command);
            p4a30->current.r = 0.0f;
            command->color.repetitions = 1;
            p4a30->target.r = 255.0f;
            p4a30->target.a = 128.0f;
            command->color.transition = p4a30;
            ((ColorTransitionMessage *)command)->step = 0.125f;
            p4a30->current.g = 0.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.g = 255.0f;
            p4a30->target.b = 255.0f;
            p4a30->current.b = 0.0f;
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
            Msg60 *m = &m60;
            p4a30->current.r = 255.0f;
            p4a30->target.a = 128.0f;
            ((ColorTransitionMessage *)&m60)->transition = p4a30;
            m->color.step = 1.0f / 18.0f;
            D_01B0ACA8.state = 180;
            p4a30->current.b = 255.0f;
            p4a30->current.g = 255.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.b = 0.0f;
            p4a30->target.g = 0.0f;
            p4a30->target.r = 0.0f;
            ((ColorTransitionMessage *)m)->repetitions = 1;
            func_01B12B20(&m->color);
            m90 = &D_01B042B0;
            func_01B121B0(&m90);
            ((Msg_p *)&m60)->p0 = p50c0;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            func_01B17A08(m);
            p50c0->v.z = -5.0f;
            p50c0->v.x = 0.0f;
            p50c0->v.w = 1.0f;
            p50c0->v.y = 0.0f;
            ((Msg_p *)&m60)->p0 = p50f0;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            func_01B17A08(m);
            p50f0->v.z = 1.0f;
            p50f0->v.w = 0.05f;
            m60.component.position = p50c0;
            m60.component.componentData = p5600;
            m->component.rotation = D_01B00D00;
            m60.component.scale = p50f0;
            p50f0->v.y = 1.0f;
            p50f0->v.x = 1.0f;
            m60.component.object = &D_01B06080;
            m->component.parent = &D_01B00F70;
            func_01B197B8(&m->component);
            D_01B06080.state = 1;
            m60.particle.object = &D_01B069D0;
            ((AnimationNodeInit *)&m60)->transform = &D_01B06080;
            m60.particle.resource = D_01B1EB7C;
            m->particle.index = 10;
            m->particle.parent = &D_01B00FB0;
            m->particle.data = D_01B1EB50;
            func_01B1C790(&m->particle);
            {
                AnimationNode *particle = &D_01B061D0[0];
                ComponentTransformNode *transform = p5210;
                P6Node30 *target = (P6Node30 *)D_01B04610;
                P6Node30 *scale = &D_01B04DC0[1];
                ((Msg_pwp *)&m60)->p8 = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                ((Msg_pwp *)m)->p4 = &D_01B00F70;
                ((Msg_pwp *)m)->wC = 14;
                ((Msg_pwp *)&m60)->p0 = target;
                func_01B17ED8(m);
                m94 = particle;
                func_01B1C8E8(&m94);
                m98 = particle;
                func_01B1C7E0(&m98);
                transform->position = target;
                scale->v.w = 0.025f;
                ((AnimationNodeInit *)&m60)->object = particle;
                ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
                ((AnimationNodeInit *)&m60)->transform = transform;
                ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
                ((AnimationNodeInit *)m)->data = D_01B1EB50;
                ((AnimationNodeInit *)m)->index = 2;
                func_01B1C790(&m->particle);
            }
            s8->stateFrames = 0;
            s8->state = 50;
        }
        break;

    case 50:
        if (s8->stateFrames >= 20) {
            D_01B0ACA8.state = 410;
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
            Msg60 *m;
            u8 *pos4610 = D_01B04610;
            P6Node30 *base = &D_01B04DC0[0];
            /* DEBT(REG): Hold the first transform in s4 across the node setup calls. */
            register ComponentTransformNode *xf __asm__("$20") = &D_01B05210[2];
            /* DEBT(REG): The original gives the rotation s1 and the first scale s3; local
             * allocation here ranks the short-lived scale above the rotation. */
            register P6RotNode30 *rot __asm__("$17") = &D_01B05180;
            AnimationNode *particle = &D_01B061D0[2];
            /* DEBT(REG): Keep the common parent in s6 while building the three transforms. */
            register P6Node *f70 __asm__("$22");
            /* DEBT(REG): Keep the first scale in s3 until its transform is attached. */
            register P6Node30 *scale __asm__("$19");
            P6Node30 *scale2;
            ComponentTransformNode *d30;
            AnimationNode *trail;
            u8 *eb50;
            ComponentTransformNode *xf6 = &D_01B059F0;
            PositionTransition *p4650;
            P6Node30 *position = &D_01B04DC0[6];
            P6RotNode30 *rot2 = &D_01B05150;
            P6Node30 *scale3 = &D_01B04DC0[7];
            ComponentTransformNode *transform = &D_01B058A0;
            m = &m60;
            func_002DD0B0(&base->v, pos4610 + 0x20);
            scale = base + 4;
            f70 = &D_01B00F70;
            ((Msg_p *)&m60)->p0 = scale;
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            scale2 = base + 11;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.06f;
            ((Msg_p *)m)->p4 = f70;
            ((Msg_p *)&m60)->p0 = rot;
            scale->v.x = 1.0f;
            func_01B18B00(m);
            m60.component.object = xf;
            rot->v.y = (s32)((u32)p5120->v.y + 0x8000u);
            rot->v.z = p5120->v.z;
            rot->v.x = p5120->v.x;
            d30 = &D_01B00D30;
            ((ComponentTransformInit *)&m60)->scale = scale;
            ((ComponentTransformInit *)m)->componentData = d30;
            trail = particle + 1;
            ((ComponentTransformInit *)m)->parent = f70;
            ((ComponentTransformInit *)&m60)->position = base;
            ((ComponentTransformInit *)&m60)->rotation = rot;
            func_01B197B8(&m->component);
            eb50 = D_01B1EB50;
            m60.particle.resource = D_01B1EB7C;
            ((AnimationNodeInit *)m)->index = 6;
            xf->state = 1;
            ((AnimationNodeInit *)&m60)->object = particle;
            ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
            m60.particle.transform = xf;
            ((AnimationNodeInit *)m)->data = eb50;
            func_01B1C790(&m->particle);
            ((Msg_p *)&m60)->p0 = scale2;
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            ((ComponentTransformInit *)&m60)->object = xf6;
            scale2->v.w = 0.06f;
            ((ComponentTransformInit *)m)->componentData = d30;
            ((ComponentTransformInit *)&m60)->scale = scale2;
            scale2->v.x = 1.0f;
            scale2->v.y = 1.0f;
            scale2->v.z = 1.0f;
            ((ComponentTransformInit *)m)->parent = f70;
            ((ComponentTransformInit *)&m60)->position = pos4610;
            ((ComponentTransformInit *)m)->rotation = D_01B00D00;
            func_01B197B8(&m->component);
            m60.particle.object = &D_01B065D0;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            m60.particle.transform = xf6;
            m->particle.index = 3;
            xf6->state = 1;
            m->particle.data = eb50;
            m->particle.parent = &D_01B00FB0;
            func_01B1C790(&m->particle);
            ((Msg_p *)&m60)->p8 = &D_01B04C80[0];
            p4650 = &D_01B04650;
            ((Msg_p *)&m60)->p0 = p4650;
            ((Msg_p *)m)->p4 = f70;
            func_01B11F30(m);
            func_002DD0B0(p4650->position, p5210->matrix[3]);
            p5210->position = p4650;
            p4650->step = 0.35f;
            ((Msg_w *)&m60)->p0 = p44f0;
            m->w.w8 = 0xFF;
            ((Msg_p *)m)->p4 = &D_01B00FB0;
            func_01B0F810(m);
            ((Msg_p *)&m60)->p0 = position;
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            position->v.x = 0.0f;
            position->v.z = 5.0f;
            position->v.y = 0.0f;
            position->v.w = 1.0f;
            ((Msg_p *)&m60)->p0 = rot2;
            ((Msg_p *)m)->p4 = f70;
            func_01B18B00(m);
            rot2->v.x = 0x4000;
            rot2->v.y = 0;
            rot2->v.z = 0;
            ((Msg_p *)&m60)->p0 = scale3;
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            ((ComponentTransformInit *)&m60)->componentData = p5360;
            scale3->v.w = 1.08f;
            ((ComponentTransformInit *)&m60)->position = position;
            ((ComponentTransformInit *)&m60)->rotation = rot2;
            scale3->v.x = 1.0f;
            scale3->v.y = 1.0f;
            scale3->v.z = 1.0f;
            ((ComponentTransformInit *)&m60)->object = transform;
            ((ComponentTransformInit *)m)->parent = f70;
            ((ComponentTransformInit *)&m60)->scale = scale3;
            func_01B197B8(&m->component);
            transform->state = 1;
            ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            m60.particle.transform = transform;
            ((AnimationNodeInit *)m)->data = eb50;
            ((AnimationNodeInit *)m)->index = 7;
            ((AnimationNodeInit *)&m60)->object = trail;
            func_01B1C790(&m->particle);
            trail->pE0 = D_01B009C0;
            m60.w.p0 = trail;
            m->w.w4 = 0x21;
            func_01B1C6B0(m);
            {
                JointAttachment *joint = &D_01B046B0[0];
                PositionLink *link = D_01B04570;
                u8 *p4510 = D_01B04510;
                u8 *pool = D_01B011D0;
                u8 *p970 = D_01B00970;
                ((TransformNodeInit *)m)->position = D_01B00CA0;
                ((TransformNodeInit *)m)->scale = D_01B00CD0;
                ((TransformNodeInit *)&m60)->object = &joint->transform.node;
                ((TransformNodeInit *)m)->rotation = D_01B00D00;
                ((TransformNodeInit *)m)->parent = f70;
                func_01B1B070(&m->joint);
                joint->transform.character = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                ((Msg_p *)m)->p4 = f70;
                ((Msg_p *)&m60)->p8 = p4650;
                joint->transform.joint = 0;
                ((Msg_p *)&m60)->p0 = link;
                ((Msg_p *)&m60)->pC = 0;
                func_01B11CE0(m);
                link->values[0] = 30.0f;
                link->values[1] = 1.0f;
                link->values[2] = 2.0f;
                func_00282060(pool, 2, 0x80);
                ((Msg_p *)m)->p4 = &D_01B00FB0;
                ((Msg_p *)&m60)->p8 = link;
                ((Msg_p *)&m60)->pC = pos4610;
                ((Msg_p *)&m60)->p10 = pool;
                ((Msg_p *)&m60)->p14 = p970;
                ((Msg_p *)&m60)->p18 = joint;
                ((Msg_p *)&m60)->p0 = p4510;
                func_01B119D8(m);
                D_01B0ACA8.state = 400;
                p4510[0x34] |= 0x18;
                p4510[0x54] |= 1;
            }
            s8->state = 40;
        }
        break;

    case 40:
        if (func_002D0570(2) == 0 && D_01B04650.progress >= 1.0f) {
            Msg60 *command;
            ComponentTransformNode *xf = &D_01B05210[1];
            AnimationNode *particle = &D_01B061D0[0];
            JointAttachment *attachment;
            P6Node *f70;
            SceneTranslation *c30;
            PositionLink *link;
            PositionLink *t19;
            attachment = &D_01B046B0[1];
            m9C = particle;
            func_01B1C8E8(&m9C);
            mA0 = particle;
            func_01B1C7E0(&mA0);
            particle = &D_01B061D0[1];
            command = &m60;
            ((TransformNodeInit *)&m60)->object = &attachment->transform.node;
            ((TransformNodeInit *)command)->position = D_01B00CA0;
            ((TransformNodeInit *)command)->rotation = D_01B00D00;
            ((TransformNodeInit *)command)->scale = D_01B00CD0;
            f70 = &D_01B00F70;
            ((TransformNodeInit *)command)->parent = f70;
            func_01B1B070(&command->joint);
            attachment->transform.joint = 0x72;
            attachment->transform.character = p4b90->chr;
            ((SceneTranslationInit *)&m60)->object = p4cd0;
            ((SceneTranslationInit *)command)->parent = f70;
            ((SceneTranslationInit *)&m60)->source = &attachment->transform.node;
            func_01B18468(&command->translation);
            p4cd0->translation[1] = 5.0f;
            attachment--;
            p4cd0->translation[0] = 0.5f;
            c30 = &D_01B04C30;
            ((SceneTranslationInit *)&m60)->source = &attachment->transform.node;
            p4cd0->translation[2] = 0.0f;
            link = D_01B04570;
            ((SceneTranslationInit *)&m60)->object = c30;
            ((SceneTranslationInit *)command)->parent = f70;
            func_01B18468(&command->translation);
            t19 = link + 1;
            c30->translation[1] = 0.0f;
            c30->translation[0] = 50.0f;
            c30->translation[2] = 0.0f;
            ((Msg_p *)command)->p4 = f70;
            ((Msg_p *)&m60)->p8 = c30;
            ((Msg_p *)&m60)->p0 = t19;
            ((Msg_p *)&m60)->pC = link;
            func_01B11CE0(command);
            t19->values[0] = 120.0f;
            t19->values[1] = 0.5f;
            t19->values[2] = 60.0f;
            ((P6Node30 *)xf->scale)->v.w = 0.126f;
            *(void **)(D_01B04510 + 0x4C) = t19;
            xf->position = c30 + 1;
            link->source = p4cd0;
            ((Msg_b *)&m60)->b5 = D_01B00964;
            xf->rotation = p5120;
            ((Msg_b *)&m60)->p0 = xf;
            func_01B19840(command);
            ((AnimationNodeInit *)&m60)->transform = xf;
            ((AnimationNodeInit *)command)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->object = particle;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            ((AnimationNodeInit *)command)->data = D_01B1EB50;
            ((AnimationNodeInit *)command)->index = 4;
            func_01B1C790(&command->particle);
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
            D_01B0ACA8.state = 700;
            op_et_bindeff(p4b90->chr);
            func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00960, 5, 0));
            {
                ResourceNodeInit *message = &m60.resource;
                message->source = &D_01B00D30;
                message->target = &D_01B04C80[0];
                message->resource = D_01B00960;
                message->index = 2;
                message->parent = &D_01B00F70;
                message->object = effect;
                func_01B1BF20(message);
            }
            ((ResourceCountdown *)&m60)->object = effect;
            ((ResourceCountdown *)&m60)->frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 71:
        if (s8->stateFrames >= 54) {
            ((Msg_p *)&m60)->p4 = 0;
            ((Msg_p *)&m60)->p0 = p4b90;
            func_01B13808(&m60);
            {
                Msg60 *m = &m60;
                ((Msg_w *)&m60)->p0 = p4b90;
                ((Msg_w *)m)->w4 = 1;
                func_01B13728(m);
                ((Msg_p *)&m60)->p0 = p5090;
                ((Msg_p *)m)->p4 = &D_01B00F70;
                func_01B17A08(m);
                ((ComponentTransformInit *)m)->parent = &D_01B00F70;
                p5090->v.w = 0.060000002f;
                ((ComponentTransformInit *)m)->componentData = &D_01B00D30;
                ((ComponentTransformInit *)&m60)->position = p4cd0;
                ((ComponentTransformInit *)&m60)->rotation = p5120;
                p5090->v.x = 1.0f;
                p5090->v.y = 1.0f;
                p5090->v.z = 1.0f;
                ((ComponentTransformInit *)&m60)->scale = p5090;
                ((ComponentTransformInit *)&m60)->object = p5f30;
                func_01B197B8(&m->component);
                p5f30->state = 1;
                ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
                m60.particle.object = &D_01B061D0[7];
                ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
                ((AnimationNodeInit *)&m60)->transform = p5f30;
                ((AnimationNodeInit *)m)->data = D_01B1EB50;
                ((AnimationNodeInit *)m)->index = 9;
                func_01B1C790(&m->particle);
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
        p4f70->v.z -= s8->zStep;
        if (s8->stateFrames >= 116) {
            s8->stateFrames = 0;
            s8->state = 20;
        }
        break;

    case 20:
        ((Msg_w *)&m60)->p0 = p4af0;
        ((Msg_w *)&m60)->w4 = 0xDE;
        func_01B13B50(&m60);
        D_01B0ACA8.state = 170;
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 21:
        if (s8->stateFrames >= 2) {
            ((Msg_p *)&m60)->p0 = p62d0;
            ((Msg_p *)&m60)->p4 = 0;
            func_01B1C6E8(&m60);
            ((Msg_p *)&m60)->p4 = 0;
            ((Msg_p *)&m60)->p0 = &D_01B061D0[3];
            func_01B1C6E8(&m60);
            s8->state++;
        }
        break;

    case 22:
        if (s8->stateFrames >= 89) {
            D_01B0ACA8.state = 1000;
            s8->state = 100;
        }
        break;

    case 100:
        s8->stateFrames = 0;
        s8->state = 101;
        break;

    case 101:
        if (s8->stateFrames > 0) {
            D_01B00FF0.v.x = 0.0f;
            D_01B00FF0.v.y = -50.0f;
            D_01B00FF0.v.z = -50.0f;
            func_001CE050(D_01B00B90, 0xDF);
            ((Msg_w *)&m60)->p0 = p62d0;
            ((Msg_w *)&m60)->w4 = 1;
            func_01B1C6E8(&m60);
            ((Msg_w *)&m60)->p0 = &D_01B061D0[3];
            ((Msg_w *)&m60)->w4 = 1;
            func_01B1C6E8(&m60);
            func_001CE050((u8)D_01B00B84, 0xB1);
            s8->state++;
        }
        break;

    case 102:
        if (s8->stateFrames >= 12) {
            SceneTranslation *c80 = &D_01B04C80[0];
            Msg60 *command = &m60;
            DirectionalSpriteEmitter *emitter = &D_01B06AD0;
            ResourceNode *effect;
            command->emitter.parent = &D_01B00FB0;
            m60.emitter.object = emitter;
            m60.emitter.origin = &c80->node.v;
            m60.emitter.velocity = p5600->matrix[2];
            m60.emitter.storage = 0;
            m60.emitter.capacity = 0;
            m60.emitter.stride = 0;
            func_01B0FEF8(&command->emitter);
            emitter->anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            emitter->anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            p4a30->current.r = 180.0f;
            p4a30->target.r = 0.0f;
            p4a30->target.a = 128.0f;
            m60.color.transition = p4a30;
            command->color.step = 1.0f / 30.0f;
            command->color.repetitions = 1;
            p4a30->current.b = 180.0f;
            p4a30->current.g = 180.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.b = 0.0f;
            p4a30->target.g = 0.0f;
            func_01B12B70(&command->color);
            command->resource.parent = &D_01B00F70;
            command->resource.source = &D_01B00D30;
            m60.resource.target = c80;
            m60.resource.resource = D_01B00960;
            command->resource.index = 3;
            effect = &D_01B0AB50[3];
            m60.resource.object = effect;
            func_01B1BF20(&command->resource);
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            func_01B1BEE8(&command->countdown);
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
        p4f70->v.y += s8->yStep;
        p4f70->v.z -= s8->zStep;
        if (s8->stateFrames >= 30) {
            s8->state = 90;
            goto retry;
        }
        break;

    case 80:
        ((Msg_p *)&m60)->p4 = &p4f70->v;
        ((Msg_p *)&m60)->p0 = p4af0;
        func_01B13E28(&m60);
        D_01B0ACA8.state = 800;
        p51b0->v.x = 0;
        s8->stateFrames = 0;
        p4f70->v.y -= 60.0f;
        p4f70->v.z += 160.0f;
        s8->state++;
        break;

    case 81:
        p4f70->v.z -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            s8->state = 90;
        }
        break;

    case 90:
        D_01B0ACA8.state = 900;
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
        D_01B00FF0.v.x = 0.0f;
        D_01B00FF0.v.y = 0.0f;
        D_01B00FF0.v.z = 30.0f;
        func_001CE050(D_01B00B90, 0xDF);
        Ch_MotionSetHokan(p4af0->chr, 0);
        mC4 = p4af0;
        func_01B13648(&mC4);
        p4f70->v.x = -10.0f;
        p4f70->v.z = -60.0f;
        p4f70->v.w = 1.0f;
        p51b0->v.x = 0;
        p4f70->v.y = 0.0f;
        func_001CE050(D_01B00B84, 0xB3);
        Ch_MotionSetHokan(p4b90->chr, 0);
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 92:
        if (s8->stateFrames >= 32) {
            s32 i;
            Msg60 *command;
            ComponentTransformNode *p5c90;
            P6Node30 *p4f40 = &D_01B04DC0[8];
            ((Msg_p *)&m60)->p0 = p4f40;
            command = &m60;
            ((Msg_p *)command)->p4 = &D_01B00F70;
            func_01B17A08(command);
            p4f40->v.z = 1.0f;
            p4f40->v.w = 0.05f;
            p4f40->v.y = 1.0f;
            p4f40->v.x = 1.0f;
            p5c90 = &D_01B05210[8];
            for (i = 0; i < 2; i++) {
                ((Msg_p *)&m60)->p0 = (&D_01B04DC0[12 + i]);
                ((Msg_p *)command)->p4 = &D_01B00F70;
                func_01B17A08(command);
                ((Msg_wp *)&m60)->p8 = &(&D_01B04DC0[12 + i])->v;
                ((Msg_wp *)&m60)->w4 = D_01B00B78[i];
                ((Msg_wp *)&m60)->p0 = p4b90;
                func_01B13AA8(command);
                ((ComponentTransformInit *)&m60)->object = p5c90;
                (&D_01B04DC0[12 + i])->v.w = 1.0f;
                ((ComponentTransformInit *)&m60)->position = (&D_01B04DC0[12 + i]);
                ((ComponentTransformInit *)command)->parent = &D_01B00F70;
                ((ComponentTransformInit *)command)->componentData = &D_01B00D30;
                ((ComponentTransformInit *)command)->rotation = D_01B00D00;
                ((ComponentTransformInit *)&m60)->scale = p4f40;
                func_01B197B8(&command->component);
                ((AnimationNodeInit *)command)->index = 5;
                ((AnimationNodeInit *)&m60)->transform = p5c90;
                ((AnimationNodeInit *)&m60)->object = &D_01B061D0[5 + i];
                p5c90->state = 1;
                ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
                ((AnimationNodeInit *)command)->parent = &D_01B00FB0;
                ((AnimationNodeInit *)command)->data = D_01B1EB50;
                func_01B1C790(&command->particle);
                p5c90++;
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
                message->index = 5;
                message->source = p5210;
                message->target = D_01B00CA0;
                message->resource = D_01B00960;
                func_01B1BF20(message);
            }
            ((ResourceCountdown *)command)->object = &D_01B0AB50[5];
            ((ResourceCountdown *)command)->frames = 0;
            func_01B1BEE8(&command->countdown);
            s8->state++;
        }
        break;

    case 94:
        if (s8->stateFrames >= 60) {
            ResourceNode *effect = &D_01B0AB50[4];
            AnimationNodeInit *message = &m60.particle;
            /* DEBT(REG): Use v0 for the four scale stores before the animation call. */
            register P6Node30 *scale __asm__("$2") = &D_01B04DC0[1];
            p4cd0->translation[1] = 2.5f;
            scale->v.w = 0.122499995f;
            scale->v.z = 1.0f;
            message->parent = &D_01B00FB0;
            message->resource = D_01B1EB7C;
            m60.particle.data = D_01B1EB50;
            m60.particle.index = 8;
            m60.particle.object = &D_01B061D0[0];
            p5210->position = p4cd0;
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            message->transform = p5210;
            func_01B1C790(message);
            {
                ResourceNodeInit *message = &m60.resource;
                message->parent = &D_01B00F70;
                message->source = p5210;
                message->target = D_01B00CA0;
                message->index = 4;
                message->resource = D_01B00960;
                message->object = effect;
                func_01B1BF20(message);
            }
            ((ResourceCountdown *)&m60)->object = effect;
            ((ResourceCountdown *)&m60)->frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 95:
        if (s8->stateFrames >= 100) {
            ((LightFadeWithThreshold *)&m60)->fade.object = &D_01B04970;
            ((LightFadeWithThreshold *)&m60)->fade.rate = 0.05f;
            ((LightFadeWithThreshold *)&m60)->endThreshold = 1.0f;
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            ((LightFadeWithThreshold *)&m60)->fade.mode = 0;
            func_01B16F60(&m60.lightThreshold);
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
        D_01B0ACA8.state = 10000;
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
        ((P5Args *)&m60)->c = p4b90;
        ((P5Args *)&m60)->a[0].fp = position;
        func_01B13D80(&m60.character);
        ((P5Args *)&m60)->a[0].fp = position;
        ((P5Args *)&m60)->c = p4b90;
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
