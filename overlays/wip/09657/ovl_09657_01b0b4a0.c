#include "../../effect_character.h"
#include "../../particle_tracker.h"
#include "../../model_light_fade.h"
#include "../../blur_node.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_translation.h"
#include "../../scene_controller_state.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames;        /* 0x28 */
    s32 stateFrames;        /* 0x2C */
    float vec30[4]; /* 0x30 */
    float vec40[4]; /* 0x40 */
} ObjB4A0;

typedef struct {
    void *p0;
    ObjB4A0 *obj;
} ArgB4A0;

typedef struct {
    u8 pad00[0x16B0];
    float vec16B0[4];
} Table5450;

typedef BlurPositionNode Node30;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];
extern ParticlePathTiming D_01B00860;
extern ParticlePathTiming D_01B008B0;
extern s32 D_01B00908;
extern u8 D_01B00918;
extern u8 D_01B00A30[];
extern u8 D_01B00A60[];
extern ComponentTransformNode D_01B00AC0;
extern u8 D_01B00D00[];
extern P6Node D_01B00D20;
extern ParticleNode D_01B00D40;
struct Pool;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290[2];
extern Table5450 D_01B05450;
extern SceneCharacterTransform D_01B06BF0;
extern ModelLight D_01B06D50;
extern u8 D_01B06E10[];
extern BlurNode D_01B06E50;
extern ColorTransition D_01B06F50;
extern P5Chr D_01B07010;
extern P5Chr D_01B070B0;
extern SceneTranslation D_01B07150;
extern u8 D_01B071A0[];
extern Node30 D_01B07290[9];
extern u8 D_01B07770[];
extern ComponentTransformNode D_01B077D0[6];
extern AnimationNode D_01B08CD0[6];
extern ResourceNode D_01B09B40[3];
extern SceneControllerState D_01B09BE8; /* Updated by func_01B0A478. */
extern u8 D_01B09C20[];
extern s32 D_01B09C38; /* State at D_01B09C20 + 0x18. */
extern SceneControllerState D_01B09C68; /* Updated by func_01B0AA28. */
extern u8 D_01B1B400[];
extern AnimationPrograms *D_01B1B42C;

extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001AF358(void);
extern int func_001B6790(int, float *);
extern int MsSetChrPos(u8, float *);
extern int func_001C5E90(s32, s32, s32);
extern void MsEffectEndMotion(s32, s32);
extern int MsGetSummonerNum(int);
extern void func_00282060(struct Pool *, u8, u8);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A910(void *, void *, void *, void *, void *, void *);

extern void func_01B0CD80(ParticleTrackerInit *);
extern void func_01B0CE00(ParticleTracker **);
extern void func_01B0CF28(ParticleTracker **);
extern void func_01B0EAC8(ParticleNodeInit *);
extern void func_01B0EB88(ParticleNode **);
extern void func_01B0ED70(ParticleNode **);
extern void func_01B0EDD8(LinkedEffectInit *);
extern void func_01B0EE48(LinkedEffectNode **);
extern void func_01B0EF98(LinkedEffectNode **);
extern void func_01B0F020(BlurNodeInit *);
extern void func_01B0F0A8(BlurNode **);
extern void func_01B0F678(BlurNode **);
extern void func_01B0F6E0(ColorAndScalarFade *);

extern void func_01B0F768(ColorTransitionInit *);
extern void func_01B0F9B0(ColorTransitionMessage *);
typedef struct {
    P5Chr *object;
    s32 bone;
    float *position;
} BonePositionMessage;

extern void func_01B108E8(BonePositionMessage *);

extern void func_01B10DF0(CharacterNodeInit *);
extern void func_01B10E90(P5Chr **);
extern void func_01B10F98(P5Chr **);
extern void func_01B13DA0(LightFadeWithThreshold *);
typedef struct {
    Node30 *node;
    void *parent;
} ScaleNodeInit;

extern void func_01B14848(ScaleNodeInit *);
extern void func_01B14D18(SceneTranslationInit *);

