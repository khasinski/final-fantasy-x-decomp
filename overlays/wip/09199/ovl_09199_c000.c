#include "../../particle_tracker.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../color_and_scalar_fade.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_translation.h"
#include "../../scene_controller_state.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x0C];
    s32 w28;        /* 0x28 */
    s32 w2C;        /* 0x2C */
} ObjC000;

/* The task unlink callback splices these two links and resets both to self. */
typedef struct SceneTaskLink {
    u32 field00;
    struct SceneTaskLink *next;
    struct SceneTaskLink *prev;
} SceneTaskLink;

typedef struct {
    SceneTaskLink *task;
    ObjC000 *obj;
} ArgC000;

typedef struct {
    u8 pad00[0x20];
    float vec20[4];
} Node30;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850;
extern s32 D_01B00854;
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B00904;
extern u8 D_01B00A20[];
extern u8 D_01B00A50[];
extern u8 D_01B00AB0[];
extern P6Node D_01B00CF0;
extern ParticleNode D_01B00D30;
struct Pool;
extern struct Pool D_01B00D70;
extern struct Pool D_01B01FD0;
extern ParticleNode D_01B05120;
extern ParticleNode D_01B05180;
extern LinkedEffectNode D_01B051E0[2];
extern ParticleTracker D_01B05280;
extern ParticleTracker D_01B052C0;
extern u8 D_01B05440[];
extern SceneCharacterTransform D_01B06BD0;
extern ModelLight D_01B06D30;
extern u8 D_01B06DF0[];
extern ColorAndScalarTarget D_01B06E30;
extern ColorTransition D_01B06F30;
extern P5Chr D_01B06FF0;
extern P5Chr D_01B07090;
extern SceneTranslation D_01B07130[2];
extern Node30 D_01B07270[9];
extern u8 D_01B07750[];
extern ComponentTransformNode D_01B077B0[6];
extern AnimationNode D_01B08CB0[6];
extern ResourceNode D_01B09AB0[5];
extern SceneControllerState D_01B09BC8; /* Updated by func_01B0A908. */
extern SceneControllerState D_01B09DC0; /* Updated by func_01B0A628. */
extern SceneControllerState D_01B09DF8; /* Updated by func_01B0AE08. */
extern SceneControllerState D_01B09E40; /* Updated by func_01B0B098. */
extern u8 D_01B1C130[];
extern void *D_01B1C15C;

extern void func_0014D3F0(s32, s32, s32);
extern s32 MsGetSummonerNum(s32);
extern void func_00282060(struct Pool *, u8, u8);
extern s32 func_002B49A0(void *, s32, s32);
extern void func_002DD0B0(void *, void *);

extern void func_01B0AFE8(void *, void *, void *, void *, void *, void *);
extern void func_01B0DC20(ParticleTrackerInit *);
extern void func_01B0DCA0(void *);
extern void func_01B0DDC8(void *);
extern void func_01B0DE30(void *);
extern void func_01B0F7F8(ParticleNodeInit *);
extern void func_01B0F8B8(void *);
extern void func_01B0FAA0(void *);
extern void func_01B0FB08(LinkedEffectInit *);
extern void func_01B0FB78(LinkedEffectNode **);
extern void func_01B0FCC8(LinkedEffectNode **);
extern void func_01B0FD50(void *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void func_01B10410(ColorAndScalarFade *);
extern void func_01B10498(void *);
extern void func_01B10690(ColorTransitionMessage *);
extern void func_01B106E0(ColorTransitionMessage *);
typedef struct {
    P5Chr *object;
    s32 bone;
    float *position;
} BonePositionMessage;

extern void func_01B11618(BonePositionMessage *);
extern void func_01B11B20(CharacterNodeInit *);
extern void func_01B11BC0(P5Chr **);
extern void func_01B11CC8(P5Chr **);
extern void func_01B148C0(ModelLightInit *);
extern void func_01B149F0(void *);

extern void func_01B14AD0(LightFadeWithThreshold *);
extern void func_01B15578(void *);
extern void func_01B15A48(SceneTranslationInit *);

extern void func_01B16D98(ComponentTransformInit *);
extern void func_01B16DE8(void *);
extern void func_01B16E90(void *);
extern void func_01B18650(TransformNodeInit *);
extern void func_01B194C8(ResourceCountdown *);
extern void func_01B19500(ResourceNodeInit *);
extern void func_01B19D70(AnimationNodeInit *);
extern void func_01B19DC0(void *);
extern void func_01B19EC8(void *);
extern void func_01B1ADC8(SceneTaskLink **);

typedef union {
    ParticleNodeInit particle;
    ParticleTrackerInit tracker;
    ComponentTransformInit transform;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
    } p;
    CharacterNodeInit character;
    BonePositionMessage bonePosition;
    ColorTransitionMessage color;
    ColorAndScalarFade colorFade;
    ModelLightInit lightInit;
    LightFadeWithThreshold lightFade;
    struct {
        void *p0;
        s32 w4;
        float f8;
        float fC;
    } d8;
    SceneTranslationInit translation;
    LinkedEffectInit linked;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    AnimationNodeInit animation;
    struct {
        u8 pad00[0x10];
        TransformNodeInit message;
    } m60;
} Msg50;

