#include "ffx/oef2.h"
#include "vu0.h"
#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../blur_node.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_translation.h"

#include "ovl_resident.h"
#include "externs.h"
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
} Msg_p_09114_d258;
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

/* Component constructor arguments for the P6 transform hierarchy. */
typedef struct {
    ComponentTransformNode *object;
    P6Node *parent;
    ComponentTransformNode *componentData;
    P6Node30 *position;
    P6RotNode30 *rotation;
    P6Node30 *scale;
} P6TransformCommand;

/* DEBT(ORDER): Taking the address of a command member preserves the EE
 * store order when filling overlapping records in the same workspace. */
typedef union {
    TransformNodeInit joint;
    SceneTranslationInit translation;
    ComponentTransformInit component;
    P6TransformCommand transform;
    Msg_component70 component70;
    P5Args character;
    CharacterNodeInit characterInit;
    Msg_p_09114_d258 p;
    AnimationNodeInit particle;
    ResourceNodeInit resource;
    ResourceCountdown countdown;
    Msg_pwp pwp;
    DirectionalSpriteEmitterInit emitter;
    Msg_w w;
    Msg_wp wp;
    ColorTransitionMessage color;
    LightFadeWithThreshold lightThreshold;
    LightFadeSetup light;
    ModelLightInit lightInit;
    ColorAndScalarFade colorFade;
    BlurNodeInit blur;
    Msg_b b;
    Msg_m70 m70;
    Msg_resource70 resource70;
    Msg_m70c m70c;
    Msg_m70w1 m70w1;
    Msg_m70b m70b;
} Msg60;

extern s32 D_01B00044;
extern struct Oef2Hdr *D_01B00960;
extern u8 D_01B00970[];
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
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
typedef struct {
    u8 pad00[0x30];
    float values[4];
    SceneTranslation *source;
    u8 pad44[0x0C];
} PositionLink;

typedef struct {
    u8 pad00[0x34];
    u8 flags34;
    u8 pad35[0x17];
    PositionLink *position;
    u8 pad50[4];
    u8 flags54;
    u8 pad55[0x0B];
} PositionLinkOwner;

extern PositionLinkOwner D_01B04510;
extern PositionLink D_01B04570[2];
extern u8 D_01B04610[];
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
extern P6RotNode30 D_01B05120[];
extern P6RotNode30 D_01B05150;
extern P6RotNode30 D_01B05180;
extern P6RotNode30 D_01B051B0;
extern ComponentTransformNode D_01B05210[12];
extern AnimationNode D_01B065D0;
extern AnimationNode D_01B069D0;
extern ComponentTransformNode D_01B058A0;
extern ComponentTransformNode D_01B059F0;
extern AnimationNode D_01B061D0[9];
extern DirectionalSpriteEmitter D_01B06AD0;
extern ResourceNode D_01B0AB50[6];

extern SceneControllerState D_01B0ACA8; /* Updated by func_01B0B778. */
extern AnimationPrograms *D_01B1EB7C;
extern AnimationPrograms *D_01B1EB7C_c62b __asm__("D_01B1EB7C");

extern void Ch_MotionSetHokan(struct Chr *, int);
extern int MsGetWeaponHandle(int, int);
extern s32 MsEffectCheckMotion(s32);
extern void op_et_bindeff(struct Chr *);
extern int func_002D0570(s32);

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
extern void func_01B12890(ColorAndScalarFade *);
extern void func_01B12B20(ColorTransitionMessage *);
extern void func_01B12B70(ColorTransitionMessage *);
extern void func_01B136B8(void *);
extern void func_01B13728(void *);
extern void func_01B137D0(void *);
extern void func_01B13808(void *);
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
extern void func_01B17ED8(void *);
extern void func_01B18468(SceneTranslationInit *);
extern void func_01B197B8(ComponentTransformInit *);
extern void func_01B1B070(TransformNodeInit *);
extern void func_01B1BEE8(ResourceCountdown *);
extern void func_01B1BF20(ResourceNodeInit *);
extern void func_01B1C6B0(void *);
extern void func_01B1C6E8(void *);
extern void func_01B1C790(AnimationNodeInit *);
extern void func_01B1C7E0(void *);
extern void func_01B1C8E8(void *);

/* DEBT(ORDER): Alias D_01B05210 for state 62 transform 11 so GCC does not fold it from p5600 + 8. */
extern ComponentTransformNode D_01B05210_c62[] __asm__("D_01B05210");
extern ComponentTransformNode D_01B05210_g05[] __asm__("D_01B05210");
/* DEBT(FAKE): Separate aliases for D_01B05120 in case 52 so ee-gcc rematerializes all three loads. */
extern P6RotNode30 D_01B05120_c52y __asm__("D_01B05120");
extern P6RotNode30 D_01B05120_c52z __asm__("D_01B05120");

extern P6RotNode30 D_01B05150_c52 __asm__("D_01B05150");
extern P6Node30 D_01B04DC0_c52[] __asm__("D_01B04DC0");
extern P6RotNode30 D_01B05150_c52b __asm__("D_01B05150");
extern u8 D_01B00CA0_c93[] __asm__("D_01B00CA0");

