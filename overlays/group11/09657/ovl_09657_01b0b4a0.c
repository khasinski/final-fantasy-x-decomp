#include "ffx/oef2.h"
#include "effect_character.h"
#include "particle_tracker.h"
#include "model_light_fade.h"
#include "blur_node.h"
#include "color_transition.h"
#include "character_node_init.h"
#include "particle_node_init.h"
#include "effect_resource_nodes.h"
#include "scene_translation.h"
#include "controller.h"
#include "scene_animation_restart.h"
#include "ovl_resident.h"
#include "externs.h"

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


typedef BlurPositionNode Node30;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];
extern ParticlePathTiming D_01B00860;
extern ParticlePathTiming D_01B008B0;
extern s32 D_01B00908;
extern u8 D_01B00918;
extern u8 D_01B00A30[];
extern ComponentTransformNode D_01B00AC0;
extern EgoNode D_01B00D20;
extern ParticleNode D_01B00D40;
struct Pool;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290[2];
extern SceneCharacterTransform D_01B06BF0;
extern BlurNode D_01B06E50;
extern ColorTransition D_01B06F50;
extern EgoChr D_01B07010;
extern SceneTranslation D_01B07150;
extern u8 D_01B071A0[];
extern Node30 D_01B07290[9];
extern ComponentTransformNode D_01B077D0[6];
extern AnimationNode D_01B08CD0[6];
extern ResourceNode D_01B09B40[3];
extern u8 D_01B09C20[];
extern s32 D_01B09C38; /* State at D_01B09C20 + 0x18. */
extern u8 D_01B1B400[];
extern AnimationPrograms *D_01B1B42C;

extern int MsSetChrPos(int, float *);
extern void MsEffectEndMotion(s32, s32);
extern int MsGetSummonerNum(int);

extern void thors_hammer_short_arcs_start(void *, void *, void *, void *, void *, void *);

extern void EgoThLine_init(ParticleTrackerInit *);
extern void func_01B0CE00(ParticleTracker **);
extern void EgoThLine_detach(ParticleTracker **);
extern void EgoThCst_init(ParticleNodeInit *);
extern void func_01B0EB88(ParticleNode **);
extern void func_01B0ED70(ParticleNode **);
extern void EgoThTgt_init(LinkedEffectInit *);
extern void func_01B0EE48(LinkedEffectNode **);
extern void EgoThTgt_detach(LinkedEffectNode **);
extern void EgdBlur2_init(BlurNodeInit *);
extern void func_01B0F0A8(BlurNode **);
extern void func_01B0F678(BlurNode **);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);

extern void EgoFlash_init(ColorTransitionInit *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
typedef struct {
    EgoChr *object;
    s32 bone;
    float *position;
} BonePositionMessage_09657_01b0b4a0;

extern void func_01B108E8(BonePositionMessage_09657_01b0b4a0 *);

extern void func_01B10DF0(CharacterNodeInit *);
extern void func_01B10E90(EgoChr **);
extern void func_01B10F98(EgoChr **);
extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);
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
extern void EgoNdPart_free(AnimationNode **);

typedef struct {
    ComponentTransformNode *object;
    EgoNode *parent;
    ComponentTransformNode *componentData;
    void *position;
    void *rotation;
    Node30 *scale;
} TypedTransformInit;

typedef struct {
    ResourceNode *object;
    EgoNode *parent;
    ComponentTransformNode *source;
    void *target;
    struct Oef2Hdr *resource;
    s32 index;
} TypedResourceInit;

typedef struct {
    AnimationNode *object;
    ParticleNode *parent;
    ComponentTransformNode *transform;
    AnimationPrograms *resource;
    void *data;
    s32 index;
} TypedAnimationInit;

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
    BonePositionMessage_09657_01b0b4a0 bonePosition;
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