extern void func_01B16068(ComponentTransformInit *);
extern void func_01B160B8(ComponentTransformNode **);
typedef struct {
    ComponentTransformNode *node;
    u8 changed; /* Written by the callback before it visits the transform components. */
    u8 value;
} NodeValueMessage;

extern void func_01B160F0(NodeValueMessage *);
extern void func_01B16160(ComponentTransformNode **);
extern void func_01B17920(TransformNodeInit *);

extern void func_01B18798(ResourceCountdown *);
extern void func_01B187D0(ResourceNodeInit *);
extern void func_01B19040(AnimationNodeInit *);
extern void func_01B19090(AnimationNode **);
extern void func_01B19198(AnimationNode **);
extern void func_01B1A098(void *);

typedef union {
    BlurNodeInit blur;
    ParticleTrackerInit trackerInit;
    LinkedEffectInit linkedInit;
    SceneTranslationInit positionInit;
    ScaleNodeInit scaleInit;
    ParticleNodeInit particle;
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
    NodeValueMessage nodeValue;
    ColorTransitionInit colorInit;
    ColorTransitionMessage color;
    ColorAndScalarFade colorFade;
    LightFadeWithThreshold lightFade;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    AnimationNodeInit animation;
    TransformNodeInit nodeInit;
    struct {
        float v0[4];
        float v10[4];
    } v;
} Msg50;