void func_01B0C000(ArgC000 *arg)
{
    u8 pad00[0x50];
    Msg50 m50;
    void *m80;
    void *m84;
    void *m88;
    void *m8C;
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
    LinkedEffectNode *mD8;
    LinkedEffectNode *mDC;
    LinkedEffectNode *mE0;
    LinkedEffectNode *mE4;
    P5Chr *mE8;
    P5Chr *mEC;
    SceneTaskLink *taskToUnlink;
    Node30 *center = &D_01B07270[4];
    Node30 *p73c0 = center + 3;
    Node30 *p7270 = center - 4;
    ModelLight *p6d30 = &D_01B06D30;
    ColorAndScalarTarget *p6e30 = &D_01B06E30;
    ColorTransition *p6f30 = &D_01B06F30;
    SceneCharacterTransform *p6bd0 = &D_01B06BD0;
    P5Chr *p7090 = &D_01B07090;
    SceneTranslation *p7130 = &D_01B07130[0];
    SceneTranslation *p7180 = &D_01B07130[1];
    ParticleTracker *p5280 = &D_01B05280;
    Node30 *p72a0 = center - 3;
    Node30 *p72d0 = center - 2;
    Node30 *p7300 = center - 1;
    Node30 *p7360 = center + 1;
    Node30 *p7390 = center + 2;
    Node30 *p73f0 = center + 4;
    ComponentTransformNode *p77b0 = &D_01B077B0[0];
    ComponentTransformNode *p7900 = &D_01B077B0[1];
    AnimationNode *p8cb0 = &D_01B08CB0[0];
    ComponentTransformNode *p7ba0 = &D_01B077B0[3];
    ComponentTransformNode *p7cf0 = &D_01B077B0[4];
    ParticleNode *p5120 = &D_01B05120;
    ParticleNode *p5180 = &D_01B05180;
    LinkedEffectNode *p51e0 = &D_01B051E0[0];
    LinkedEffectNode *p5230 = &D_01B051E0[1];
    ParticleTracker *p52c0 = &D_01B052C0;
    P5Chr *p6ff0 = &D_01B06FF0;
    ComponentTransformNode *p7a50 = &D_01B077B0[2];
    ComponentTransformNode *p7e40 = &D_01B077B0[5];
    AnimationNode *p8eb0 = &D_01B08CB0[2];
    AnimationNode *p8fb0 = &D_01B08CB0[3];
    AnimationNode *p90b0 = &D_01B08CB0[4];
    AnimationNode *p91b0 = &D_01B08CB0[5];
    u8 *p5440 = D_01B05440;
    u8 *p860 = D_01B00860;
    u8 *p8b0 = D_01B008B0;
    struct Pool *pool70 = &D_01B00D70;
    struct Pool *pool1fd0 = &D_01B01FD0;
    u8 *p6df0 = D_01B06DF0;
    ObjC000 *s7 = arg->obj;

retry:
    switch (s7->state) {
    case 0: {
        Msg50 *m;
        if (MsGetSummonerNum(D_01B00904) == 0xFF) {
            m = &m50;
            m->character.parent = &D_01B00CF0;
            m->character.characterId = 1;
            m50.character.object = p6ff0;
            m50.character.flags = 0;
            func_01B11B20(&m->character);
        } else {
            s32 v = MsGetSummonerNum(D_01B00904);
            m = &m50;
            m->character.parent = &D_01B00CF0;
            m50.character.characterId = v;
            m50.character.object = p6ff0;
            m50.character.flags = 0;
            func_01B11B20(&m->character);
        }
        m50.lightInit.object = p6d30;
        m->lightInit.parent = (struct P6Node *)&D_01B00D30;
        func_01B148C0(&m->lightInit);
        p6d30->factors[3] = 0.3f;
        p6d30->factors[2] = 0.3f;
        p6d30->factors[1] = 0.3f;
        p6d30->factors[0] = 0.3f;
        p6d30->color[2] = 0.3f;
        p6d30->color[1] = 0.3f;
        p6d30->color[0] = 0.3f;
        m->d8.f8 = 0.02f;
        m50.d8.p0 = p6d30;
        m50.d8.w4 = 0;
        func_01B149F0(m);
        m->p.p4 = &D_01B00CF0;
        m50.p.p0 = p6df0;
        m50.p.p8 = p5440;
        func_01B0DE30(m);
        {
            TransformNodeInit *message = &m50.m60.message;
            m->m60.message.rotation = D_01B07750;
            m50.m60.message.position = D_01B00A20;
            message->scale = D_01B00A50;
            message->parent = &D_01B00CF0;
            m50.m60.message.object = &p6bd0->node;
            func_01B18650(message);
        }
        p6bd0->character = p7090->chr;
        /* Typed store, outside the union alias set. */
        ((SceneTranslationInit *)m)->parent = &D_01B00CF0;
        p6bd0->joint = 114;
        m50.translation.source = &p6bd0->node;
        m50.translation.object = p7130;
        func_01B15A48(&m->translation);
        p7130->translation[0] = -0.05f;
        p7130->translation[1] = 3.8f;
        p7130->translation[2] = -0.1f;
        ((SceneTranslationInit *)m)->parent = &D_01B00CF0;
        m50.translation.object = p7180;
        m50.translation.source = &p6bd0->node;
        func_01B15A48(&m->translation);
        p7180->translation[2] = -0.1f;
        p7180->translation[0] = -0.55f;
        p7180->translation[1] = 15.0f;
        m50.linked.parent = &D_01B00CF0;
        m50.linked.node = p51e0;
        m50.linked.source = p6df0;
        m50.linked.link = 0;
        func_01B0FB08(&m->linked);
        m->linked.parent = &D_01B00CF0;
        m50.linked.node = p5230;
        m50.linked.source = p7180;
        m50.linked.link = p51e0;
        func_01B0FB08(&m->linked);
        func_00282060(pool70, 1, 96);
        func_00282060(pool1fd0, 4, 64);
        m->particle.parent = &D_01B00D30;
        m50.particle.node = p5120;
        m50.particle.p4C = p5230;
        m50.particle.p44 = p7130;
        m50.particle.pool = pool70;
        m50.particle.p40 = p860;
        m50.particle.p48 = p6bd0;
        func_01B0F7F8(&m->particle);
        m->particle.parent = &D_01B00D30;
        m50.particle.node = p5180;
        m50.particle.p4C = p5230;
        m50.particle.p44 = p7130;
        m50.particle.pool = pool1fd0;
        m50.particle.p40 = p8b0;
        m50.particle.p48 = p6bd0;
        func_01B0F7F8(&m->particle);
        m->tracker.parent = &D_01B00D30;
        m50.tracker.node = p5280;
        m50.tracker.particle = p5120;
        func_01B0DC20(&m->tracker);
        m->tracker.parent = &D_01B00D30;
        m50.tracker.node = p52c0;
        m50.tracker.particle = p5120;
        func_01B0DC20(&m->tracker);
        func_01B0AFE8(&D_01B09DF8, p5120, p5180, p51e0, p5230, p5280);
        m->resource.index = 0;
        m->resource.parent = &D_01B00CF0;
        m->resource.source = D_01B00AB0;
        m50.resource.resource = D_01B00848;
        m50.resource.object = &D_01B09AB0[0];
        m50.resource.target = center;
        func_01B19500(&m->resource);
        m50.countdown.object = &D_01B09AB0[0];
        m50.countdown.frames = 0;
        func_01B194C8(&m->countdown);
        D_01B09DC0.state = 10;
        s7->state = 10;
        s7->w2C = 0;
        goto retry;
    }
    case 10:
        if (s7->w2C >= 15) {
            func_0014D3F0(7, 0, func_002B49A0(D_01B00848, 5, 0));
            s7->state++;
        }
        break;
    case 11:
        if (s7->w2C >= 25) {
            Msg50 *m = &m50;
            m50.p.p0 = p7270;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            m50.transform.position = p7130;
            p7270->vec20[0] = 1.0f;
            p7270->vec20[1] = 1.0f;
            p7270->vec20[2] = 1.0f;
            p7270->vec20[3] = 0.08000000566244125f;
            m50.transform.object = p77b0;
            m->transform.parent = &D_01B00CF0;
            m->transform.componentData = D_01B00AB0;
            m50.transform.rotation = D_01B07750;
            m50.transform.scale = p7270;
            func_01B16D98(&m->transform);
            m50.animation.transform = p77b0;
            m->animation.resource = D_01B1C15C;
            m->animation.parent = &D_01B00D30;
            m->animation.object = p8cb0;
            m->animation.data = D_01B1C130;
            m->animation.index = 5;
            func_01B19D70(&m->animation);
            s7->state++;
        }
        break;
    case 12:
        if (s7->w2C >= 53) {
            Msg50 *m = &m50;
            m50.p.p0 = p73c0;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            p73c0->vec20[0] = 1.0f;
            p73c0->vec20[1] = 1.0f;
            p73c0->vec20[2] = 1.0f;
            p73c0->vec20[3] = 0.05f;
            m50.p.p0 = p7390;
            m50.p.p4 = &D_01B00CF0;
            func_01B15578(m);
            m50.bonePosition.object = p7090;
            m50.bonePosition.bone = D_01B00854;
            m50.bonePosition.position = p7390->vec20;
            func_01B11618(&m->bonePosition);
            m50.transform.object = p7cf0;
            m->transform.componentData = D_01B00AB0;
            p7390->vec20[3] = 1.0f;
            m50.transform.parent = &D_01B00CF0;
            m50.transform.position = p7390;
            m50.transform.rotation = D_01B07750;
            m50.transform.scale = p73c0;
            func_01B16D98(&m->transform);
            m50.animation.object = p90b0;
            m50.animation.parent = &D_01B00D30;
            m50.animation.transform = p7cf0;
            m50.animation.resource = D_01B1C15C;
            m50.animation.data = D_01B1C130;
            m->animation.index = 8;
            func_01B19D70(&m->animation);
            s7->state++;
        }
        break;
    case 13:
        if (s7->w2C >= 54) {
            Msg50 *m = &m50;
            m50.p.p0 = p7360;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            m50.bonePosition.object = p7090;
            m50.bonePosition.bone = D_01B00850;
            m50.bonePosition.position = p7360->vec20;
            func_01B11618(&m->bonePosition);
            p7360->vec20[3] = 1.0f;
            m50.transform.object = p7ba0;
            m->transform.componentData = D_01B00AB0;
            m50.transform.position = p7360;
            m->transform.parent = &D_01B00CF0;
            m->transform.rotation = D_01B07750;
            m50.transform.scale = p73c0;
            func_01B16D98(&m->transform);
            m->animation.object = p8fb0;
            m->animation.parent = &D_01B00D30;
            m->animation.transform = p7ba0;
            m->animation.data = D_01B1C130;
            m->animation.resource = D_01B1C15C;
            m->animation.index = 8;
            func_01B19D70(&m->animation);
            s7->state = 20;
            goto retry;
        }
        break;
    case 20:
        s7->w2C = 0;
        s7->state = 21;
        /* fallthrough */
    case 21:
        if (s7->w2C >= 15) {
            D_01B09E40.state = 150;
            s7->state++;
        }
        break;
    case 22:
        if (s7->w2C >= 20) {
            Msg50 *m = &m50;
            m50.p.p0 = p72a0;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            p72a0->vec20[0] = 1.0f;
            p72a0->vec20[1] = 1.0f;
            p72a0->vec20[2] = 1.0f;
            p72a0->vec20[3] = 0.03f;
            m50.transform.object = p7900;
            m->transform.parent = &D_01B00CF0;
            m->transform.componentData = D_01B00AB0;
            m50.transform.position = p7130;
            m50.transform.rotation = D_01B07750;
            m50.transform.scale = p72a0;
            func_01B16D98(&m->transform);
            m->animation.transform = p7900;
            m->animation.parent = &D_01B00D30;
            m->animation.object = &D_01B08CB0[1];
            m->animation.data = D_01B1C130;
            m->animation.resource = D_01B1C15C;
            m->animation.index = 7;
            func_01B19D70(&m->animation);
            s7->w2C = 0;
            s7->state++;
        }
        break;
    case 23:
        if (s7->w2C >= 30) {
            s7->state++;
        }
        break;
    case 24:
        if (s7->w2C >= 73) {
            s7->state = 30;
            goto retry;
        }
        break;
    case 30:
        s7->state = 31;
        s7->w2C = 0;
        /* fallthrough */
    case 31:
        if (s7->w2C >= 5) {
            D_01B09DC0.state = 30;
            s7->w2C = 0;
            s7->state++;
        }
        break;
    case 32:
        if (s7->w2C >= 9) {
            Msg50 *m = &m50;
            m->p.p0 = p6f30;
            m->p.p4 = &D_01B00D30;
            func_01B10498(m);
            p6f30->current.r = p6f30->current.g = p6f30->current.b = 255.0f;
            p6f30->current.a = 128.0f;
            p6f30->target.r = p6f30->target.g = p6f30->target.b = 255.0f;
            p6f30->target.a = 0.0f;
            m->color.transition = p6f30;
            m->color.step = 1.0f / 24.0f;
            m->color.repetitions = 1;
            func_01B10690(&m->color);
            m->p.p0 = p72d0;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            func_002DD0B0(p72d0->vec20, &p7130->node.v);
            m->p.p0 = p7300;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            p7300->vec20[2] = 1.0f;
            p7300->vec20[0] = 1.0f;
            p7300->vec20[1] = 1.0f;
            m->transform.object = p7a50;
            m->transform.position = p7130;
            m->transform.parent = &D_01B00CF0;
            m->transform.componentData = D_01B00AB0;
            m->transform.rotation = D_01B07750;
            m->transform.scale = p7300;
            p7300->vec20[3] = 0.048f;
            func_01B16D98(&m->transform);
            m->animation.object = p8eb0;
            m50.animation.transform = p7a50;
            m50.animation.resource = D_01B1C15C;
            m->animation.data = D_01B1C130;
            m->animation.index = 2;
            m->animation.parent = &D_01B00D30;
            func_01B19D70(&m->animation);
            p73c0->vec20[0] = 1.0f;
            p73c0->vec20[1] = 1.0f;
            p73c0->vec20[2] = 1.0f;
            p73c0->vec20[3] = 0.4f;
            p7ba0->position = p7130;
            m80 = p8fb0;
            func_01B19DC0(&m80);
            m->animation.object = p8fb0;
            m->animation.parent = &D_01B00D30;
            m->animation.transform = p7ba0;
            m->animation.resource = D_01B1C15C;
            m50.animation.data = D_01B1C130;
            m->animation.index = 9;
            func_01B19D70(&m->animation);
            m->resource.parent = &D_01B00CF0;
            m->resource.source = D_01B00AB0;
            m50.resource.target = p7130;
            m50.resource.resource = D_01B00848;
            m50.resource.index = 1;
            m50.resource.object = &D_01B09AB0[1];
            func_01B19500(&m->resource);
            m->countdown.object = &D_01B09AB0[1];
            m50.countdown.frames = 0;
            func_01B194C8(&m->countdown);
            D_01B09DF8.state = 10;
            s7->w2C = 0;
            s7->state++;
        }
        break;
    case 33:
        if (s7->w2C >= 15) {
            s7->state = 40;
            goto retry;
        }
        break;
    case 40: {
        Msg50 *m = &m50;
        m50.p.p0 = p73f0;
        m->p.p4 = &D_01B00CF0;
        func_01B15578(m);
        p73f0->vec20[0] = 1.0f;
        p73f0->vec20[1] = 1.0f;
        p73f0->vec20[2] = 1.0f;
        p73f0->vec20[3] = 0.12f;
        m50.transform.object = p7e40;
        m->transform.componentData = D_01B00AB0;
        m50.transform.parent = &D_01B00CF0;
        m50.transform.position = p6df0;
        m50.transform.rotation = D_01B07750;
        m50.transform.scale = p73f0;
        func_01B16D98(&m->transform);
        m->animation.object = p91b0;
        m->animation.parent = &D_01B00D30;
        m->animation.transform = p7e40;
        m->animation.resource = D_01B1C15C;
        m->animation.data = D_01B1C130;
        m->animation.index = 3;
        func_01B19D70(&m->animation);
        D_01B09BC8.state = 30;
        s7->w2C = 0;
        s7->state++;
        break;
    }
    case 41:
        if (s7->w2C >= 30) {
            D_01B09E40.state = 200;
            D_01B09BC8.state = 10;
            s7->state++;
        }
        break;
    case 42:
        if (s7->w2C >= 50) {
            D_01B09DC0.state = 50;
            s7->state++;
        }
        break;
    case 43:
        if (s7->w2C >= 70) {
            D_01B09E40.state = 180;
            s7->w2C = 0;
            s7->state++;
        }
        break;
    case 44:
        if (s7->w2C >= 120) {
            s7->state = 50;
            goto retry;
        }
        break;
    case 50:
        s7->state = 51;
        /* fallthrough */
    case 51: {
        func_0014D3F0(7, 1, func_002B49A0(D_01B00848, 5, 0));
        D_01B09E40.state = 410;
        /* Macro-style block: its loop notes weight p7270 so it keeps $22 over center. */
        do {
            p7270->vec20[1] = 1.0f;
            p7270->vec20[2] = 1.0f;
            p7270->vec20[0] = 1.0f;
            p7270->vec20[3] = 0.0385f;
        } while (0);
        m84 = p8cb0;
        func_01B19DC0(&m84);
        {
            Msg50 *m = &m50;
            m->animation.object = p8cb0;
            m->animation.parent = &D_01B00D30;
            m->animation.transform = p77b0;
            m->animation.resource = D_01B1C15C;
            m->animation.data = D_01B1C130;
            m->animation.index = 4;
            func_01B19D70(&m->animation);
            m->resource.parent = &D_01B00CF0;
            m->resource.source = D_01B00AB0;
            m50.resource.resource = D_01B00848;
            m50.resource.target = p7130;
            m->resource.index = 2;
            m50.resource.object = &D_01B09AB0[2];
            func_01B19500(&m->resource);
            m50.countdown.object = &D_01B09AB0[2];
            m50.countdown.frames = 0;
            func_01B194C8(&m->countdown);
        }
        s7->w2C = 0;
        s7->state++;
        break;
    }
    case 52:
        if (p7300->vec20[3] > 0.03f) {
            p7300->vec20[3] -= 0.001f;
        }
        if (s7->w2C >= 67) {
            Msg50 *m = &m50;
            D_01B09E40.state = 400;
            D_01B09DC0.state = 60;
            D_01B09DF8.state = 30;
            p73c0->vec20[0] = 1.0f;
            p73c0->vec20[1] = 1.0f;
            p73c0->vec20[2] = 1.0f;
            p73c0->vec20[3] = 0.044999998062849045f;
            p7cf0->position = p5280;
            m88 = p90b0;
            func_01B19DC0(&m88);
            m->animation.object = p90b0;
            m->animation.transform = p7cf0;
            m->animation.parent = &D_01B00D30;
            m->animation.resource = D_01B1C15C;
            m->animation.data = D_01B1C130;
            m->animation.index = 6;
            func_01B19D70(&m->animation);
            m50.resource.resource = D_01B00848;
            m50.resource.object = &D_01B09AB0[4];
            m->resource.parent = &D_01B00CF0;
            m->resource.source = D_01B00AB0;
            m50.resource.target = p5280;
            m->resource.index = 5;
            func_01B19500(&m->resource);
            m->countdown.object = &D_01B09AB0[4];
            m50.countdown.frames = 0;
            func_01B194C8(&m->countdown);
            s7->state++;
        }
        break;
    case 53:
        if (p5280->flags & 1) {
            m8C = p90b0;
            func_01B19EC8(&m8C);
            m90 = p90b0;
            func_01B19DC0(&m90);
            m94 = p7cf0;
            func_01B16E90(&m94);
            m98 = p7cf0;
            func_01B16DE8(&m98);
            s7->state = 60;
            goto retry;
        }
        break;
    case 60:
        s7->state = 61;
        /* fallthrough */
    case 61: {
        p73c0->vec20[0] = 1.0f;
        p73c0->vec20[1] = 1.0f;
        p73c0->vec20[2] = 1.0f;
        p73c0->vec20[3] = 0.28f;
        func_002DD0B0(p7360->vec20, p5280->position);
        p7ba0->position = p7360;
        m9C = p8fb0;
        func_01B19DC0(&m9C);
        {
            Msg50 *m = &m50;
            m->animation.object = p8fb0;
            m->animation.parent = &D_01B00D30;
            m->animation.transform = p7ba0;
            m->animation.data = D_01B1C130;
            m->animation.resource = D_01B1C15C;
            m->animation.index = 0;
            func_01B19D70(&m->animation);
            m50.resource.object = &D_01B09AB0[3];
            m50.resource.source = &D_01B077B0[3];
            m->resource.target = D_01B00A20;
            m50.resource.resource = D_01B00848;
            m->resource.index = 3;
            m->resource.parent = &D_01B00CF0;
            func_01B19500(&m->resource);
            m50.countdown.object = &D_01B09AB0[3];
            m50.countdown.frames = 0;
            func_01B194C8(&m->countdown);
        }
        s7->w2C = 0;
        s7->state++;
        break;
    }
    case 62:
        if (s7->w2C >= 8) {
            Msg50 *m = &m50;
            m50.p.p8 = p7360;
            m->p.p4 = &D_01B00D30;
            m->p.pC = D_01B00AB0;
            m->p.p0 = p6e30;
            func_01B0FD50(m);
            p6e30->channels.currentColor[0] = p6e30->channels.currentColor[1] = p6e30->channels.currentColor[2] = 64.0f;
            p6e30->channels.currentColor[3] = 0.0f;
            p6e30->channels.targetColor[0] = p6e30->channels.targetColor[1] = p6e30->channels.targetColor[2] = 128.0f;
            p6e30->channels.targetColor[3] = 64.0f;
            p6e30->channels.currentScalar = 1.0f;
            p6e30->channels.targetScalar = 0.9f;
            m->colorFade.object = p6e30;
            m->colorFade.mode = 0;
            m->colorFade.colorRate = 1.0f / 29.0f;
            m->colorFade.scalarRate = 1.0f / 29.0f;
            func_01B10410(&m->colorFade);
            s7->w2C = 0;
            s7->state++;
        }
        /* fallthrough */
    case 63:
        if (s7->w2C >= 30) {
            Msg50 *m = &m50;
            p6f30->current.r = p6f30->current.g = p6f30->current.b = 255.0f;
            p6f30->current.a = 0.0f;
            p6f30->target.a = 128.0f;
            p6f30->target.r = p6f30->target.g = p6f30->target.b = 255.0f;
            m50.color.transition = p6f30;
            m->color.step = 1.0f / 30.0f;
            m->color.repetitions = 1;
            func_01B106E0(&m->color);
            s7->state++;
        }
        break;
    case 64:
        if (s7->w2C >= 58) {
            s7->state = 70;
            goto retry;
        }
        break;
    case 70:
        D_01B09BC8.state = 20;
        D_01B09E40.state = 700;
        s7->w2C = 0;
        s7->state++;
        break;
    case 71:
        if (s7->w2C > 0) {
            mA0 = p6e30;
            func_01B103A8(&mA0);
            mA4 = p6e30;
            func_01B0FDD8(&mA4);
            mA8 = p91b0;
            func_01B19EC8(&mA8);
            mAC = p91b0;
            func_01B19DC0(&mAC);
            mB0 = p8fb0;
            func_01B19EC8(&mB0);
            mB4 = p8fb0;
            func_01B19DC0(&mB4);
            mB8 = p5280;
            func_01B0DDC8(&mB8);
            mBC = p5280;
            func_01B0DCA0(&mBC);
            mC0 = p52c0;
            func_01B0DDC8(&mC0);
            mC4 = p52c0;
            func_01B0DCA0(&mC4);
            mC8 = p5120;
            func_01B0FAA0(&mC8);
            mCC = p5120;
            func_01B0F8B8(&mCC);
            mD0 = p5180;
            func_01B0FAA0(&mD0);
            mD4 = p5180;
            func_01B0F8B8(&mD4);
            mD8 = p51e0;
            func_01B0FCC8(&mD8);
            mDC = p51e0;
            func_01B0FB78(&mDC);
            mE0 = p5230;
            func_01B0FCC8(&mE0);
            mE4 = p5230;
            func_01B0FB78(&mE4);
            s7->state++;
        }
        break;
    case 72:
        if (s7->w2C >= 2) {
            Msg50 *m = &m50;
            p6f30->current.r = p6f30->current.g = p6f30->current.b = 255.0f;
            p6f30->current.a = 128.0f;
            p6f30->target.r = p6f30->target.g = p6f30->target.b = 255.0f;
            p6f30->target.a = 0.0f;
            m50.color.transition = p6f30;
            m->color.step = 0.1f;
            m->color.repetitions = 1;
            func_01B106E0(&m->color);
            s7->state++;
        }
        break;
    case 73:
        if (s7->w2C >= 90) {
            s7->state = 10000;
            goto retry;
        }
        break;
    case 10000: {
        Msg50 *m = &m50;
        D_01B09E40.state = 10000;
        D_01B09DC0.state = 10000;
        D_01B09BC8.state = 10000;
        D_01B09DF8.state = 10000;
        p6d30->factors[2] = 1.0f;
        p6d30->factors[1] = 1.0f;
        p6d30->factors[0] = 1.0f;
        p6d30->color[2] = 1.0f;
        p6d30->color[1] = 1.0f;
        p6d30->color[0] = 1.0f;
        p6d30->factors[3] = 1.0f;
        m50.lightFade.fade.object = p6d30;
        m50.lightFade.fade.mode = 0;
        m->lightFade.fade.rate = 0.1f;
        m->lightFade.endThreshold = 1.0f;
        func_01B14AD0(&m->lightFade);
        mE8 = p6ff0;
        func_01B11CC8(&mE8);
        mEC = p6ff0;
        func_01B11BC0(&mEC);
        taskToUnlink = arg->task;
        func_01B1ADC8(&taskToUnlink);
        break;
    }
    }

    s7->w2C = (s32)((u32)s7->w2C + 1U);
    s7->w28 = (s32)((u32)s7->w28 + 1U);
}