void thors_hammer_uw_scene_task(ArgB4A0 *arg)
{
    /* DEBT(TYPE): unpinned int locals change regalloc on pinned $2/$5 */
    typedef union { u8 *p; u32 u; s32 i; } RegB4A0;
    register RegB4A0 r_v0 __asm__("$2");
    register u8 *r_v1 __asm__("$3");
    register u8 *r_a0 __asm__("$4");
    register RegB4A0 r_a1 __asm__("$5");
    register u8 *r_a2 __asm__("$6");
    register u8 *r_a3 __asm__("$7");
    register float r_f2 __asm__("$f2");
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
    EgoChr *mD8;
    EgoChr *mDC;
    void *mE0;
    ComponentTransformNode *p7e60 = &D_01B077D0[5];
    Node30 *p7290 = &D_01B07290[0];
    BlurNode *p6e50 = &D_01B06E50;
    TargetGroup *targets = &D_01B05450;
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
    EgoChr *p7010 = &D_01B07010;
    AnimationNode *p8cd0 = &D_01B08CD0[0];
    ParticleNode *p5130 = &D_01B05130;
    Node30 *p7410 = p7290 + 8;
    AnimationNode *p8ed0 = &D_01B08CD0[2];
    ParticleNode *p5190 = &D_01B05190;
    struct Pool *p1fe0 = &D_01B01FE0;
    u8 *p6e10 = D_01B06E10;
    AnimationNode *p90d0 = &D_01B08CD0[4];
    ParticleTracker *p5290 = &D_01B05290[0];
    EgoChr *p70b0 = &D_01B070B0;
    ModelLight *p6d50 = &D_01B06D50;
    ComponentTransformNode *p7920 = &D_01B077D0[1];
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
                MsGetChrPos(D_01B00918, s4->vec30);
                sceVu0CopyVector(s4->vec40, &targets->center.v);
                if (MsGetBattleScene() == 0x01590000) {
                    m50.v.v10[2] += 80.0f;
                    sceVu0AddVector(m->v.v0, s4->vec30, m50.v.v10);
                    MsSetChrPos(D_01B00918, m->v.v0);
                    sceVu0AddVector(&targets->center.v, &targets->center.v, m50.v.v10);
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
                EgoThTgt_init(message);
            }
            m->linkedInit.parent = D_01B00D00;
            m->linkedInit.node = p5240;
            m50.linkedInit.source = p71a0;
            m50.linkedInit.link = p51f0;
            EgoThTgt_init(&m->linkedInit);
            KeThResHd_Init(p0d80, 1, 96);
            KeThResHd_Init(p1fe0, 4, 64);

            m->particle.node = p5130;
            m50.particle.p4C = p5240;
            m->particle.parent = &D_01B00D40;
            m50.particle.p44 = p7150;
            m50.particle.pool = p0d80;
            m50.particle.p40 = p0860;
            m50.particle.p48 = p6bf0;
            EgoThCst_init(&m->particle);

            m->particle.parent = &D_01B00D40;
            m50.particle.node = p5190;
            m50.particle.p4C = p5240;
            m50.particle.p44 = p7150;
            m50.particle.pool = p1fe0;
            m50.particle.p40 = p08b0;
            m50.particle.p48 = p6bf0;

            EgoThCst_init(&m->particle);
            m->trackerInit.parent = &D_01B00D40;
            m->trackerInit.node = p5290;
            m50.trackerInit.particle = p5130;
            EgoThLine_init(&m->trackerInit);
            m->trackerInit.parent = &D_01B00D40;
            m->trackerInit.node = p52d0;
            m50.trackerInit.particle = p5130;

            EgoThLine_init(&m->trackerInit);
            thors_hammer_short_arcs_start(D_01B09C20, p5130, p5190, p51f0, p5240, p5290);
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
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->object = p7d10;
                p73b0->v.w = 1.0f;
                xf->componentData = &D_01B00AC0;
                ((TypedTransformInit *)&m50)->position = p73b0;
                ((TypedTransformInit *)&m50)->rotation = p7770;
                ((TypedTransformInit *)&m50)->scale = p73e0;
                func_01B16068((ComponentTransformInit *)xf);
            }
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
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->object = p7bc0;
                p7380->v.w = 1.0f;
                xf->componentData = &D_01B00AC0;
                ((TypedTransformInit *)&m50)->position = p7380;
                ((TypedTransformInit *)&m50)->rotation = p7770;
                ((TypedTransformInit *)&m50)->scale = p73e0;
                func_01B16068((ComponentTransformInit *)xf);
            }
            s4->state = 20;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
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
            {
                ComponentTransformNode *component = &D_01B00AC0;
                m->transform.parent = D_01B00D00;
                m50.transform.object = p7920;
                m->transform.componentData = component;
                p72c0->v.x = 1.0f;
                p72c0->v.y = 1.0f;
                p72c0->v.z = 1.0f;
                p72c0->v.w = 0.03f;
                m50.transform.position = p7150;
                m50.transform.rotation = p7770;
                m50.transform.scale = p72c0;
            }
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
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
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
            m->colorInit.parent = (EgoNode *)&D_01B00D40;
            EgoFlash_init(&m->colorInit);
            p6f50->current.a = 128.0f;
            p6f50->current.b = 255.0f;
            ((ScaleNodeInit *)m)->parent = D_01B00D00;
            p6f50->current.g = 255.0f;
            p6f50->current.r = 255.0f;
            p6f50->target.b = 255.0f;
            p6f50->target.g = 255.0f;
            p6f50->target.a = 0.0f;
            ((ScaleNodeInit *)&m50)->node = p72f0;
            p6f50->target.r = 255.0f;
            func_01B14848(&m->scaleInit);
            sceVu0CopyVector(&p72f0->v.x, &p7150->node.v);
            m->scaleInit.parent = D_01B00D00;
            m->scaleInit.node = p7320;
            func_01B14848(&m->scaleInit);
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->object = p7a70;
                xf->componentData = &D_01B00AC0;
                p7320->v.x = 1.0f;
                p7320->v.y = 1.0f;
                p7320->v.z = 1.0f;
                p7320->v.w = 0.048f;
                ((TypedTransformInit *)&m50)->position = p7150;
                ((TypedTransformInit *)&m50)->rotation = p7770;
                ((TypedTransformInit *)&m50)->scale = p7320;
                func_01B16068((ComponentTransformInit *)xf);
            }
            {
                AnimationNodeInit *message = &m50.animation;
                r_a1.p = (u8 *)D_01B1B42C;
                r_v0.p = D_01B1B400;
                __asm__("" : "+r"(r_v0.p));
                *(ParticleNode *volatile *)&message->parent = &D_01B00D40;
                r_a3 = (u8 *)&D_01B077D0[2];
                message->index = 10;
                m50.animation.resource = (AnimationPrograms *)r_a1.p;
                r_a0 = (u8 *)message;
                r_a1.p = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(r_a0), "+r"(r_a1.p)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                message->data = r_v0.p;
                r_a1.p += -28976;
                m50.animation.transform = (ComponentTransformNode *)r_a3;
                m50.animation.object = (AnimationNode *)r_a1.p;
                func_01B19040((AnimationNodeInit *)r_a0);
            }
            {
                float w = 0.4f;
                SceneTranslation *pos;
                (*(volatile s32 *)&D_01B09C38) = 10; /* DEBT(FAKE): volatile cast steers store order */
                pos = p7150;
                __asm__("" : "+r"(pos));
                (*(volatile float *)&p73e0->v.z) = 1.0f; /* DEBT(FAKE): volatile cast steers store order */
                r_v0.u = s4->state;
                (p73e0->v.w) = w;
                r_v0.u++;
                (*(volatile float *)&p73e0->v.x) = 1.0f; /* DEBT(FAKE): volatile cast steers store order */
                s4->state = r_v0.u;
                r_v0.p = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_v0.p)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                (*(volatile float *)&p73e0->v.y) = 1.0f; /* DEBT(FAKE): volatile cast steers store order */
                r_v0.p += 0x7BC0;
                (*(volatile s32 *)&s4->stateFrames) = 0; /* DEBT(FAKE): volatile cast steers store order */
                *(void *volatile *)&((ComponentTransformNode *)r_v0.p)->position = pos;
            }
            /* fallthrough */
        }
        case 33:
            s4->state = 40;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        case 40: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p7410;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                ((TypedTransformInit *)&m50)->object = p7e60;
                xf->componentData = &D_01B00AC0;
                p7410->v.x = 1.0f;
                p7410->v.y = 1.0f;
                p7410->v.z = 1.0f;
                p7410->v.w = 0.12f;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->position = p6e10;
                ((TypedTransformInit *)&m50)->rotation = p7770;
                ((TypedTransformInit *)&m50)->scale = p7410;
                func_01B16068((ComponentTransformInit *)xf);
            }
            m->nodeValue.node = p7e60;
            m50.nodeValue.value = 0xFF;
            func_01B160F0(&m->nodeValue);
            {
                AnimationNodeInit *message = &m50.animation;
                r_a0 = (u8 *)0x01B20000;
                r_a2 = *(void *volatile *)(r_a0 - 19412); /* DEBT(FAKE): volatile read steers load order */
                message->parent = &D_01B00D40;
                r_a1.i = 3;
                *(void *volatile *)&m50.animation.resource = r_a2;
                r_v1 = (u8 *)0x01B20000;
                __asm__ volatile("" : "+r"(r_v1)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                message->index = r_a1.i;
                r_v1 += -19456;
                r_a1.p = (u8 *)0x01B10000;
                r_a3 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_a1.p), "+r"(r_a3)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
                message->data = r_v1;
                r_a1.p += -28208;
                r_a3 += 0x7E60;
                r_a0 = (u8 *)message;
                __asm__("" : "+r"(r_a0));
                *(void *volatile *)&m50.animation.object = r_a1.p;
                m50.animation.transform = (ComponentTransformNode *)r_a3;
                func_01B19040((AnimationNodeInit *)r_a0);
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
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        case 50:
            s4->state = 51;
            /* fallthrough */
        case 51: {
            TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00848, 5, 0));
            p7290->v.x = 1.0f;
            p7290->v.y = 1.0f;
            p7290->v.z = 1.0f;
            {
                Msg50 *m = &m50;
                ResourceNode *restartNode;
                {
                    AnimationNodeInit *message = &m50.animation;
                    prepareProgram4(&m50.animation, message, p8cd0, p77d0,
                                    D_01B1B42C, D_01B1B400, &D_01B00D40);
                    p7290->v.w = 0.0385f;
                    func_01B19040(message);
                }
                {
                    TypedResourceInit *res = (TypedResourceInit *)m;
                    struct Oef2Hdr *header = D_01B00848;
                    restartNode = &D_01B09B40[0];
                    res->parent = (EgoNode *)D_01B00D00;
                    res->source = &D_01B00AC0;
                    ((TypedResourceInit *)&m50)->target = p7150;
                    ((TypedResourceInit *)&m50)->resource = header;
                    res->index = 2;
                    ((TypedResourceInit *)&m50)->object = restartNode;
                    func_01B187D0((ResourceNodeInit *)res);
                }
                m50.countdown.object = restartNode;
                m50.countdown.frames = 0;
                func_01B18798(&m50.countdown);
            }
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
                    prepareRestart(&m50.animation, message, p90d0, p7d10,
                                   D_01B1B42C, D_01B1B400, &D_01B00D40, 6);
                    func_01B19040(message);
                }
                {
                    Msg50 *m = &m50;
                    TypedResourceInit *res = (TypedResourceInit *)m;
                    ResourceNode *node = &D_01B09B40[2];
                    res->parent = (EgoNode *)D_01B00D00;
                    res->source = &D_01B00AC0;
                    ((TypedResourceInit *)&m50)->target = p5290;
                    ((TypedResourceInit *)&m50)->resource = D_01B00848;
                    res->index = 5;
                    ((TypedResourceInit *)&m50)->object = node;
                    func_01B187D0((ResourceNodeInit *)res);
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
                EgoNdPart_free(&m74);
                m78 = p90d0;
                func_01B19090(&m78);
                m7C = p7d10;
                func_01B16160(&m7C);
                m80 = p7d10;
                func_01B160B8(&m80);
                s4->state = 60;
                goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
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
            sceVu0CopyVector(&p7380->v.x, p5290->position);
            p7bc0->position = p7380;
            m84 = p8fd0;
            func_01B19090(&m84);
            {
                Msg50 *m = &m50;
                {
                    TypedAnimationInit *an = (TypedAnimationInit *)m;
                    ((TypedAnimationInit *)&m50)->object = p8fd0;
                    an->parent = &D_01B00D40;
                    ((TypedAnimationInit *)&m50)->resource = D_01B1B42C;
                    an->data = D_01B1B400;
                    ((TypedAnimationInit *)&m50)->transform = p7bc0;
                    ((TypedAnimationInit *)&m50)->index = 0;
                    func_01B19040((AnimationNodeInit *)an);
                }
                {
                    TypedResourceInit *res = (TypedResourceInit *)m;
                    ResourceNode *node = &D_01B09B40[1];
                    res->parent = (EgoNode *)D_01B00D00;
                    ((TypedResourceInit *)&m50)->source = p7bc0;
                    res->target = D_01B00A30;
                    ((TypedResourceInit *)&m50)->resource = D_01B00848;
                    res->index = 3;
                    ((TypedResourceInit *)&m50)->object = node;
                    func_01B187D0((ResourceNodeInit *)res);
                    m50.countdown.object = node;
                }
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
                EgdBlur2_init(&m->blur);
                START_BLUR_FADE_29(m50, m, colorFade, p6e50, ego_color_scalar_fade_start);
                s4->stateFrames = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->stateFrames >= 30) {
                Msg50 *m = &m50;
                initWhiteFade(p6f50);
                orderWhiteFade(&m50.color, p6f50, &p6f50->target.a);
                r_f2 = 1.0f / 30.0f;
                m50.color.transition = p6f50;
                m->color.step = r_f2;
                m->color.repetitions = 1;
                EgoFlash_start_fade_and_detach(&m->color);
                s4->state++;
            }
            break;
        case 64:
            if (s4->stateFrames >= 58) {
                MsSetChrPos(D_01B00918, s4->vec30);
                sceVu0CopyVector(&targets->center.v, s4->vec40);
                m88 = p8ed0;
                EgoNdPart_free(&m88);
                m8C = p8ed0;
                func_01B19090(&m8C);
                s4->state = 70;
                goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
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
                EgoNdPart_free(&m98);
                m9C = p91d0;
                func_01B19090(&m9C);
                mA0 = p8fd0;
                EgoNdPart_free(&mA0);
                mA4 = p8fd0;
                func_01B19090(&mA4);
                mA8 = p5290;
                EgoThLine_detach(&mA8);
                mAC = p5290;
                func_01B0CE00(&mAC);
                mB0 = p52d0;
                EgoThLine_detach(&mB0);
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
                EgoThTgt_detach(&mC8);
                mCC = p51f0;
                func_01B0EE48(&mCC);
                mD0 = p5240;
                EgoThTgt_detach(&mD0);
                mD4 = p5240;
                func_01B0EE48(&mD4);
                s4->state++;
            }
            break;
        case 72:
            if (s4->stateFrames >= 2) {
                Msg50 *m = &m50;
                initWhiteFadeOut(p6f50);
                orderWhiteFade(&m50.color, p6f50, &p6f50->current.a);
                r_f2 = 0.1f;
                m50.color.transition = p6f50;
                m->color.step = r_f2;
                m->color.repetitions = 1;
                EgoFlash_start_fade_and_detach(&m->color);
                MsSetDamage(D_01B00908, -5, 0);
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
                EgoBgVal_start_fade_with_threshold(&m->lightFade);
                s4->state++;
            }
            break;
        case 73:
            if (s4->stateFrames >= 50) {
                s4->state = 10000;
                goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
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
            EgoListItm_unlink(&mE0);
            break;
        }
    }

    s4->stateFrames = (s32)((u32)s4->stateFrames + 1U);
    s4->totalFrames = (s32)((u32)s4->totalFrames + 1U);
}