void func_01B0B4A0(ArgB4A0 *arg)
{
    /* DEBT(FAKE): Reserve the unused prefix before the shared message at retail sp+0x50. */
    u8 pad00[0x50];
    Msg50 m50;
    AnimationNode *m70;
    AnimationNode *m74;
    AnimationNode *m78;
    ComponentTransformNode *m7C;
    ComponentTransformNode *m80;
    AnimationNode *m84;
    AnimationNode *m88;
    AnimationNode *m8C;
    BlurNode *m90;
    BlurNode *m94;
    AnimationNode *m98;
    AnimationNode *m9C;
    AnimationNode *mA0;
    AnimationNode *mA4;
    ParticleTracker *mA8;
    ParticleTracker *mAC;
    ParticleTracker *mB0;
    ParticleTracker *mB4;
    ParticleNode *mB8;
    ParticleNode *mBC;
    ParticleNode *mC0;
    ParticleNode *mC4;
    LinkedEffectNode *mC8;
    LinkedEffectNode *mCC;
    LinkedEffectNode *mD0;
    LinkedEffectNode *mD4;
    P5Chr *mD8;
    P5Chr *mDC;
    void *mE0;
    ComponentTransformNode *p7e60 = &D_01B077D0[5];
    Node30 *p7290 = &D_01B07290[0];
    BlurNode *p6e50 = &D_01B06E50;
    Table5450 *p5450 = &D_01B05450;
    struct Pool *p0d80 = &D_01B00D80;
    Node30 *p7380 = p7290 + 5;
    AnimationNode *p91d0 = &D_01B08CD0[5];
    Node30 *p73e0 = p7290 + 7;
    ObjB4A0 *s4 = arg->obj;
    Node30 *p7320 = p7290 + 3;
    Node30 *p73b0 = p7290 + 6;
    u8 *p7770 = D_01B07770;
    ComponentTransformNode *p77d0 = &D_01B077D0[0];
    ColorTransition *p6f50 = &D_01B06F50;
    ComponentTransformNode *p7bc0 = &D_01B077D0[3];
    ComponentTransformNode *p7d10 = &D_01B077D0[4];
    P5Chr *p7010 = &D_01B07010;
    AnimationNode *p8cd0 = &D_01B08CD0[0];
    ParticleNode *p5130 = &D_01B05130;
    Node30 *p7410 = p7290 + 8;
    AnimationNode *p8ed0 = &D_01B08CD0[2];
    ParticleNode *p5190 = &D_01B05190;
    struct Pool *p1fe0 = &D_01B01FE0;
    u8 *p6e10 = D_01B06E10;
    AnimationNode *p90d0 = &D_01B08CD0[4];
    ParticleTracker *p5290 = &D_01B05290[0];
    P5Chr *p70b0 = &D_01B070B0;
    ModelLight *p6d50 = &D_01B06D50;
    Node30 *p72c0 = p7290 + 1;
    SceneCharacterTransform *p6bf0 = &D_01B06BF0;
    AnimationNode *p8fd0 = &D_01B08CD0[3];
    SceneTranslation *p7150 = &D_01B07150;
    ComponentTransformNode *p7a70 = &D_01B077D0[2];
    LinkedEffectNode *p5240 = &D_01B051F0[1];
    Node30 *p72f0 = p7290 + 2;
    u8 *p71a0 = D_01B071A0;
    ParticleTracker *p52d0 = &D_01B05290[1];
    LinkedEffectNode *p51f0 = &D_01B051F0[0];
    ParticlePathTiming *p0860 = &D_01B00860;
    ParticlePathTiming *p08b0 = &D_01B008B0;

retry:
    switch (s4->state) {
        case 0:
            if (MsGetSummonerNum(D_01B00908) == 0xFF) {
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m->character.characterId = 1;
                m50.character.object = p7010;
                m50.character.flags = 0;
                func_01B10DF0(&m->character);
            } else {
                s32 v = MsGetSummonerNum(D_01B00908);
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m50.character.characterId = v;
                m50.character.flags = 0;
                m50.character.object = p7010;
                func_01B10DF0(&m->character);
            }
            {
                Msg50 *m = &m50;
                m50.v.v10[0] = 0.0f;
                m50.v.v10[1] = 0.0f;
                m50.v.v10[2] = 0.0f;
                m50.v.v10[3] = 0.0f;
                func_001B6790(D_01B00918, s4->vec30);
                func_002DD0B0(s4->vec40, p5450->vec16B0);
                if (func_001AF358() == 0x01590000) {
                    m50.v.v10[2] += 80.0f;
                    func_002DD020(m->v.v0, s4->vec30, m50.v.v10);
                    MsSetChrPos(D_01B00918, m->v.v0);
                    func_002DD020(p5450->vec16B0, p5450->vec16B0, m50.v.v10);
                }
            }
            s4->state = 10;
            /* fallthrough */
        case 10: {
            Msg50 *m = &m50;
            m->nodeInit.position = D_01B00A30;
            m->nodeInit.parent = &D_01B00D20;
            m->nodeInit.scale = D_01B00A60;
            m50.nodeInit.object = &p6bf0->node;
            m50.nodeInit.rotation = p7770;
            func_01B17920(&m->nodeInit);
            {
                SceneTranslationInit *tr = &m50.positionInit;
                p6bf0->character = p70b0->chr;
                tr->parent = &D_01B00D20;
                p6bf0->joint = 114;
                m50.positionInit.object = p7150;
                m50.positionInit.source = &p6bf0->node;
                func_01B14D18(&m->positionInit);
            }
            {
                LinkedEffectInit *message = &m50.linkedInit;
                p7150->translation[0] = -0.25f;
                message->parent = D_01B00D00;
                m->linkedInit.node = p51f0;
                p7150->translation[1] = 4.0f;
                m50.linkedInit.source = p6e10;
                p7150->translation[2] = -0.1f;
                m50.linkedInit.link = 0;
                func_01B0EDD8(message);
            }
            m->linkedInit.parent = D_01B00D00;
            m->linkedInit.node = p5240;
            m50.linkedInit.source = p71a0;
            m50.linkedInit.link = p51f0;
            func_01B0EDD8(&m->linkedInit);
            func_00282060(p0d80, 1, 96);
            func_00282060(p1fe0, 4, 64);

            m->particle.node = p5130;
            m50.particle.p4C = p5240;
            m->particle.parent = &D_01B00D40;
            m50.particle.p44 = p7150;
            m50.particle.pool = p0d80;
            m50.particle.p40 = p0860;
            m50.particle.p48 = p6bf0;
            func_01B0EAC8(&m->particle);

            m->particle.parent = &D_01B00D40;
            m50.particle.node = p5190;
            m50.particle.p4C = p5240;
            m50.particle.p44 = p7150;
            m50.particle.pool = p1fe0;
            m50.particle.p40 = p08b0;
            m50.particle.p48 = p6bf0;

            func_01B0EAC8(&m->particle);
            m->trackerInit.parent = &D_01B00D40;
            m->trackerInit.node = p5290;
            m50.trackerInit.particle = p5130;
            func_01B0CD80(&m->trackerInit);
            m->trackerInit.parent = &D_01B00D40;
            m->trackerInit.node = p52d0;
            m50.trackerInit.particle = p5130;

            func_01B0CD80(&m->trackerInit);
            func_01B0A910(D_01B09C20, p5130, p5190, p51f0, p5240, p5290);
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        }
        case 11: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p7290;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m->transform.object = p77d0;
            m->transform.componentData = &D_01B00AC0;
            p7290->v.x = 1.0f;
            p7290->v.y = 1.0f;
            m50.transform.position = p7150;
            p7290->v.w = 0.080000006f;
            m50.transform.rotation = p7770;
            m50.transform.scale = p7290;
            p7290->v.z = 1.0f;
            func_01B16068(&m->transform);
            s4->state++;
            /* fallthrough */
        }
        case 12: {
            Msg50 *m = &m50;
            ComponentTransformInit *transform = &m50.transform;
            m50.scaleInit.node = p73e0;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m->scaleInit.parent = D_01B00D00;
            p73e0->v.w = 0.05f;
            p73e0->v.x = 1.0f;
            p73e0->v.y = 1.0f;
            p73e0->v.z = 1.0f;
            m50.scaleInit.node = p73b0;
            func_01B14848(&m->scaleInit);
            m->bonePosition.object = p70b0;
            m50.bonePosition.bone = D_01B00850[1];
            m50.bonePosition.position = &p73b0->v.x;
            func_01B108E8(&m->bonePosition);
            transform->parent = D_01B00D00;
            m->transform.object = p7d10;
            p73b0->v.w = 1.0f;
            transform->componentData = &D_01B00AC0;
            m50.transform.position = p73b0;
            m50.transform.rotation = p7770;
            m->transform.scale = p73e0;
            func_01B16068(transform);
            s4->state++;
            /* fallthrough */
        }
        case 13: {
            Msg50 *m = &m50;
            ComponentTransformInit *transform = &m50.transform;
            m50.scaleInit.node = p7380;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m50.bonePosition.bone = D_01B00850[0];
            m->bonePosition.object = p70b0;
            m50.bonePosition.position = &p7380->v.x;
            func_01B108E8(&m->bonePosition);
            m50.transform.object = p7bc0;
            p7380->v.w = 1.0f;
            m->transform.parent = D_01B00D00;
            m->transform.componentData = &D_01B00AC0;
            m50.transform.position = p7380;
            m50.transform.rotation = p7770;
            m50.transform.scale = p73e0;
            func_01B16068(transform);
            s4->state = 20;
            goto retry;
        }
        case 20:
            s4->stateFrames = 0;
            s4->state = 21;
            /* fallthrough */
        case 21:
            s4->state++;
            /* fallthrough */
        case 22: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p72c0;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m50.transform.object = &D_01B077D0[1];
            m->transform.scale = p72c0;
            m50.transform.componentData = &D_01B00AC0;
            p72c0->v.w = 0.03f;
            p72c0->v.x = p72c0->v.y = p72c0->v.z = 1.0f;
            m50.transform.position = p7150;
            m50.transform.rotation = p7770;
            func_01B16068(&m->transform);
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        }
        case 23:
            s4->state++;
            /* fallthrough */
        case 24:
            s4->state = 30;
            goto retry;
        case 30:
            s4->state = 31;
            s4->stateFrames = 0;
            /* fallthrough */
        case 31:
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        case 32: {
            Msg50 *m = &m50;
            m->colorInit.transition = p6f50;
            m->colorInit.parent = (P6Node *)&D_01B00D40;
            func_01B0F768(&m->colorInit);
            p6f50->current.a = 128.0f;
            p6f50->target.g = p6f50->target.b =
                p6f50->current.r = p6f50->current.g =
                p6f50->current.b = p6f50->target.r = 255.0f;
            m->scaleInit.parent = D_01B00D00;
            p6f50->target.a = 0.0f;
            m50.scaleInit.node = p72f0;
            func_01B14848(&m->scaleInit);
            func_002DD0B0(&p72f0->v.x, &p7150->node.v);
            m->scaleInit.parent = D_01B00D00;
            m->scaleInit.node = p7320;
            func_01B14848(&m->scaleInit);
            m->transform.componentData = &D_01B00AC0;
            m->transform.object = p7a70;
            p7320->v.x = 1.0f;
            m->transform.parent = D_01B00D00;
            p7320->v.y = 1.0f;
            p7320->v.z = 1.0f;
            p7320->v.w = 0.048f;
            m50.transform.position = p7150;
            m50.transform.rotation = p7770;
            m50.transform.scale = p7320;
            func_01B16068(&m->transform);
            {
                AnimationNodeInit *message = &m50.animation;

                m50.animation.transform = p7a70;
                m->animation.parent = &D_01B00D40;
                message->index = 10;
                m50.animation.resource = D_01B1B42C;
                message->data = D_01B1B400;
                m50.animation.object = p8ed0;
                func_01B19040(message);
            }
            /* DEBT(ORDER): Issue the companion state change before the scale and position stores. */
            *(volatile s32 *)&D_01B09C38 = 10;
            p73e0->v.w = 0.4f;
            p7bc0->position = p7150;
            p73e0->v.z = 1.0f;
            p73e0->v.x = 1.0f;
            p73e0->v.y = 1.0f;
            s4->state++;
            s4->stateFrames = 0;
            /* fallthrough */
        }
        case 33:
            s4->state = 40;
            goto retry;
        case 40: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p7410;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m50.transform.object = p7e60;
            p7410->v.w = 0.12f;
            m->transform.componentData = &D_01B00AC0;
            m50.transform.parent = D_01B00D00;
            p7410->v.z = p7410->v.y = p7410->v.x = 1.0f;
            m->transform.scale = p7410;
            m->transform.position = p6e10;
            m->transform.rotation = p7770;
            func_01B16068(&m->transform);
            m50.nodeValue.value = 0xFF;
            m->nodeValue.node = p7e60;
            func_01B160F0(&m->nodeValue);
            {
                AnimationNodeInit *message = &m50.animation;
                m50.animation.parent = &D_01B00D40;
                m50.animation.index = 3;
                message->resource = D_01B1B42C;
                message->data = D_01B1B400;
                m50.animation.object = p91d0;
                m50.animation.transform = p7e60;
                func_01B19040(message);
            }
            D_01B09BE8.state = 50;
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        }
        case 41:
            s4->state++;
            /* fallthrough */
        case 42:
            s4->state++;
            /* fallthrough */
        case 43:
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        case 44:
            s4->state = 50;
            goto retry;
        case 50:
            s4->state = 51;
            /* fallthrough */
        case 51: {
            func_0014D3F0(7, 1, (s32)op_oef2_a_get(D_01B00848, 5, 0));
            p7290->v.x = 1.0f;
            p7290->v.y = 1.0f;
            p7290->v.z = 1.0f;
            {
                AnimationNodeInit *message = &m50.animation;
                message->object = p8cd0;
                message->parent = &D_01B00D40;
                message->transform = p77d0;
                message->index = 4;
                message->data = D_01B1B400;
                message->resource = D_01B1B42C;
                p7290->v.w = 0.0385f;
                func_01B19040(message);
            }
            {
                ResourceNodeInit *message = &m50.resource;
                message->object = &D_01B09B40[0];
                message->parent = D_01B00D00;
                message->target = p7150;
                message->index = 2;
                message->resource = D_01B00848;
                message->source = &D_01B00AC0;
                func_01B187D0(message);
            }
            m50.countdown.object = &D_01B09B40[0];
            m50.countdown.frames = 0;
            func_01B18798(&m50.countdown);
            s4->stateFrames = 0;
            s4->state++;
            break;
        }
        case 52: {
            if (p7320->v.w > 0.03f) {
                p7320->v.w -= 0.001f;
            }
            if (s4->stateFrames >= 67) {
                D_01B09BE8.state = 60;
                D_01B09C38 = 30;
                p73e0->v.x = 1.0f;
                D_01B09C68.state = 400;
                p73e0->v.y = 1.0f;
                p7d10->position = p5290;
                p73e0->v.z = 1.0f;
                p73e0->v.w = 0.044999998f;
                m70 = p90d0;
                func_01B19090(&m70);
                {
                    AnimationNodeInit *message = &m50.animation;
                    message->resource = D_01B1B42C;
                    message->parent = &D_01B00D40;
                    message->transform = p7d10;
                    message->object = p90d0;
                    message->data = D_01B1B400;
                    message->index = 6;
                    func_01B19040(message);
                }
                {
                    ResourceNodeInit *message = &m50.resource;
                    message->source = &D_01B00AC0;
                    message->object = &D_01B09B40[2];
                    m50.resource.parent = D_01B00D00;
                    m50.resource.target = p5290;
                    m50.resource.resource = D_01B00848;
                    message->index = 5;
                    func_01B187D0(message);
                }
                m50.countdown.object = &D_01B09B40[2];
                m50.countdown.frames = 0;
                func_01B18798(&m50.countdown);
                s4->state++;
            }
            break;
        }
        case 53:
            if (p5290->flags & 1) {
                m74 = p90d0;
                func_01B19198(&m74);
                m78 = p90d0;
                func_01B19090(&m78);
                m7C = p7d10;
                func_01B16160(&m7C);
                m80 = p7d10;
                func_01B160B8(&m80);
                s4->state = 60;
                goto retry;
            }
            break;
        case 60:
            s4->state = 61;
            /* fallthrough */
        case 61: {
            p73e0->v.w = 0.28f;
            p73e0->v.x = 1.0f;
            p73e0->v.y = 1.0f;
            p73e0->v.z = 1.0f;
            func_002DD0B0(&p7380->v.x, p5290->position);
            p7bc0->position = p7380;
            m84 = p8fd0;
            func_01B19090(&m84);
            {
            Msg50 *m = &m50;
            {
                AnimationNodeInit *message = &m50.animation;
                message->object = p8fd0;
                message->data = D_01B1B400;
                m->animation.transform = p7bc0;
                message->resource = D_01B1B42C;
                message->index = 0;
                message->parent = &D_01B00D40;
                func_01B19040(message);
            }
            m->resource.parent = D_01B00D00;
            m50.resource.source = p7bc0;
            m->resource.target = D_01B00A30;
            m->resource.index = 3;
            m->resource.resource = D_01B00848;
            m->resource.object = &D_01B09B40[1];
            func_01B187D0(&m->resource);
            m50.countdown.object = &D_01B09B40[1];
            m50.countdown.frames = 0;
            func_01B18798(&m->countdown);
            }
            s4->stateFrames = 0;
            s4->state++;
            break;
        }
        case 62:
            if (s4->stateFrames >= 8) {
                Msg50 *m = &m50;
                m50.blur.position = p7380;
                m->blur.parent = &D_01B00D40;
                m->blur.transform = &D_01B00AC0;
                m->blur.object = p6e50;
                func_01B0F020(&m->blur);
                p6e50->fade.targetColor[3] = p6e50->fade.currentColor[0] =
                    p6e50->fade.currentColor[1] = p6e50->fade.currentColor[2] = 64.0f;
                p6e50->fade.currentColor[3] = 0.0f;
                p6e50->fade.currentScalar = 1.0f;
                p6e50->fade.targetColor[0] = p6e50->fade.targetColor[1] =
                    p6e50->fade.targetColor[2] = 128.0f;
                p6e50->fade.targetScalar = 0.9f;
                m50.colorFade.mode = 0;
                m50.colorFade.object = p6e50;
                m->colorFade.colorRate = 1.0f / 29.0f;
                m->colorFade.scalarRate = 1.0f / 29.0f;
                func_01B0F6E0(&m->colorFade);
                s4->stateFrames = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->stateFrames >= 30) {
                Msg50 *m = &m50;
                m50.color.transition = p6f50;
                p6f50->current.b = 255.0f;
                p6f50->current.g = 255.0f;
                p6f50->current.r = 255.0f;
                p6f50->current.a = 0.0f;
                p6f50->target.b = 255.0f;
                p6f50->target.g = 255.0f;
                p6f50->target.r = 255.0f;
                m->color.step = 1.0f / 30.0f;
                p6f50->target.a = 128.0f;
                m->color.repetitions = 1;
                func_01B0F9B0(&m->color);
                s4->state++;
            }
            break;
        case 64:
            if (s4->stateFrames >= 58) {
                MsSetChrPos(D_01B00918, s4->vec30);
                func_002DD0B0(p5450->vec16B0, s4->vec40);
                m88 = p8ed0;
                func_01B19198(&m88);
                m8C = p8ed0;
                func_01B19090(&m8C);
                s4->state = 70;
                goto retry;
            }
            break;
        case 70:
            MsEffectEndMotion(p70b0->id, 0);
            D_01B09C68.state = 700;
            s4->stateFrames = 0;
            s4->state++;
            break;
        case 71:
            if (s4->stateFrames > 0) {
                m90 = p6e50;
                func_01B0F678(&m90);
                m94 = p6e50;
                func_01B0F0A8(&m94);
                m98 = p91d0;
                func_01B19198(&m98);
                m9C = p91d0;
                func_01B19090(&m9C);
                mA0 = p8fd0;
                func_01B19198(&mA0);
                mA4 = p8fd0;
                func_01B19090(&mA4);
                mA8 = p5290;
                func_01B0CF28(&mA8);
                mAC = p5290;
                func_01B0CE00(&mAC);
                mB0 = p52d0;
                func_01B0CF28(&mB0);
                mB4 = p52d0;
                func_01B0CE00(&mB4);
                mB8 = p5130;
                func_01B0ED70(&mB8);
                mBC = p5130;
                func_01B0EB88(&mBC);
                mC0 = p5190;
                func_01B0ED70(&mC0);
                mC4 = p5190;
                func_01B0EB88(&mC4);
                mC8 = p51f0;
                func_01B0EF98(&mC8);
                mCC = p51f0;
                func_01B0EE48(&mCC);
                mD0 = p5240;
                func_01B0EF98(&mD0);
                mD4 = p5240;
                func_01B0EE48(&mD4);
                s4->state++;
            }
            break;
        case 72:
            if (s4->stateFrames >= 2) {
                Msg50 *m = &m50;
                p6f50->current.b = 255.0f;
                p6f50->current.g = 255.0f;
                p6f50->current.r = 255.0f;
                p6f50->target.b = 255.0f;
                p6f50->current.a = 128.0f;
                p6f50->target.g = 255.0f;
                p6f50->target.r = 255.0f;
                p6f50->target.a = 0.0f;
                m->color.transition = p6f50;
                m->color.step = 0.1f;
                m->color.repetitions = 1;
                func_01B0F9B0(&m->color);
                func_001C5E90(D_01B00908, -5, 0);
                p6d50->factors[2] = 1.0f;
                p6d50->factors[1] = 1.0f;
                p6d50->factors[0] = 1.0f;
                p6d50->color[2] = 1.0f;
                p6d50->color[1] = 1.0f;
                p6d50->color[0] = 1.0f;
                m50.lightFade.fade.object = p6d50;
                p6d50->factors[3] = 1.0f;
                m->lightFade.fade.rate = 0.02f;
                m->lightFade.endThreshold = 1.0f;
                m50.lightFade.fade.mode = 0;
                func_01B13DA0(&m->lightFade);
                s4->state++;
            }
            break;
        case 73:
            if (s4->stateFrames >= 50) {
                s4->state = 10000;
                goto retry;
            }
            break;
        case 10000: {
            D_01B09BE8.state = 10000;
            D_01B09C38 = 10000;
            D_01B09C68.state = 10000;
            mD8 = p7010;
            func_01B10F98(&mD8);
            mDC = p7010;
            func_01B10E90(&mDC);
            mE0 = arg->p0;
            func_01B1A098(&mE0);
            break;
        }
    }

    s4->stateFrames = (s32)((u32)s4->stateFrames + 1U);
    s4->totalFrames = (s32)((u32)s4->totalFrames + 1U);
}
