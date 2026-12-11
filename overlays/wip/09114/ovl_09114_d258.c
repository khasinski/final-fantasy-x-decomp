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
    /* DEBT(REG): The scene pointers the original keeps in saved registers
     * across the state dispatch are pinned to its assignment (s0, s7, s2,
     * s3, s4, s5, s6); unpinned, global allocation orders them differently. */
    register P6Node30 *p4f70 __asm__("$16");
    register P6Node30 *p5090 __asm__("$23");
    register P6Node30 *p50c0 __asm__("$18");
    register P6Node30 *p50f0 __asm__("$19");
    register ColorTransition *p4a30 __asm__("$20");
    register AnimationNode *p62d0 __asm__("$21");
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
    p4cd0 = &D_01B04C80[1];
    p5120 = &D_01B05120;
    p51b0 = &D_01B051B0;
    p5360 = &D_01B05210[1];
    /* DEBT(ORDER): Keep both effect and vector addresses live across the state dispatch. */
    __asm__("" : "+r"(p62d0), "+r"(p50f0));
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
        m->translation.parent = &D_01B00F70;
        m60.translation.source = p5600;
        m60.translation.object = t = &D_01B04C80[0];
        func_01B18468(&m->translation);
        t->translation[2] = 70.0f;
        t->translation[1] = -50.0f;
        {
            ResourceNodeInit *r = &m60.resource70.message;
            r->parent = &D_01B00F70;
            r->source = &D_01B00D30;
            r->target = D_01B00CA0;
            m60.resource70.message.resource = D_01B00960;
            t->translation[0] = 0.0f;
            m60.resource70.message.object = e = &D_01B0AB50[0];
            m60.resource70.message.index = 0;
            func_01B1BF20(r);
        }
        m60.countdown.object = e;
        m60.countdown.frames = 0;
        e->flags |= 6;
        func_01B1BEE8(&m->countdown);
        m60.lightInit.object = &D_01B04970;
        m->lightInit.parent = &D_01B00FB0;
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
        m60.light.object = &D_01B04970;
        m->light.rate = 0.02f;
        m60.light.mode = 0;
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
            P6RotNode30 *rot;
            P6Node30 *t23;
            P6Node30 *t20;
            P6Node30 *t17;
            AnimationNode *particle;
            ComponentTransformNode *xf;
            func_001CE050(D_01B00B90, 0xD9);
            f70 = &D_01B00F70;
            m = (Msg60 *)&m60.m70.p0;
            m60.m70.p0 = pos;
            xf4 = &D_01B05210[4];
            c80 = &D_01B04C80[0];
            m->p.p4 = f70;
            func_01B17A08(m);
            rot = &D_01B051B0;
            pos->v.w = 1.0f;
            pos->v.x = c80->translation[0];
            t23 = pos + 1;
            pos->v.y = c80->translation[1] + 5.0f;
            t20 = pos - 9;
            pos->v.z = c80->translation[2] + 45.0f;
            t17 = pos - 8;
            m60.m70.p0 = rot;
            m->p.p4 = f70;
            func_01B18B00(m);
            rot->v.y = 0;
            rot->v.x = -0x1800;
            rot->v.z = 0;
            m60.m70.p0 = t23;
            m->p.p4 = f70;
            func_01B17A08(m);
            m60.component70.message.rotation = rot;
            m60.component70.message.scale = t23;
            m60.component70.message.componentData = p5600;
            m60.component70.message.object = xf4;
            m->component.parent = f70;
            m60.component70.message.position = pos;
            func_01B197B8(&m->component);
            m->characterInit.parent = f70;
            m60.m70c.characterInit.object = p4b90;
            m60.m70c.characterInit.characterId = D_01B00B84;
            m60.m70c.characterInit.flags = 0;
            func_01B13FB0(m);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = xf4;
            func_01B138B0(m);
            m60.m70b.p0 = p4b90;
            m60.m70b.b4 = 0xFF;
            func_01B137D0(m);
            m60.m70.p4 = 0;
            m60.m70.p0 = p4b90;
            func_01B13728(m);
            m60.m70w1.p0 = p4b90;
            m->w.w4 = 0xB0;
            func_01B13B50(m);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = &pos[1].v;
            func_01B136B8(m);
            m = &m60;
            m60.p.p0 = t20;
            particle = &D_01B061D0[0];
            m->p.p4 = f70;
            func_01B17A08(m);
            m60.p.p4 = &t20->v;
            m60.p.p0 = p4af0;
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
            m60.p.p0 = t17;
            m->p.p4 = f70;
            t20->v.x += vec40[0];
            t20->v.z += vec40[2];
            func_01B17A08(m);
            xf = &D_01B05210[0];
            m60.component.object = xf;
            t17->v.z = 1.0f;
            t17->v.w = 0.175f;
            m->component.parent = f70;
            m->component.componentData = &D_01B00D30;
            m60.component.position = t20;
            m60.component.rotation = p5120;
            m60.component.scale = t17;
            t17->v.x = 1.0f;
            t17->v.y = 1.0f;
            func_01B197B8(&m->component);
            m60.particle.object = particle;
            xf->state = 1;
            m->particle.parent = &D_01B00FB0;
            m60.particle.transform = xf;
            m60.particle.resource = D_01B1EB7C;
            m->particle.data = D_01B1EB50;
            m60.particle.index = 0;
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
            m60.p.p0 = pos;
            D_01B0ACA8.state = 160;
            m->p.p4 = &D_01B00F70;
            func_01B17A08(m);
            m60.p.p4 = &pos->v;
            m60.p.p0 = p4af0;
            func_01B13BF8(m);
            scale = pos + 1;
            pos->v.w = 1.0f;
            m60.p.p0 = scale;
            m->p.p4 = &D_01B00F70;
            pos->v.y -= 3.0f;
            func_01B17A08(m);
            m60.component.object = xf;
            scale->v.x = 1.0f;
            scale->v.w = 0.35f;
            m->component.componentData = &D_01B00D30;
            m60.component.position = pos;
            m60.component.rotation = p5120;
            m60.component.scale = scale;
            scale->v.z = 1.0f;
            scale->v.y = 1.0f;
            m->component.parent = &D_01B00F70;
            func_01B197B8(&m->component);
            effect = &D_01B0AB50[1];
            m60.particle.object = particle;
            xf->state = 1;
            m->particle.parent = &D_01B00FB0;
            m60.particle.resource = D_01B1EB7C;
            m->particle.data = D_01B1EB50;
            m60.particle.transform = xf;
            m->particle.index = 1;
            func_01B1C790(&m->particle);
            m->resource.parent = &D_01B00F70;
            m60.resource.source = xf;
            m->resource.target = D_01B00CA0;
            m60.resource.resource = D_01B00960;
            m->resource.index = 1;
            m60.resource.object = effect;
            func_01B1BF20(&m->resource);
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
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
            command->p.p0 = p4a30;
            command->p.p4 = &D_01B00FB0;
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
            Msg60 *m = &m60;
            p4a30->current.r = 255.0f;
            p4a30->target.a = 128.0f;
            m60.color.transition = p4a30;
            m->color.step = 1.0f / 18.0f;
            D_01B0ACA8.state = 180;
            p4a30->current.b = 255.0f;
            p4a30->current.g = 255.0f;
            p4a30->current.a = 128.0f;
            p4a30->target.b = 0.0f;
            p4a30->target.g = 0.0f;
            p4a30->target.r = 0.0f;
            m->color.repetitions = 1;
            func_01B12B20(&m->color);
            m90 = &D_01B042B0;
            func_01B121B0(&m90);
            m60.p.p0 = p50c0;
            m->p.p4 = &D_01B00F70;
            func_01B17A08(m);
            p50c0->v.y = 0.0f;
            p50c0->v.z = -5.0f;
            p50c0->v.x = 0.0f;
            p50c0->v.w = 1.0f;
            m60.p.p0 = p50f0;
            m->p.p4 = &D_01B00F70;
            func_01B17A08(m);
            p50f0->v.z = 1.0f;
            p50f0->v.w = 0.05f;
            m60.component.position = p50c0;
            m60.component.componentData = p5600;
            m->component.rotation = D_01B00D00;
            m60.component.scale = p50f0;
            p50f0->v.x = 1.0f;
            p50f0->v.y = 1.0f;
            m60.component.object = &D_01B06080;
            m->component.parent = &D_01B00F70;
            func_01B197B8(&m->component);
            D_01B06080.state = 1;
            m60.particle.object = &D_01B069D0;
            m60.particle.transform = &D_01B06080;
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
                m60.pwp.p8 = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                m->pwp.p4 = &D_01B00F70;
                m->pwp.wC = 14;
                m60.pwp.p0 = target;
                func_01B17ED8(m);
                m94 = particle;
                func_01B1C8E8(&m94);
                m98 = particle;
                func_01B1C7E0(&m98);
                transform->position = target;
                scale->v.w = 0.025f;
                m60.particle.object = particle;
                m->particle.parent = &D_01B00FB0;
                m60.particle.transform = transform;
                m60.particle.resource = D_01B1EB7C;
                m->particle.data = D_01B1EB50;
                m->particle.index = 2;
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
            ComponentTransformNode *xf = &D_01B05210[2];
            P6RotNode30 *rot = &D_01B05180;
            AnimationNode *particle = &D_01B061D0[2];
            P6Node *f70;
            P6Node30 *scale;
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
            func_002DD0B0(&base->v, pos4610 + 0x20);
            m = &m60;
            scale = base + 4;
            f70 = &D_01B00F70;
            m60.p.p0 = scale;
            m->p.p4 = f70;
            func_01B17A08(m);
            scale2 = base + 11;
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.06f;
            m60.p.p0 = rot;
            m->p.p4 = f70;
            func_01B18B00(m);
            m60.component.object = xf;
            rot->v.x = p5120->v.x;
            rot->v.y = (s32)((u32)p5120->v.y + 0x8000u);
            rot->v.z = p5120->v.z;
            d30 = &D_01B00D30;
            m60.component.scale = scale;
            m->component.componentData = d30;
            trail = particle + 1;
            m->component.parent = f70;
            m60.component.position = base;
            m60.component.rotation = rot;
            func_01B197B8(&m->component);
            eb50 = D_01B1EB50;
            m60.particle.resource = D_01B1EB7C;
            m->particle.index = 6;
            xf->state = 1;
            m60.particle.object = particle;
            m->particle.parent = &D_01B00FB0;
            m60.particle.transform = xf;
            m->particle.data = eb50;
            func_01B1C790(&m->particle);
            m60.p.p0 = scale2;
            m->p.p4 = f70;
            func_01B17A08(m);
            m60.component.object = xf6;
            scale2->v.w = 0.06f;
            m->component.componentData = d30;
            m60.component.scale = scale2;
            scale2->v.x = 1.0f;
            scale2->v.y = 1.0f;
            scale2->v.z = 1.0f;
            m->component.parent = f70;
            m60.component.position = pos4610;
            m->component.rotation = D_01B00D00;
            func_01B197B8(&m->component);
            m60.particle.object = &D_01B065D0;
            m60.particle.resource = D_01B1EB7C;
            m60.particle.transform = xf6;
            m->particle.index = 3;
            xf6->state = 1;
            m->particle.data = eb50;
            m->particle.parent = &D_01B00FB0;
            func_01B1C790(&m->particle);
            p4650 = &D_01B04650;
            m60.p.p8 = &D_01B04C80[0];
            m60.p.p0 = p4650;
            m->p.p4 = f70;
            func_01B11F30(m);
            func_002DD0B0(p4650->position, p5210->matrix[3]);
            p5210->position = p4650;
            p4650->step = 0.35f;
            m60.w.p0 = p44f0;
            m->w.w8 = 0xFF;
            m->p.p4 = &D_01B00FB0;
            func_01B0F810(m);
            m60.p.p0 = position;
            m->p.p4 = f70;
            func_01B17A08(m);
            position->v.x = 0.0f;
            position->v.z = 5.0f;
            position->v.y = 0.0f;
            position->v.w = 1.0f;
            m60.p.p0 = rot2;
            m->p.p4 = f70;
            func_01B18B00(m);
            rot2->v.x = 0x4000;
            rot2->v.y = 0;
            rot2->v.z = 0;
            m60.p.p0 = scale3;
            m->p.p4 = f70;
            func_01B17A08(m);
            m60.component.componentData = p5360;
            scale3->v.w = 1.08f;
            m60.component.position = position;
            m60.component.rotation = rot2;
            m60.component.scale = scale3;
            scale3->v.x = 1.0f;
            scale3->v.y = 1.0f;
            scale3->v.z = 1.0f;
            m60.component.object = transform;
            m->component.parent = f70;
            func_01B197B8(&m->component);
            transform->state = 1;
            m60.particle.resource = D_01B1EB7C;
            m60.particle.transform = transform;
            m->particle.data = eb50;
            m->particle.index = 7;
            m60.particle.object = trail;
            m->particle.parent = &D_01B00FB0;
            func_01B1C790(&m->particle);
            m60.w.p0 = trail;
            trail->pE0 = D_01B009C0;
            m->w.w4 = 0x21;
            func_01B1C6B0(m);
            {
                JointAttachment *joint = &D_01B046B0[0];
                PositionLink *link = D_01B04570;
                u8 *p4510 = D_01B04510;
                u8 *pool = D_01B011D0;
                u8 *p970 = D_01B00970;
                m->joint.position = D_01B00CA0;
                m->joint.rotation = D_01B00D00;
                m->joint.scale = D_01B00CD0;
                m60.joint.object = &joint->transform.node;
                m->joint.parent = f70;
                func_01B1B070(&m->joint);
                joint->transform.character = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                m->p.p4 = f70;
                m60.p.p8 = p4650;
                joint->transform.joint = 0;
                m60.p.p0 = link;
                m60.p.pC = 0;
                func_01B11CE0(m);
                link->values[0] = 30.0f;
                link->values[1] = 1.0f;
                link->values[2] = 2.0f;
                func_00282060(pool, 2, 0x80);
                m->p.p4 = &D_01B00FB0;
                m60.p.p8 = link;
                m60.p.pC = pos4610;
                m60.p.p10 = pool;
                m60.p.p14 = p970;
                m60.p.p18 = joint;
                m60.p.p0 = p4510;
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
            ((P6Node30 *)p5360->scale)->v.w = 0.126f;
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
                message->parent = &D_01B00FB0;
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
            D_01B0ACA8.state = 700;
            op_et_bindeff(p4b90->chr);
            func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00960, 5, 0));
            {
                ResourceNodeInit *message = &m60.resource;
                message->parent = &D_01B00F70;
                message->source = &D_01B00D30;
                message->target = &D_01B04C80[0];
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
            {
                Msg60 *m = &m60;
                m60.w.p0 = p4b90;
                m->w.w4 = 1;
                func_01B13728(m);
                m60.p.p0 = p5090;
                m->p.p4 = &D_01B00F70;
                func_01B17A08(m);
                m->component.parent = &D_01B00F70;
                p5090->v.w = 0.060000002f;
                m->component.componentData = &D_01B00D30;
                m60.component.position = p4cd0;
                m60.component.rotation = p5120;
                m60.component.scale = p5090;
                p5090->v.x = 1.0f;
                p5090->v.y = 1.0f;
                p5090->v.z = 1.0f;
                m60.component.object = p5f30;
                func_01B197B8(&m->component);
                p5f30->state = 1;
                m60.particle.object = &D_01B061D0[7];
                m->particle.parent = &D_01B00FB0;
                m60.particle.transform = p5f30;
                m60.particle.resource = D_01B1EB7C;
                m->particle.data = D_01B1EB50;
                m->particle.index = 9;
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
        m60.w.p0 = p4af0;
        m60.w.w4 = 0xDE;
        func_01B13B50(&m60);
        D_01B0ACA8.state = 170;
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
            D_01B00FF0.v.z = -50.0f;
            D_01B00FF0.v.x = 0.0f;
            D_01B00FF0.v.y = -50.0f;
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
            m60.emitter.parent = &D_01B00FB0;
            m60.emitter.object = &D_01B06AD0;
            m60.emitter.origin = &D_01B04C80[0].node.v;
            m60.emitter.velocity = p5600->matrix[2];
            m60.emitter.storage = 0;
            m60.emitter.capacity = 0;
            m60.emitter.stride = 0;
            func_01B0FEF8(&m60.emitter);
            D_01B06AD0.anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            D_01B06AD0.anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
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
                message->source = &D_01B00D30;
                message->target = &D_01B04C80[0];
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
        p4f70->v.y += s8->yStep;
        p4f70->v.z -= s8->zStep;
        if (s8->stateFrames >= 30) {
            s8->state = 90;
            goto retry;
        }
        break;

    case 80:
        m60.p.p4 = &p4f70->v;
        m60.p.p0 = p4af0;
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
        D_01B00FF0.v.z = 30.0f;
        D_01B00FF0.v.x = 0.0f;
        D_01B00FF0.v.y = 0.0f;
        func_001CE050(D_01B00B90, 0xDF);
        Ch_MotionSetHokan(p4af0->chr, 0);
        mC4 = p4af0;
        func_01B13648(&mC4);
        p4f70->v.w = 1.0f;
        p4f70->v.x = -10.0f;
        p4f70->v.z = -60.0f;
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
            s32 *b78 = D_01B00B78;
            AnimationNode *particleCursor = &D_01B061D0[5];
            ComponentTransformNode *p5c90 = &D_01B05210[8];
            P6Node30 *p4f40 = &D_01B04DC0[8];
            P6Node30 *position = &p4f70[3];
            m60.p.p0 = p4f40;
            m60.p.p4 = &D_01B00F70;
            func_01B17A08(&m60);
            p4f40->v.z = 1.0f;
            p4f40->v.w = 0.05f;
            p4f40->v.y = 1.0f;
            p4f40->v.x = 1.0f;
            for (i = 0; i < 2; i++, b78++, position++, particleCursor++, p5c90++) {
                m60.p.p0 = position;
                m60.p.p4 = &D_01B00F70;
                func_01B17A08(&m60);
                m60.wp.p8 = &position->v;
                m60.wp.w4 = *b78;
                m60.wp.p0 = p4b90;
                func_01B13AA8(&m60);
                position->v.w = 1.0f;
                m60.component.object = p5c90;
                m60.component.position = position;
                m60.component.parent = &D_01B00F70;
                m60.component.componentData = &D_01B00D30;
                m60.component.rotation = D_01B00D00;
                m60.component.scale = p4f40;
                func_01B197B8(&m60.component);
                p5c90->state = 1;
                m60.particle.object = particleCursor;
                m60.particle.transform = p5c90;
                m60.particle.resource = D_01B1EB7C;
                m60.particle.parent = &D_01B00FB0;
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
            D_01B04C80[1].translation[1] = 2.5f;
            D_01B04DC0[1].v.w = 0.122499995f;
            D_01B04DC0[1].v.z = 1.0f;
            message->object = &D_01B061D0[0];
            message->parent = &D_01B00FB0;
            message->resource = D_01B1EB7C;
            message->data = D_01B1EB50;
            message->index = 8;
            p5210->position = p4cd0;
            D_01B04DC0[1].v.x = 1.0f;
            D_01B04DC0[1].v.y = 1.0f;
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
            m60.lightThreshold.fade.object = &D_01B04970;
            m60.lightThreshold.fade.rate = 0.05f;
            m60.lightThreshold.endThreshold = 1.0f;
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            m60.lightThreshold.fade.mode = 0;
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