#define p5210 (&D_01B05210[0])
void ovl_09114_d258(ArgD258 *update)
{
    register ResourceNode *r_17_1 __asm__("$17");
    register void *r_18_p __asm__("$18");
    register void *r_19_p __asm__("$19");
    register void *r_20_p __asm__("$20");
    register void *r_21_p __asm__("$21");
    register s32 r_2 __asm__("$2");
    register s32 r_3 __asm__("$3");
    register s32 r_4 __asm__("$4");
    register s32 r_5 __asm__("$5");
    register s32 r_6 __asm__("$6");
    register s32 r_7 __asm__("$7");
    register float r_f0 __asm__("$f0");
    register float r_f1_1 __asm__("$f1");
    register float r_f20 __asm__("$f20");
    float f128;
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
    P6Node30 *p4f70;
    AnimationNode *p62d0;
    P6Node30 *p5090;
    P6Node30 *p50c0;
    P6Node30 *p50f0;
    ColorTransition *p4a30;
    ComponentTransformNode *p5f30;
    AnimationNode *slot7;
    AnimationNode *slot3;
    ObjD258 *s8;
    ComponentTransformNode *p5600;
    u8 *p44f0;
    P5Chr *p4af0;
    P5Chr *p4b90;
    SceneTranslation *p4cd0;
    P6RotNode30 *p5120;
    P6RotNode30 *p51b0;
    ComponentTransformNode *p5360;
    u8 *p0ca0_93;

    if (D_01B00044 < 4) {
        return;
    }

    p4f70 = &D_01B04DC0[9];
    p5600 = &D_01B05210[3];
    s8 = update->obj;
    p5090 = p4f70 + 6;
    p62d0 = &D_01B061D0[1];
    p50c0 = p4f70 + 7;
    p50f0 = p4f70 + 8;
    p5f30 = p5600 + 7;
    p4a30 = &D_01B04A30;
    p44f0 = D_01B044F0;
    slot7 = &D_01B061D0[7];
    slot3 = &D_01B061D0[3];
    p4af0 = &D_01B04AF0;
    p4b90 = &D_01B04B90;
    p4cd0 = &D_01B04C80[1];
    p0ca0_93 = D_01B00CA0_c93;
    p5120 = &D_01B05120[0];
    p51b0 = &D_01B051B0;
    p5360 = &D_01B05210[1];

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
        {
            float y = -50.0f;
            t->translation[2] = 70.0f;
            t->translation[1] = y;
        }
        {
            ResourceNodeInit *r = &m60.resource70.message;
            (&m60.resource70)->message.object = e = &D_01B0AB50[0];
            r->parent = &D_01B00F70;
            r->source = &D_01B00D30;
            r->target = D_01B00CA0;
            (&m60.resource70)->message.resource = D_01B00960;
            t->translation[0] = 0.0f;
            (&m60.resource70)->message.index = 0;
            func_01B1BF20(r);
        }
        m60.countdown.object = e;
        m60.countdown.frames = 0;
        e->flags |= 6;
        func_01B1BEE8(&m->countdown);
        (&m60.lightInit)->object = &D_01B04970;
        (&m->lightInit)->parent = &D_01B00FB0;
        func_01B16D50(&m->lightInit);
        s8->state = 10;
    }
    case 10: {
        Msg60 *m = &m60;
        D_01B04970.factors[3] = 0.5f;
        D_01B04970.factors[2] = 0.5f;
        D_01B04970.factors[1] = 0.5f;
        D_01B04970.factors[0] = 0.5f;
        D_01B04970.color[2] = 0.5f;
        D_01B04970.color[1] = 0.5f;
        D_01B04970.color[0] = 0.5f;
        (&m60.light)->object = &D_01B04970;
        (&m->light)->rate = 0.02f;
        (&m60.light)->mode = 0;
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
            Msg60 *m2;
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
            m = (Msg60 *)(vec50 + 8);
            m60.m70.p0 = pos;
            xf4 = &D_01B05210[4];
            c80 = &D_01B04C80[0];
            m->p.p4 = f70;
            func_01B17A08(m);
            {
                float cz;
                float f45;
                float cy;
                float cx;
                rot = &D_01B051B0;
                *(float *)&pos->v.w = 1.0f;
                cz = c80->translation[2]; f45 = 45.0f; cz += f45;
                cy = c80->translation[1] + 5.0f;
                cx = c80->translation[0];
                pos->v.z = cz;
                pos->v.y = cy;
                pos->v.x = cx;
                t23 = pos + 1;
                t20 = pos - 9;
                t17 = pos - 8;
            }
            *(P6RotNode30**)&m60.m70.p0 = rot;
            (&m->p)->p4 = f70;
            func_01B18B00(m);
            rot->v.y = 0;
            *(volatile s32 *)&rot->v.x = -0x1800;
            *(volatile s32 *)&rot->v.z = 0;
            ((volatile Msg_m70 *)&m60.m70)->p0 = t23; /* DEBT(FAKE): volatile cast steers store order */
            m->p.p4 = f70;
            func_01B17A08(m);
            {
                P6Node30 *scale = t23;

                m60.component70.message.rotation = rot;
                m60.component70.message.scale = scale;
                m60.component70.message.object = xf4;
                m->component.parent = f70;
                m60.component70.message.position = pos;
                m60.component70.message.componentData = p5600;
            }
            func_01B197B8(&m->component);
            m->characterInit.parent = f70;
            m60.m70c.characterInit.object = p4b90;
            m60.m70c.characterInit.characterId = D_01B00B84;
            m60.m70c.characterInit.flags = 0;
            func_01B13FB0(&m->characterInit);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = xf4;
            func_01B138B0(m);
            m60.m70b.p0 = p4b90;
            m60.m70b.b4 = 0xFF;
            func_01B137D0(m);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = 0;
            func_01B13728(m);
            m60.m70w1.p0 = p4b90;
            m->w.w4 = 0xB0;
            func_01B13B50(m);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = &pos[1].v;
            func_01B136B8(m);
            m2 = &m60;
            m60.p.p0 = t20;
            particle = &D_01B061D0[0];
            (&m2->p)->p4 = f70;
            func_01B17A08(m2);
            m60.p.p4 = &t20->v;
            m60.p.p0 = p4af0;
            func_01B13CA0(m2);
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
            (&m2->p)->p4 = f70;
            t20->v.x += vec40[0];
            t20->v.z += vec40[2];
            func_01B17A08(m2);
            xf = &D_01B05210[0];
            ((P6TransformCommand *)&m60.transform)->object = xf;
            ((P6TransformCommand *)&m60.transform)->scale = t17;
            t17->v.x = 1.0f;
            t17->v.w = 0.175f;
            (&m2->transform)->parent = f70;
            (&m2->transform)->componentData = &D_01B00D30;
            (&m60.transform)->position = t20;
            (&m60.transform)->rotation = p5120;
            t17->v.y = 1.0f;
            t17->v.z = 1.0f;
            func_01B197B8(&m2->component);
            (&m60.particle)->object = particle;
            xf->state = 1;
            (&m2->particle)->parent = &D_01B00FB0;
            (&m60.particle)->transform = xf;
            (&m60.particle)->resource = D_01B1EB7C;
            (&m2->particle)->data = D_01B1EB50;
            (&m60.particle)->index = 0;
            func_01B1C790(&m2->particle);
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
            (&m->p)->p4 = &D_01B00F70;
            func_01B17A08(m);
            m60.p.p4 = &pos->v;
            m60.p.p0 = p4af0;
            func_01B13BF8(m);
            scale = pos + 1;
            *(volatile float *)&pos->v.w = 1.0f;
            m60.p.p0 = scale;
            ((volatile Msg_p_09114_d258 *)&m->p)->p4 = &D_01B00F70; /* DEBT(FAKE): volatile cast steers store order */
            pos->v.y -= 3.0f;
            func_01B17A08(m);
            {
                ComponentTransformNode *data = &D_01B00D30;
                P6RotNode30 *angles = p5120;
                ((P6TransformCommand *)&m60.transform)->object = xf;
                ((P6TransformCommand *)&m60.transform)->scale = scale;
                scale->v.z = 1.0f;
                scale->v.w = 0.35f;
                (&m->transform)->componentData = data;
                (&m60.transform)->position = pos;
                (&m60.transform)->rotation = angles;
                scale->v.y = 1.0f;
                scale->v.x = 1.0f;
                (&m->transform)->parent = &D_01B00F70;
            }
            func_01B197B8(&m->component);
            m60.particle.object = particle;
            xf->state = 1;
            (&m->particle)->parent = &D_01B00FB0;
            (&m60.particle)->resource = D_01B1EB7C;
            (&m->particle)->data = D_01B1EB50;
            (&m60.particle)->transform = xf;
            (&m->particle)->index = 1;
            func_01B1C790(&m->particle);
            {
                struct Oef2Hdr *res30 = *(struct Oef2Hdr *volatile *)&D_01B00960; /* DEBT(FAKE): volatile read steers load order */
                ((volatile ResourceNodeInit *)&m->resource)->parent = &D_01B00F70; /* DEBT(FAKE): volatile cast steers store order */
                m60.resource.source = xf;
                effect = &D_01B0AB50[1];
                m->resource.target = D_01B00CA0;
                /* DEBT(ORDER): Finish setting the resource target before the remaining message fields. */
                asm("" : "+m"(m->resource.target));
                m60.resource.resource = res30;
                m->resource.index = 1;
                m60.resource.object = effect;
            }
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
            r_2 = (s32)&D_01B00FB0;
            r_5 = (s32)&D_01B00D30;
            m60.blur.position = D_01B04DC0;
            command->blur.parent = (void *)r_2;
            command->blur.transform = (ComponentTransformNode *)r_5;
            /* DEBT(ORDER): Keep the fade pointer live while the object store fills the call delay slot. */
            asm("" : "+r"(command));
            m60.blur.object = &D_01B042B0;
            func_01B121D0(&m60.blur);
            START_BLUR_FADE(m60, command, colorFade, &D_01B042B0, func_01B12890, 0.05f);
            s8->state = 60;
        }
        break;

    case 60:
        if (s8->stateFrames >= 117) {
            Msg60 *command = &m60;
            (&command->p)->p0 = p4a30;
            (&command->p)->p4 = &D_01B00FB0;
            func_01B12918(command);
            {
                float step;
                r_f0 = 0.0f;
                step = 0.125f;
                r_f1_1 = 255.0f;
                f128 = 128.0f;
                /* DEBT(ORDER): Load both color constants before the transition stores. */
                asm("" : "+f"(r_f1_1), "+f"(f128));
                *(volatile float *)&p4a30->current.r = r_f0;
                *(volatile float *)&p4a30->target.r = r_f1_1;
                *(volatile float *)&p4a30->target.a = f128;
                m60.color.transition = p4a30;
                ((volatile ColorTransitionMessage *)&command->color)->step = step; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ColorTransitionMessage *)&command->color)->repetitions = 1; /* DEBT(FAKE): volatile cast steers store order */
                *(volatile float *)&p4a30->current.b = r_f0;
                *(volatile float *)&p4a30->current.g = r_f0;
                *(volatile float *)&p4a30->current.a = f128;
                /* DEBT(ORDER): Finish the current alpha store before reusing the white channel. */
                asm("" : "+f"(r_f1_1) : "m"(p4a30->current.a));
                p4a30->target.g = r_f1_1;
                p4a30->target.b = r_f1_1;
            }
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
            float black;
            {
                float rate = 1.0f / 18.0f;
                r_f0 = 255.0f;
                *(volatile float *)&p4a30->current.r = r_f0;
                *(volatile float *)&p4a30->target.a = 128.0f;
                m60.color.transition = p4a30;
                black = 0.0f;
                /* DEBT(ORDER): Keep black between the transition and step stores. */
                asm("" : "+f"(black));
                asm("" : "+f"(r_f0) : "f"(black));
                ((volatile ColorTransitionMessage *)&m->color)->step = rate;
                *(volatile s32 *)&D_01B0ACA8.state = 180;
            }
            *(volatile float *)&p4a30->current.b = r_f0;
            *(volatile float *)&p4a30->current.g = r_f0;
            *(volatile float *)&p4a30->current.a = 128.0f;
            p4a30->target.g = black;
            p4a30->target.r = black;
            p4a30->target.b = black;
            m->color.repetitions = 1;
            func_01B12B20(&m->color);
            r_f20 = 1.0f;
            m90 = &D_01B042B0;
            func_01B121B0(&m90);
            r_21_p = &D_01B00F70;
            m60.p.p0 = p50c0;
            m->p.p4 = r_21_p;
            func_01B17A08(m);
            *(volatile float *)&p50c0->v.z = -5.0f;
            *(volatile float *)&p50c0->v.x = black;
            *(volatile float *)&p50c0->v.w = r_f20;
            p50c0->v.y = black;
            *(void *volatile *)&m60.p.p0 = p50f0;
            m->p.p4 = r_21_p;
            func_01B17A08(m);
            {
                r_6 = (s32)&D_01B05210_g05[3];
                *(volatile float *)&p50f0->v.z = r_f20;
                *(volatile float *)&p50f0->v.w = 0.05f;
                ((volatile ComponentTransformInit *)&m60.component)->position = p50c0; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ComponentTransformInit *)&m60.component)->componentData = (void *)r_6; /* DEBT(FAKE): volatile cast steers store order */
            }
            {
                u8 *rot = D_01B00D00;
                m->component.rotation = rot;
            }
            {
                Msg60 *arg62 = m;
                m60.component.scale = p50f0;
                /* DEBT(ORDER): Keep transform 11 address formation in v0 after the scale store. */
                asm volatile("" : "+r"(arg62));
                {
                    ComponentTransformNode *obj = &D_01B05210_c62[11];
                    /* DEBT(ORDER): Write X before finishing the transform 11 address, then Y. */
                    *(volatile float *)&p50f0->v.x = r_f20;
                    /* DEBT(ORDER): Finish the transform address between the X and Y stores. */
                    asm("" : "+r"(obj));
                    *(volatile float *)&p50f0->v.y = r_f20;
                    m60.component.object = obj;
                }
                m->component.parent = r_21_p;
                func_01B197B8(&arg62->component);
            }
            {
                /* DEBT(ORDER): Reserve v0 without emitting a load during particle setup. */
                asm volatile("" : "=r"(r_2));
                r_3 = (s32)D_01B1EB7C;
                r_5 = (s32)&D_01B05210[11];
                r_6 = (s32)&D_01B069D0;
                ((ComponentTransformNode *)r_5)->state = 1;
                m60.particle.object = (AnimationNode *)r_6;
                m60.particle.transform = (ComponentTransformNode *)r_5;
                m60.particle.resource = (AnimationPrograms *)r_3;
            }
            m->particle.index = 10;
            {
                r_4 = (s32)m;
                /* DEBT(ORDER): Set the argument before the parent and data stores. */
                asm("" : "+r"(r_4));
                m->particle.parent = &D_01B00FB0;
                m->particle.data = D_01B1EB50;
                func_01B1C790(&((Msg60 *)r_4)->particle);
            }
            {
                AnimationNode *particle = &D_01B061D0[0];
                ComponentTransformNode *transform = p5210;
                P6Node30 *target = (P6Node30 *)D_01B04610;
                P6Node30 *scale = &D_01B04DC0[1];
                m60.pwp.p8 = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                m->pwp.p4 = r_21_p;
                m->pwp.wC = 14;
                m60.pwp.p0 = target;
                func_01B17ED8(m);
                m94 = particle;
                func_01B1C8E8(&m94);
                m98 = particle;
                func_01B1C7E0(&m98);
                {
                    float f025;
                    r_2 = (s32)D_01B1EB7C_c62b;
                    f025 = 0.025f;
                    /* DEBT(ORDER): Load the scale and program table before setting the transform position. */
                    __asm__("" : "+f"(f025) : "r"(r_3), "r"(particle) : "memory");
                    *(void *volatile *)&transform->position = target;
                    r_3 = 2;
                    *(volatile float *)&scale->v.w = f025;
                    m60.particle.object = particle;
                    ((volatile AnimationNodeInit *)&m->particle)->parent = &D_01B00FB0; /* DEBT(FAKE): volatile cast steers store order */
                    m60.particle.transform = transform;
                    m60.particle.resource = (AnimationPrograms *)r_2;
                    m->particle.data = D_01B1EB50;
                    m->particle.index = r_3;
                }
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
            P6RotNode30 *rot;
            AnimationNode *particle;
            P6Node *f70;
            /* DEBT(REG): Retain the second scale in s7 through the first transform setup. */
            register P6Node30 *scale2 asm("$23");
            ComponentTransformNode *d30;
            AnimationNode *trail;
            u8 *eb50;
            ComponentTransformNode *xf6;
            ComponentTransformNode *baseNode;
            P6Node30 *position;
            P6RotNode30 *rot2;
            P6Node30 *scale3;
            ComponentTransformNode *transform;
            float f1;
            float f06;
            r_18_p = &D_01B04DC0[0];
            r_20_p = &D_01B05210[2];
            rot = &D_01B05180;
            particle = &D_01B061D0[2];
            baseNode = p5210;
            position = &D_01B04DC0[6];
            rot2 = &D_01B05150;
            scale3 = &D_01B04DC0[7];
            transform = &D_01B058A0;
            func_002DD0B0(&((P6Node30 *)r_18_p)->v, pos4610 + 0x20);
            r_19_p = (P6Node30 *)r_18_p + 4;
            f1 = 1.0f;
            f70 = &D_01B00F70;
            m = &m60;
            /* DEBT(ORDER): Prepare unit scale and the parent before the vector command. */
            asm("" : "+f"(f1), "+r"(f70));
            m60.p.p0 = r_19_p;
            f06 = 0.06f;
            {
                Msg60 *arg7a = m;
                /* DEBT(ORDER): Keep the parent live while forming the scale address. */
                asm("" : "+r"(r_19_p));
                /* DEBT(ORDER): Prepare the vector argument after the scale factor. */
                asm("" : "+r"(arg7a) : "f"(f06));
                m->p.p4 = f70;
                scale2 = (P6Node30 *)r_18_p + 11;
                func_01B17A08(arg7a);
            }
            *(float *)&((P6Node30 *)r_19_p)->v.x = f1;
            /* DEBT(ORDER): Form the second scale address after storing the first X component. */
            asm("" : "+r"(scale2));
            *(float *)&((P6Node30 *)r_19_p)->v.y = f1;
            *(float *)&((P6Node30 *)r_19_p)->v.z = f1;
            *(float *)&((P6Node30 *)r_19_p)->v.w = f06;
            (&m60.p)->p0 = rot;
            m->p.p4 = f70;
            func_01B18B00(m);
            {
                s32 y;
                s32 z;
                u32 halfTurn = 0x8000u;
                r_3 = (s32)&D_01B05120_c52y;
                r_4 = (s32)&D_01B05120_c52z;
                /* DEBT(ORDER): Materialize the Y address before reading the rotation. */
                asm("" : "+r"(r_3));
                /* DEBT(ORDER): Form the Z address before the Y load. */
                asm("" : "+r"(r_4));
                y = *(volatile s32 *)&((P6RotNode30 *)r_3)->v.y;
                z = ((P6RotNode30 *)r_4)->v.z;
                r_4 = *(volatile s32 *)&p5120->v.x;
                m60.component.object = r_20_p;
                *(volatile s32 *)&rot->v.x = r_4;
                *(volatile s32 *)&rot->v.y = (s32)((u32)y + halfTurn);
                *(volatile s32 *)&rot->v.z = z;
            }
            d30 = &D_01B00D30;
            /* DEBT(ORDER): Publish the scale pointer before setting componentData. */
            ((volatile ComponentTransformInit *)&m60.component)->scale = r_19_p;
            m->component.componentData = d30;
            trail = particle + 1;
            m->component.parent = f70;
            m60.component.position = r_18_p;
            m60.component.rotation = rot;
            xf6 = &D_01B059F0;
            func_01B197B8(&m->component);
            {
                AnimationPrograms *programs = D_01B1EB7C;
                r_2 = 6;
                eb50 = D_01B1EB50;
                m60.particle.resource = programs;
                m->particle.index = r_2;
                ((ComponentTransformNode *)r_20_p)->state = 1;
                m60.particle.object = particle;
                m->particle.parent = &D_01B00FB0;
                m60.particle.transform = r_20_p;
                m->particle.data = eb50;
            }
            func_01B1C790(&m->particle);
            m60.p.p0 = scale2;
            m->p.p4 = f70;
            func_01B17A08(m);
            /* DEBT(ORDER): Set the object and uniform scale before the three axis stores. */
            m60.component.object = xf6;
            *(volatile float *)&scale2->v.w = f06;
            m->component.componentData = d30;
            m60.component.scale = scale2;
            scale2->v.y = f1;
            scale2->v.z = f1;
            scale2->v.x = f1;
            m->component.parent = f70;
            m60.component.position = pos4610;
            m->component.rotation = D_01B00D00;
            func_01B197B8(&m->component);
            {
                AnimationPrograms *programs = D_01B1EB7C;
                r_4 = (s32)&D_01B065D0;
                r_5 = (s32)xf6;
                /* DEBT(ORDER): Prepare the transform address before finishing the slot address. */
                asm("" : "+r"(programs) : "r"(r_5));
                /* DEBT(ORDER): Write the object before the transform and program index. */
                ((volatile AnimationNodeInit *)&m60.particle)->object = (AnimationNode *)r_4;
                m60.particle.resource = programs;
                ((volatile AnimationNodeInit *)&m60.particle)->transform = (ComponentTransformNode *)r_5;
                m->particle.index = 3;
                ((ComponentTransformNode *)r_5)->state = 1;
                m->particle.data = eb50;
                m->particle.parent = &D_01B00FB0;
            }
            func_01B1C790(&m->particle);
            m60.p.p8 = &D_01B04C80[0];
            r_21_p = &D_01B04650;
            m60.p.p0 = r_21_p;
            m->p.p4 = f70;
            func_01B11F30(m);
            func_002DD0B0(((PositionTransition *)r_21_p)->position, p5210->matrix[3]);
            {
                P6Node *parent = &D_01B00FB0;

                baseNode->position = r_21_p;
                /* DEBT(ORDER): Store the transition step before setting the fade object. */
                *(volatile float *)&((PositionTransition *)r_21_p)->step = 0.35f;
                m60.w.p0 = p44f0;
                m->w.w8 = 0xFF;
                m->p.p4 = parent;
            }
            func_01B0F810(m);
            {
                P6Node30 *trailPosition = position;
                m60.p.p0 = trailPosition;
            }
            m->p.p4 = f70;
            func_01B17A08(m);
            {
                float five = 5.0f;
                P6RotNode30 *angle;
                Msg60 *arg981;
                r_3 = (s32)position;
                /* DEBT(ORDER): Keep the offset and position live while reserving v0 for rotation setup. */
                asm("" : "+r"(r_3) : "f"(five) : "$2");
                *(volatile float *)&((P6Node30 *)r_3)->v.x = 0.0f;
                angle = &D_01B05150_c52;
                *(volatile float *)&((P6Node30 *)r_3)->v.z = five;
                arg981 = m;
                *(volatile float *)&((P6Node30 *)r_3)->v.y = 0.0f;
                *(volatile float *)&((P6Node30 *)r_3)->v.w = f1;
                *(void**)&m60.p.p0 = angle;
                m->p.p4 = f70;
                func_01B18B00(arg981);
            }
            {
                r_6 = (s32)&D_01B05150_c52b;
                r_2 = 0x4000;
                r_4 = (s32)m;

                ((P6RotNode30 *)r_6)->v.x = r_2;
                /* DEBT(ORDER): Block v1 before the Y zero store so v0 forms the scale address in place. */
                asm("" : "+m"(((P6RotNode30 *)r_6)->v.y) : "r"(r_4) : "$3");
                *(volatile s32 *)&((P6RotNode30 *)r_6)->v.y = 0;
                ((P6RotNode30 *)r_6)->v.z = 0;
                r_2 = (s32)&D_01B04DC0_c52[7];
                *(P6Node30 *volatile *)&m60.p.p0 = (P6Node30 *)r_2;
                m->p.p4 = f70;
                func_01B17A08((void *)r_4);
            }
            {
                ComponentTransformNode *source;
                P6Node30 *trailScale;

                source = p5360;
                trailScale = scale3;
                m60.component.componentData = source;
                *(volatile float *)&trailScale->v.w = 1.08f;
                m60.component.position = position;
                m60.component.rotation = rot2;
                m60.component.scale = trailScale;
                trailScale->v.y = f1;
                trailScale->v.z = f1;
                (&m60.component)->object = transform;
                *(volatile float *)&trailScale->v.x = f1;
                (&m->component)->parent = f70;
            }
            func_01B197B8(&m->component);
            {
                /* DEBT(ORDER): Keep the trail activation, resource, transform, data,
                 * index, object, and parent stores in exact retail order. */
                AnimationNodeInit *msg = &m60.particle;
                int idx7 = 7;
                *(volatile u8 *)&transform->state = 1;
                ((volatile AnimationNodeInit *)&m60.particle)->resource = D_01B1EB7C; /* DEBT(FAKE): volatile cast steers store order */
                m60.particle.transform = transform;
                msg->data = eb50;
                m->particle.index = idx7;
                m60.particle.object = trail;
                m->particle.parent = &D_01B00FB0;
            }
            func_01B1C790(&m->particle);
            trail->pE0 = D_01B009C0;
            (&m60.w)->p0 = trail;
            (&m->w)->w4 = 0x21;
            func_01B1C6B0(m);
            asm("" : "+m"(m60.w.p0) : "X"(p0ca0_93) : "$17", "$18");
            {
                JointAttachment *joint = &D_01B046B0[0];
                PositionLink *link = D_01B04570;
                PositionLinkOwner *owner = &D_01B04510;
                u8 *pool = D_01B011D0;
                u8 *p970 = D_01B00970;
                u8 *pos52 = D_01B00CA0;
                u8 *scl52 = D_01B00CD0;
                u8 *rot52 = D_01B00D00;
                /* DEBT(ORDER): Prepare all three component addresses before writing the joint command. */
                asm("" : "+r"(pos52), "+r"(scl52), "+r"(rot52) : : "$4");
                m->joint.position = pos52;
                m->joint.rotation = rot52;
                (&m->joint)->scale = scl52;
                *(ComponentTransformNode**)&m60.joint.object = (ComponentTransformNode *)&joint->transform.node;
                (&m->joint)->parent = f70;
                func_01B1B070(&m->joint);
                /* DEBT(ORDER): Store the weapon handle before clearing its joint index. */
                ((volatile JointAttachment *)joint)->transform.character = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                (&m->p)->p4 = f70;
                m60.p.p8 = r_21_p;
                ((volatile JointAttachment *)joint)->transform.joint = 0;
                m60.p.p0 = link;
                m60.p.pC = 0;
                func_01B11CE0(m);
                link->values[0] = 30.0f;
                link->values[1] = f1;
                link->values[2] = 2.0f;
                func_00282060(pool, 2, 0x80);
                {
                    P6Node *fb0_52 = &D_01B00FB0;
                    u8 *p4610_52 = pos4610;
                    /* DEBT(ORDER): Keep the parent and position ready while preparing the attachment. */
                    asm("" : "+r"(fb0_52), "+r"(p4610_52) : : "$3", "$4", "$5");
                    m->p.p4 = fb0_52;
                    m60.p.p8 = link;
                    m60.p.pC = p4610_52;
                }
                m60.p.p10 = pool;
                m60.p.p14 = p970;
                m60.p.p18 = joint;
                m60.p.p0 = owner;
                func_01B119D8(m);
                D_01B0ACA8.state = 400;
                owner->flags34 |= 0x18;
                owner->flags54 |= 1;
            }
            s8->state = 40;
        }
        break;

    case 40:
        if (func_002D0570(2) == 0 && D_01B04650.progress >= 1.0f) {
            Msg60 *command;
            ComponentTransformNode *xf = p5360;
            AnimationNode *particle = &D_01B061D0[0];
            P6Node *f70;
            SceneTranslation *c30;
            PositionLinkOwner *owner = &D_01B04510;

            m9C = particle;
            /* DEBT(ORDER): Materialize xf in s7 before the first release call and keep &m9C in its delay slot. */
            asm("" : "+r"(xf), "+m"(m9C) : : "$4");
            func_01B1C8E8(&m9C);
            /* DEBT(ORDER): Load 0.5f into f20 after the first release call without hoisting attachment or f70. */
            asm volatile("" : "=f"(r_f20) : "0"(0.5f));
            mA0 = particle;
            func_01B1C7E0(&mA0);
            particle++;
            r_18_p = &D_01B046B0[1];
            f70 = &D_01B00F70;
            command = &m60;
            m60.joint.object = &((JointAttachment *)r_18_p)->transform.node;
            (&command->joint)->position = D_01B00CA0;
            (&command->joint)->rotation = D_01B00D00;
            (&command->joint)->scale = D_01B00CD0;
            (&command->joint)->parent = f70;
            func_01B1B070(&command->joint);
            ((JointAttachment *)r_18_p)->transform.joint = 0x72;
            ((JointAttachment *)r_18_p)->transform.character = p4b90->chr;
            m60.translation.object = p4cd0;
            (&command->translation)->parent = f70;
            m60.translation.source = &((JointAttachment *)r_18_p)->transform.node;
            func_01B18468(&command->translation);
            *(float *)&p4cd0->translation[1] = 5.0f;
            /* DEBT(ORDER): Keep the joint pointer in s2 until the first translation call. */
            asm("" : "+r"(r_18_p));
            r_18_p = (JointAttachment *)r_18_p - 1;
            ((SceneTranslationInit *)&m60.translation)->source = &((JointAttachment *)r_18_p)->transform.node;
            *(float *)&p4cd0->translation[0] = r_f20;
            c30 = &D_01B04C30;
            *(float *)&p4cd0->translation[2] = 0.0f;
            r_20_p = D_01B04570;
            (&m60.translation)->object = c30;
            {
                /* DEBT(REG): Stage the parent in a0 to leave the link calculation in the
                 * call delay slot. Retail still uses s5 directly for this store. */
                P6Node *parent = f70;
                (&command->translation)->parent = parent;
            }
            r_19_p = &D_01B04570[1];
            func_01B18468(&command->translation);
            c30->translation[1] = 0.0f;
            *(float *)&c30->translation[0] = 50.0f;
            *(s32 *)&c30->translation[2] = 0;
            (&command->p)->p4 = f70;
            m60.p.p8 = c30;
            m60.p.p0 = r_19_p;
            m60.p.pC = r_20_p;
            func_01B11CE0(command);
            {
                P6RotNode30 *rotation = p5120;
                P6Node30 *sc;
                int flag;
                ((PositionLink *)r_19_p)->values[0] = 120.0f;
                ((PositionLink *)r_19_p)->values[1] = r_f20;
                ((PositionLink *)r_19_p)->values[2] = 60.0f;
                sc = (P6Node30 *)xf->scale;
                sc->v.w = 0.126f;
                owner->position = r_19_p;
                flag = D_01B00964;
                xf->position = c30 + 1;
                xf->rotation = rotation;
                ((PositionLink *)r_20_p)->source = p4cd0;
                m60.b.b5 = flag;
                m60.b.p0 = xf;
                func_01B19840(command);
            }
            m60.particle.object = particle;
            (&command->particle)->parent = &D_01B00FB0;
            (&m60.particle)->transform = xf;
            (&m60.particle)->resource = D_01B1EB7C;
            (&command->particle)->data = D_01B1EB50;
            (&command->particle)->index = 4;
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
            struct Oef2Hdr *header;
            D_01B0ACA8.state = 700;
            op_et_bindeff(p4b90->chr);
            func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00960, 5, 0));
            header = D_01B00960;
            {
                ResourceNodeInit *message = &m60.resource;
                int index = 2;
                r_5 = (s32)&D_01B04C80[0];
                r_17_1 = &D_01B0AB50[2];
                message->parent = &D_01B00F70;
                message->source = &D_01B00D30;
                (&m60.resource)->target = (void *)r_5;
                (&m60.resource)->resource = header;
                message->index = index;
                message->object = r_17_1;
                func_01B1BF20(message);
            }
            m60.countdown.object = r_17_1;
            m60.countdown.frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 71:
        if (s8->stateFrames >= 54) {
            Msg60 *initial = &m60;
            m60.p.p4 = 0;
            m60.p.p0 = p4b90;
            func_01B13808(initial);
            asm("" : "+r"(initial));
            {
                Msg60 *m = &m60;
                m60.w.p0 = p4b90;
                m->w.w4 = 1;
                func_01B13728(m);
                m60.p.p0 = p5090;
                m->p.p4 = &D_01B00F70;
                func_01B17A08(m);
                (&m->component)->parent = &D_01B00F70;
                p5090->v.w = 0.060000002f;
                (&m->component)->componentData = &D_01B00D30;
                m60.component.position = p4cd0;
                m60.component.rotation = p5120;
                p5090->v.x = 1.0f;
                p5090->v.y = 1.0f;
                p5090->v.z = 1.0f;
                m60.component.scale = p5090;
                m60.component.object = p5f30;
                func_01B197B8(&m->component);
                {
                    int index;
                    AnimationPrograms *programs;
                    AnimationNode *node = slot7;
                    /* DEBT(FAKE): Keep slot7 rematerialized in a0. */
                    asm("" : : "r"(p5f30));
                    programs = D_01B1EB7C;
                    p5f30->state = 1;
                    m60.particle.object = node;
                    m->particle.parent = &D_01B00FB0;
                    m60.particle.transform = p5f30;
                    m60.particle.resource = programs;
                    index = 9;
                    m->particle.data = D_01B1EB50;
                    m->particle.index = index;
                }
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
        {
            P6Node30 *p73 = &D_01B04DC0[9];
            p73->v.z -= s8->zStep;
        }
        if (s8->stateFrames >= 116) {
            int next = 20;
            s8->stateFrames = 0;
            s8->state = next;
        }
        break;

    case 20: {
        Msg60 *m = &m60;
        m60.w.p0 = p4af0;
        m->w.w4 = 0xDE;
        func_01B13B50(m);
    }
        D_01B0ACA8.state = 170;
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 21:
        if (s8->stateFrames >= 2) {
            Msg60 *c1 = &m60;
            m60.p.p0 = p62d0;
            m60.p.p4 = 0;
            /* DEBT(ORDER): Keep &m60 in a0 after the p0 store instead of hoisting s0. */
            asm("" : "+r"(c1) : "m"(m60.p.p0));
            func_01B1C6E8(c1);
            {
                m60.p.p4 = 0;
                m60.p.p0 = slot3;
                func_01B1C6E8(&m60);
            }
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
            {
                Msg60 *command = &m60;
                m60.w.p0 = p62d0;
                (&command->w)->w4 = 1;
                func_01B1C6E8(command);
                m60.w.p0 = slot3;
                (&command->w)->w4 = 1;
                func_01B1C6E8(command);
            }
            func_001CE050(D_01B00B84, 0xB1);
            s8->state++;
        }
        break;

    case 102:
        if (s8->stateFrames >= 12) {
            SceneTranslation *c80 = &D_01B04C80[0];
            Msg60 *command = &m60;
            DirectionalSpriteEmitter *emitter;
            ResourceNode *effect;
            P6Node *owner = &D_01B00FB0;
            command->emitter.parent = owner;
            r_5 = (s32)p5600->matrix[2];
            r_3 = (s32)&c80->node.v;
            emitter = &D_01B06AD0;
            m60.emitter.object = emitter;
            m60.emitter.origin = (void *)r_3;
            m60.emitter.velocity = (void *)r_5;
            m60.emitter.storage = 0;
            m60.emitter.capacity = 0;
            m60.emitter.stride = 0;
            func_01B0FEF8(&command->emitter);
            emitter->anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            *(ShapeAnimation *volatile *)&emitter->anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            {
                float black;
                s32 one;
                r_f0 = 180.0f;
                black = 0.0f;
                one = 1;
                f128 = 128.0f;
                /* DEBT(ORDER): Load the three channel values before writing the transition. */
                asm("" : "+f"(r_f0), "+f"(black), "+f"(f128));
                *(volatile float *)&p4a30->current.r = r_f0;
                *(volatile float *)&p4a30->target.r = black;
                *(volatile float *)&p4a30->target.a = f128;
                m60.color.transition = p4a30;
                ((volatile ColorTransitionMessage *)&command->color)->step = 1.0f / 30.0f; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ColorTransitionMessage *)&command->color)->repetitions = one; /* DEBT(FAKE): volatile cast steers store order */
                *(volatile float *)&p4a30->current.b = r_f0;
                *(volatile float *)&p4a30->current.g = r_f0;
                *(volatile float *)&p4a30->current.a = f128;
                /* DEBT(ORDER): Finish the alpha store before reusing black. */
                asm("" : "+f"(black) : "m"(p4a30->current.a));
                p4a30->target.g = black;
                p4a30->target.b = black;
            }
            func_01B12B70(&command->color);
            {
                r_5 = 3;
                command->resource.parent = &D_01B00F70;
                command->resource.source = &D_01B00D30;
                m60.resource.target = c80;
                m60.resource.resource = D_01B00960;
                command->resource.index = r_5;
                effect = &D_01B0AB50[3];
                m60.resource.object = effect;
            }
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

    case 104: {
        int beforeTransition;
        P6Node30 *position = &D_01B04DC0[9];
        float step = s8->yStep;
        int frames = s8->stateFrames;
        float z = position->v.z;
        float y = position->v.y;

        beforeTransition = frames < 30;
        position->v.y = y + step;
        position->v.z = z - s8->zStep;
        if (!beforeTransition) {
            s8->state = 90;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    }

    case 80: {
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
    }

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
        /* DEBT(ORDER): Keep the particle pointer live across release argument setup. */
        asm("" : : "r"(p62d0));
        func_01B1C7E0(&mA8);
        mAC = slot7;
        func_01B1C8E8(&mAC);
        mB0 = slot7;
        func_01B1C7E0(&mB0);
        mB4 = &D_01B061D0[4];
        func_01B1C8E8(&mB4);
        mB8 = &D_01B061D0[4];
        func_01B1C7E0(&mB8);
        mBC = &D_01B04510;
        func_01B11C78(&mBC);
        mC0 = &D_01B04510;
        func_01B11A98(&mC0);
        D_01B00FF0.v.x = 0.0f;
        D_01B00FF0.v.y = 0.0f;
        D_01B00FF0.v.z = 30.0f;
        func_001CE050(D_01B00B90, 0xDF);
        Ch_MotionSetHokan(p4af0->chr, 0);
        mC4 = p4af0;
        func_01B13648(&mC4);
        {
            P6Node30 *position = &D_01B04DC0[9];
            position->v.x = -10.0f;
            position->v.z = -60.0f;
            p51b0->v.x = 0;
            position->v.y = 0.0f;
            position->v.w = 1.0f;
        }
        func_001CE050(D_01B00B84, 0xB3);
        Ch_MotionSetHokan(p4b90->chr, 0);
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 92:
        if (s8->stateFrames >= 32) {
            u8 *rotation;
            ComponentTransformNode *componentData;
            s32 i;
            s32 *jointIds;
            P6Node30 *scale = &D_01B04DC0[8];
            Msg60 *initial = &m60;
            m60.p.p0 = scale;
            initial->p.p4 = &D_01B00F70;
            func_01B17A08(initial);
            componentData = &D_01B00D30;
            jointIds = D_01B00B78;
            rotation = D_01B00D00;
            scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            scale->v.y = 1.0f;
            scale->v.x = 1.0f;
            for (i = 0; i < 2; i++) {
                Msg60 *command = &m60;
                P6Node30 *position = &D_01B04DC0[12 + i];
                ComponentTransformNode *transform = &D_01B05210[8 + i];
                m60.p.p0 = position;
                command->p.p4 = &D_01B00F70;
                func_01B17A08(command);
                m60.wp.p8 = &position->v;
                m60.wp.w4 = *jointIds;
                m60.wp.p0 = p4b90;
                func_01B13AA8(command);
                position->v.w = 1.0f;
                m60.component.object = transform;
                m60.component.position = position;
                command->component.parent = &D_01B00F70;
                command->component.componentData = componentData;
                command->component.rotation = rotation;
                m60.component.scale = scale;
                func_01B197B8(&command->component);
                {
                    void *owner = &D_01B00FB0;
                    u8 *data = D_01B1EB50;
                    {
                        r_2 = 1;
                        *(u8 *)&transform->state = r_2;
                    }
                    *(AnimationNode**)&m60.particle.object = &D_01B061D0[5 + i];
                    *(ComponentTransformNode**)&m60.particle.transform = transform;
                    *(AnimationPrograms**)&m60.particle.resource = D_01B1EB7C;
                    command->particle.parent = owner;
                    command->particle.data = data;
                    (&command->particle)->index = 5;
                }
                func_01B1C790(&command->particle);
                jointIds++;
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
                void *parent;
                r_5 = (s32)p5210;
                parent = &D_01B00F70;
                r_6 = 5;
                r_7 = (s32)D_01B00960;

                /* DEBT(ORDER): Prepare the message base before consuming the table pointer. */
                asm("" : "+r"(r_7) : "r"(message));
                /* DEBT(ORDER): Prepare parent and source together after the resource load. */
                asm("" : "+r"(parent) : "r"(r_7), "r"(r_5));
                message->parent = parent;
                m60.resource.source = (void *)r_5;
                message->target = p0ca0_93;
                m60.resource.resource = (struct Oef2Hdr *)r_7;
                r_17_1 = &D_01B0AB50[5];
                message->object = r_17_1;
                message->index = r_6;
                func_01B1BF20(message);
            }
            (&command->countdown)->object = r_17_1;
            m60.countdown.frames = 0;
            func_01B1BEE8(&command->countdown);
            s8->state++;
        }
        break;

    case 94:
        if (s8->stateFrames >= 60) {
            float height = 2.5f;
            AnimationNodeInit *message = &m60.particle;
            /* DEBT(REG): Hold the animation table in t0 through the object and parent stores. */
            register AnimationPrograms *programs asm("$8") = D_01B1EB7C;
            r_7 = 8;
            r_18_p = p5210;
            r_5 = (s32)D_01B1EB50;
            r_6 = (s32)&D_01B061D0[0];
            r_2 = (s32)&D_01B04DC0[1];
            r_f1_1 = 0.122499995f;

            p4cd0->translation[1] = height;
            ((P6Node30 *)r_2)->v.w = r_f1_1;
            ((P6Node30 *)r_2)->v.z = 1.0f;
            m60.particle.object = (AnimationNode *)r_6;
            message->parent = &D_01B00FB0;
            m60.particle.resource = programs;
            message->data = (u8 *)r_5;
            message->index = r_7;
            /* DEBT(ORDER): Commit the program index before attaching the translated position. */
            asm("" : "+m"(message->index));
            /* DEBT(ORDER): Store the position before the X size in the animation setup. */
            ((volatile ComponentTransformNode *)r_18_p)->position = p4cd0;
            ((P6Node30 *)r_2)->v.y = 1.0f;
            *(volatile float *)&((P6Node30 *)r_2)->v.x = 1.0f;
            m60.particle.transform = r_18_p;
            func_01B1C790(message);
            {
                ResourceNodeInit *message = &m60.resource;
                r_6 = (s32)*(struct Oef2Hdr *volatile *)&D_01B00960; /* DEBT(FAKE): volatile read steers load order */
                r_5 = 4;
                r_17_1 = &D_01B0AB50[4];
                *(void *volatile *)&message->parent = &D_01B00F70;
                m60.resource.source = r_18_p;
                message->target = D_01B00CA0;
                m60.resource.resource = (struct Oef2Hdr *)r_6;
                /* DEBT(ORDER): Finish the header store before preparing the resource call. */
                asm("" : "+m"(m60.resource.resource));
                message->index = r_5;
                m60.resource.object = r_17_1;
                func_01B1BF20(message);
            }
            m60.countdown.object = r_17_1;
            m60.countdown.frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 95:
        if (s8->stateFrames >= 100) {
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            {
                LightFadeWithThreshold *fade = &m60.lightThreshold;
                (&m60.light)->mode = 0;
                fade->fade.object = &D_01B04970;
                fade->fade.rate = 0.05f;
                fade->endThreshold = 1.0f;
                func_01B16F60(fade);
            }
            s8->state++;
        }
        break;

    case 96:
        if (s8->stateFrames >= 125) {
            s8->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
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
        float *position;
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
        position = vec40;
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
        {
            P5Args *message = &m60.character;
            m60.character.c = p4b90;
            message->a[0].fp = position;
            func_01B13D80(&m60.character);
            message->a[0].fp = position;
            m60.character.c = p4b90;
            func_01B13AE0(&m60.character);
        }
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
