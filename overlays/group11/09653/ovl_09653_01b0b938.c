#include "group_position.h"
#include "ffx/oef2.h"
#include "../../scene_translation.h"
#include "../../scene_controller_state.h"
#include "../../effect_character.h"
#include "../../particle_tracker.h"
#include "../../blur_node.h"
#include "../../model_light_fade.h"
#include "../../color_and_scalar_fade.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_animation_restart.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x0C];
    s32 w28;        /* 0x28 */
    s32 w2C;        /* 0x2C */
} ObjB938;

typedef struct {
    void *p0;
    ObjB938 *obj;
} ArgB938;

typedef BlurPositionNode Node30;


extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern ComponentTransformNode D_01B00AC0;
extern ParticleNode D_01B00D40;
struct Pool;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290;
extern ParticleTracker D_01B052D0;
extern SceneCharacterTransform D_01B06BE0;
extern ModelLight D_01B06D40;
extern BlurNode D_01B06E40;
extern ColorTransition D_01B06F40;
extern u8 D_01B07000[];
extern EgoChr D_01B070A0;
extern SceneTranslation D_01B07140;
extern u8 D_01B07190[];
extern Node30 D_01B07280[9];
extern ComponentTransformNode D_01B077C0[6];
extern AnimationNode D_01B08CC0[6];
extern ResourceNode D_01B09B30[3];
extern SceneControllerState D_01B09BD8; /* Updated by thors_hammer_short_hits_task. */
extern SceneControllerState D_01B09DD0; /* Updated by thors_hammer_short_caster_task. */
extern SceneControllerState D_01B09E08; /* Updated by thors_hammer_short_arcs_task. */
extern SceneControllerState D_01B09E50; /* Updated by thors_hammer_short_camera_task. */

extern int MsGetSummonerNum(int);

extern void thors_hammer_short_arcs_start(void *, void *, void *, void *, void *, void *);
extern void EgoThLine_init(ParticleTrackerInit *);
extern void func_01B0D230(ParticleTracker **);
extern void EgoThLine_detach(ParticleTracker **);
extern void EgoThCst_init(ParticleNodeInit *);
extern void func_01B0EE80(ParticleNode **);
extern void func_01B0F068(ParticleNode **);
extern void EgoThTgt_init(LinkedEffectInit *);
extern void func_01B0F140(LinkedEffectNode **);
extern void EgoThTgt_detach(LinkedEffectNode **);
extern void EgdBlur2_init(BlurNodeInit *);
extern void func_01B0F3A0(BlurNode **);
extern void func_01B0F970(BlurNode **);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoFlash_init(ColorTransitionInit *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
typedef struct {
    EgoChr *object;
    s32 bone;
    float *position;
} BonePositionMessage_09653_01b0b938;

extern void func_01B10BE0(BonePositionMessage_09653_01b0b938 *);
extern void func_01B110E8(CharacterNodeInit *);
extern void func_01B11188(void *);
extern void func_01B11290(void *);
extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);
extern void func_01B14B40(EgoAttachArg *);
extern void func_01B15010(SceneTranslationInit *);
extern void func_01B16360(ComponentTransformInit *);
extern void func_01B163B0(ComponentTransformNode **);
extern void func_01B163E8(EgoIter *);
extern void func_01B16458(ComponentTransformNode **);
extern void func_01B17C18(TransformNodeInit *);

extern void func_01B18A90(ResourceCountdown *);
extern void func_01B18AC8(ResourceNodeInit *);
extern void func_01B19338(AnimationNodeInit *);
extern void func_01B19388(AnimationNode **);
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
    ColorTransitionInit colorInit;
    EgoAttachArg scaleInit;
    CharacterNodeInit character;
    ParticleTrackerInit tracker;
    BlurNodeInit blur;
    SceneTranslationInit translation;
    BonePositionMessage_09653_01b0b938 bonePosition;
    EgoIter visit;
    ColorTransitionMessage color;
    ColorAndScalarFade colorFade;
    LightFadeWithThreshold lightFade;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    AnimationNodeInit animation;
    ParticleNodeInit particle;
    LinkedEffectInit linkedInit;
    ComponentTransformInit transform;
    struct {
        u8 pad00[0x10];
        TransformNodeInit message;
    } m60;
} Msg50;

void thors_hammer_short_scene_task(ArgB938 *arg)
{
    register float rf2 __asm__("$f2");
    /* DEBT(FAKE): Reserve the unused stack prefix before the message at sp+0x50. */
    u8 pad00[0x50];
    Msg50 m50;
    AnimationNode *animationBeforeRestart;
    AnimationNode *trackerAnimationDetach;
    AnimationNode *trackerAnimationAfterDetach;
    ComponentTransformNode *trackerTransformDetach;
    ComponentTransformNode *trackerTransformAfterDetach;
    AnimationNode *previousAnimationBeforeRestart;
    AnimationNode *firstAnimationDetach;
    AnimationNode *firstAnimationAfterDetach;
    BlurNode *blurDetach;
    BlurNode *blurAfterDetach;
    AnimationNode *animationDetach;
    AnimationNode *animationAfterDetach;
    AnimationNode *previousAnimationDetach;
    AnimationNode *previousAnimationAfterDetach;
    ParticleTracker *trackerDetach;
    ParticleTracker *trackerAfterDetach;
    ParticleTracker *secondTrackerDetach;
    ParticleTracker *secondTrackerAfterDetach;
    ParticleNode *particleDetach;
    ParticleNode *particleAfterDetach;
    ParticleNode *secondParticleDetach;
    ParticleNode *secondParticleAfterDetach;
    LinkedEffectNode *linkedDetach;
    LinkedEffectNode *linkedAfterDetach;
    LinkedEffectNode *secondLinkedDetach;
    LinkedEffectNode *secondLinkedAfterDetach;
    void *mE8;
    void *mEC;
    void *mF0;
    ComponentTransformNode *firstComponent = &D_01B077C0[0];
    BlurNode *p6e40 = &D_01B06E40;
    Node30 *p7280 = &D_01B07280[0];
    SceneTranslation *p7140 = &D_01B07140;
    ParticleTracker *p5290 = &D_01B05290;
    ColorTransition *p6f40 = &D_01B06F40;
    EgoChr *p70a0 = &D_01B070A0;
    Node30 *p73d0 = &D_01B07280[7];
    SceneCharacterTransform *p6be0 = &D_01B06BE0;
    Node30 *p7310 = &D_01B07280[3];
    ModelLight *p6d40 = &D_01B06D40;
    Node30 *p72e0 = &D_01B07280[2];
    Node30 *p7370 = &D_01B07280[5];
    Node30 *p73a0 = &D_01B07280[6];
    Node30 *p7400 = &D_01B07280[8];
    ComponentTransformNode *p7bb0 = &D_01B077C0[3];
    ComponentTransformNode *p7d00 = &D_01B077C0[4];
    ParticleNode *p5190 = &D_01B05190;
    struct Pool *effectPool = &D_01B00D80;
    struct Pool *secondaryPool = &D_01B01FE0;
    ParticleNode *p5130 = &D_01B05130;
    LinkedEffectNode *p51f0 = &D_01B051F0[0];
    ParticleTracker *p52d0 = &D_01B052D0;
    LinkedEffectNode *p5240 = &D_01B051F0[1];
    ComponentTransformNode *p7910 = &D_01B077C0[1];
    Node30 *p72b0 = &D_01B07280[1];
    u8 *p7000 = D_01B07000;
    ComponentTransformNode *p7a60 = &D_01B077C0[2];
    ComponentTransformNode *p7e50 = &D_01B077C0[5];
    AnimationNode *firstAnimation = &D_01B08CC0[0];
    AnimationNode *p8ec0 = &D_01B08CC0[2];
    AnimationNode *p8fc0 = &D_01B08CC0[3];
    GroupPosition *firstLinkedSource = &D_01B06E00;
    AnimationNode *p90c0 = &D_01B08CC0[4];
    AnimationNode *p91c0 = &D_01B08CC0[5];
    SceneRotationNode *p7760 = D_01B07760;
    u8 *p7190 = D_01B07190;
    void *p08b0 = D_01B008B0;
    void *p0860 = D_01B00860;
    ObjB938 *s4 = arg->obj;

retry:
    switch (s4->state) {
        case 0:
            if (MsGetSummonerNum(D_01B0090C) == 0xFF) {
                CharacterNodeInit *message = &m50.character;
                message->parent = D_01B00D00;
                message->characterId = 1;
                message->object = p7000;
                m50.character.flags = 0;
                func_01B110E8(message);
            } else {
                s32 v = MsGetSummonerNum(D_01B0090C);
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m50.character.object = p7000;
                m50.character.flags = 0;
                m50.character.characterId = v;
                func_01B110E8(&m->character);
            }
            s4->state = 10;
            /* fallthrough */
        case 10: {
            Msg50 *m = &m50;
            {
                TransformNodeInit *message;
                message = &m50.m60.message;
                m50.m60.message.object = p6be0;
                message->parent = &D_01B00D20;
                message->position = D_01B00A30;
                message->scale = &D_01B00A60;
                m50.m60.message.rotation = p7760;
                func_01B17C18(message);
            }
            {
                SceneTranslationInit *tr = &m50.translation;
                p6be0->character = p70a0->chr;
                tr->parent = &D_01B00D20;
                m50.translation.object = p7140;
                m50.translation.source = &p6be0->node;
                p6be0->joint = 114;
                func_01B15010(&m->translation);
            }
            {
                LinkedEffectInit *li = &m50.linkedInit;
                li->parent = D_01B00D00;
                p7140->translation[0] = -0.25f;
                p7140->translation[1] = 4.0f;
                p7140->translation[2] = -0.1f;
                m50.linkedInit.node = p51f0;
                m50.linkedInit.source = firstLinkedSource;
                m50.linkedInit.link = 0;
                EgoThTgt_init(&m50.linkedInit);
            }
            m->linkedInit.parent = D_01B00D00;
            m50.linkedInit.node = p5240;
            m50.linkedInit.source = p7190;
            m50.linkedInit.link = p51f0;
            EgoThTgt_init(&m50.linkedInit);
            KeThResHd_Init(effectPool, 1, 96);
            KeThResHd_Init(secondaryPool, 4, 64);
            {
                ParticleNodeInit *pn = &m50.particle;
                m50.particle.node = p5130;
                m50.particle.p4C = p5240;
                m->particle.parent = &D_01B00D40;
                m50.particle.p44 = p7140;
                m50.particle.pool = effectPool;
                m50.particle.p40 = p0860;
                m50.particle.p48 = p6be0;
                EgoThCst_init(&m50.particle);
            }
            m->particle.parent = &D_01B00D40;
            m->particle.node = p5190;
            m50.particle.p4C = p5240;
            m50.particle.p44 = p7140;
            m50.particle.pool = secondaryPool;
            m50.particle.p40 = p08b0;
            m50.particle.p48 = p6be0;
            EgoThCst_init(&m50.particle);
            {
                ParticleTrackerInit *message = &m50.tracker;
                message->parent = &D_01B00D40;
                message->node = p5290;
                m50.tracker.particle = p5130;
                EgoThLine_init(message);
            }
            {
                ParticleTrackerInit *message = &m50.tracker;
                message->parent = &D_01B00D40;
                message->node = p52d0;
                m50.tracker.particle = p5130;
                EgoThLine_init(message);
            }
            thors_hammer_short_arcs_start(&D_01B09E08, p5130, p5190, p51f0, p5240, p5290);
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        }
        case 11: {
            Msg50 *m = &m50;
            EgoNode *par = (EgoNode *)D_01B00D00;
            m50.scaleInit.node = &p7280->node;
            m->scaleInit.parent = par;
            func_01B14B40(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m50.transform.object = firstComponent;
            m->transform.componentData = &D_01B00AC0;
            p7280->v.x = 1.0f;
            p7280->v.y = 1.0f;
            p7280->v.w = 0.08000000566244125f;
            p7280->v.z = 1.0f;
            m50.transform.position = p7140;
            m50.transform.rotation = p7760;
            m50.transform.scale = p7280;
            func_01B16360(&m->transform);
            s4->state++;
            /* fallthrough */
        }
        case 12: {
            Msg50 *m = &m50;
            m50.scaleInit.node = &p73d0->node;
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            p73d0->v.w = 0.05f;
            p73d0->v.x = 1.0f;
            p73d0->v.y = 1.0f;
            p73d0->v.z = 1.0f;
            m->scaleInit.node = &p73a0->node;
            func_01B14B40(&m->scaleInit);
            {
                BonePositionMessage_09653_01b0b938 *message = &m50.bonePosition;
                m50.bonePosition.position = &p73a0->v.x;
                m50.bonePosition.bone = D_01B00850[1];
                message->object = p70a0;
                func_01B10BE0(message);
            }
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->object = p7d00;
                p73a0->v.w = 1.0f;
                xf->componentData = &D_01B00AC0;
                ((TypedTransformInit *)&m50)->position = p73a0;
                ((TypedTransformInit *)&m50)->rotation = p7760;
                ((TypedTransformInit *)&m50)->scale = p73d0;
                func_01B16360((ComponentTransformInit *)xf);
            }
            s4->state++;
            /* fallthrough */
        }
        case 13: {
            Msg50 *m = &m50;
            m50.scaleInit.node = &p7370->node;
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            m50.bonePosition.bone = D_01B00850[0];
            m->bonePosition.object = p70a0;
            m50.bonePosition.position = &p7370->v.x;
            func_01B10BE0(&m->bonePosition);
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->object = p7bb0;
                p7370->v.w = 1.0f;
                xf->componentData = &D_01B00AC0;
                ((TypedTransformInit *)&m50)->position = p7370;
                ((TypedTransformInit *)&m50)->rotation = p7760;
                ((TypedTransformInit *)&m50)->scale = p73d0;
                func_01B16360((ComponentTransformInit *)xf);
            }
            s4->state = 20;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        case 20:
            s4->state = 21;
            s4->w2C = 0;
            /* fallthrough */
        case 21:
            s4->state++;
            /* fallthrough */
        case 22: {
            Msg50 *m = &m50;
            m->scaleInit.node = &p72b0->node;
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            {
                ComponentTransformNode *component = &D_01B00AC0;
                m->transform.parent = D_01B00D00;
                m50.transform.object = p7910;
                m->transform.componentData = component;
                p72b0->v.x = 1.0f;
                p72b0->v.y = 1.0f;
                p72b0->v.z = 1.0f;
                p72b0->v.w = 0.03f;
                m50.transform.position = p7140;
                m50.transform.rotation = p7760;
                m50.transform.scale = p72b0;
            }
            func_01B16360(&m->transform);
            s4->w2C = 0;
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
            s4->w2C = 0;
            s4->state = 31;
            /* fallthrough */
        case 31:
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        case 32: {
            Msg50 *m = &m50;
            m->colorInit.transition = p6f40;
            m->colorInit.parent = (EgoNode *)&D_01B00D40;
            EgoFlash_init(&m->colorInit);
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            p6f40->current.a = 128.0f;
            p6f40->current.r = p6f40->current.g = p6f40->current.b = 255.0f;
            p6f40->target.r = p6f40->target.g = p6f40->target.b = 255.0f;
            p6f40->target.a = 0.0f;
            m->scaleInit.node = &p72e0->node;
            func_01B14B40(&m->scaleInit);
            sceVu0CopyVector(&p72e0->v.x, &p7140->node.v);
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            m50.scaleInit.node = &p7310->node;
            func_01B14B40(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m50.transform.object = p7a60;
            m->transform.componentData = &D_01B00AC0;
            p7310->v.x = 1.0f;
            p7310->v.y = 1.0f;
            p7310->v.z = 1.0f;
            p7310->v.w = 0.048f;
            m50.transform.position = p7140;
            m50.transform.rotation = p7760;
            m50.transform.scale = p7310;
            func_01B16360(&m->transform);
            {
                TypedAnimationInit *an = (TypedAnimationInit *)m;
                AnimationPrograms *resource = D_01B1B71C;
                void *table = D_01B1B6F0;
                an->parent = &D_01B00D40;
                an->index = 10;
                ((TypedAnimationInit *)&m50)->resource = resource;
                an->data = table;
                ((TypedAnimationInit *)&m50)->object = p8ec0;
                ((TypedAnimationInit *)&m50)->transform = p7a60;
                func_01B19338((AnimationNodeInit *)an);
            }
            D_01B09E08.state = 10;
            p73d0->v.x = 1.0f;
            p73d0->v.y = 1.0f;
            p73d0->v.z = 1.0f;
            p73d0->v.w = 0.4f;
            s4->state++;
            s4->w2C = 0;
            p7bb0->position = p7140;
            /* fallthrough */
        }
        case 33:
            s4->state = 40;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        case 40: {
            Msg50 *m = &m50;
            m50.scaleInit.node = (EgoNode *)p7400;
            m->scaleInit.parent = (EgoNode *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            {
                TypedTransformInit *xf = (TypedTransformInit *)m;
                ((TypedTransformInit *)&m50)->object = p7e50;
                xf->componentData = &D_01B00AC0;
                p7400->v.x = 1.0f;
                p7400->v.y = 1.0f;
                p7400->v.z = 1.0f;
                p7400->v.w = 0.12f;
                xf->parent = (EgoNode *)D_01B00D00;
                ((TypedTransformInit *)&m50)->position = firstLinkedSource;
                ((TypedTransformInit *)&m50)->rotation = p7760;
                ((TypedTransformInit *)&m50)->scale = p7400;
                func_01B16360((ComponentTransformInit *)xf);
            }
            m->visit.cur = (void *)p7e50;
            m50.visit.mark = 0xFF;
            func_01B163E8(&m->visit);
            {
                TypedAnimationInit *an = (TypedAnimationInit *)m;
                an->parent = &D_01B00D40;
                ((TypedAnimationInit *)&m50)->resource = D_01B1B71C;
                an->data = D_01B1B6F0;
                an->index = 3;
                ((TypedAnimationInit *)&m50)->object = p91c0;
                ((TypedAnimationInit *)&m50)->transform = p7e50;
                func_01B19338((AnimationNodeInit *)an);
            }
            D_01B09BD8.state = 30;
            D_01B09DD0.state = 50;
            s4->w2C = 0;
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
            D_01B09BD8.state = 10;
            s4->w2C = 0;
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
            p7280->v.x = 1.0f;
            p7280->v.y = 1.0f;
            p7280->v.z = 1.0f;
            {
                Msg50 *m = &m50;
                ResourceNode *restartNode;
                {
                    AnimationNodeInit *message = &m50.animation;
                    prepareProgram4(&m50.animation, message, firstAnimation, firstComponent,
                                    D_01B1B71C, D_01B1B6F0, &D_01B00D40);
                    p7280->v.w = 0.0385f;
                    func_01B19338(message);
                }
                {
                    TypedResourceInit *res = (TypedResourceInit *)m;
                    struct Oef2Hdr *header = D_01B00848;
                    restartNode = &D_01B09B30[0];
                    res->parent = (EgoNode *)D_01B00D00;
                    res->source = &D_01B00AC0;
                    ((TypedResourceInit *)&m50)->target = p7140;
                    ((TypedResourceInit *)&m50)->resource = header;
                    res->index = 2;
                    ((TypedResourceInit *)&m50)->object = restartNode;
                    func_01B18AC8((ResourceNodeInit *)res);
                }
                m50.countdown.object = restartNode;
                m50.countdown.frames = 0;
                func_01B18A90(&m50.countdown);
            }
            s4->w2C = 0;
            s4->state++;
            break;
        }
        case 52:
            if (p7310->v.w > 0.03f) {
                p7310->v.w -= 0.001f;
            }
            if (s4->w2C >= 67) {
                p73d0->v.x = 1.0f;
                p73d0->v.y = 1.0f;
                p73d0->v.z = 1.0f;
                D_01B09DD0.state = 60;
                D_01B09E08.state = 30;
                D_01B09E50.state = 400;
                p7d00->position = p5290;
                animationBeforeRestart = p90c0;
                p73d0->v.w = 0.044999998062849045f;
                func_01B19388(&animationBeforeRestart);
                {
                    AnimationNodeInit *message = &m50.animation;
                    prepareRestart(&m50.animation, message, p90c0, p7d00,
                                   D_01B1B71C, D_01B1B6F0, &D_01B00D40, 6);
                    func_01B19338(message);
                }
                {
                    Msg50 *m = &m50;
                    TypedResourceInit *res = (TypedResourceInit *)m;
                    ResourceNode *node = &D_01B09B30[2];
                    res->parent = (EgoNode *)D_01B00D00;
                    res->source = &D_01B00AC0;
                    ((TypedResourceInit *)&m50)->target = p5290;
                    ((TypedResourceInit *)&m50)->resource = D_01B00848;
                    res->index = 5;
                    ((TypedResourceInit *)&m50)->object = node;
                    func_01B18AC8((ResourceNodeInit *)res);
                }
                m50.countdown.frames = 0;
                m50.countdown.object = &D_01B09B30[2];
                func_01B18A90(&m50.countdown);
                s4->state++;
            }
            break;
        case 53:
            if (p5290->flags & 1) {
                trackerAnimationDetach = p90c0;
                EgoNdPart_free(&trackerAnimationDetach);
                trackerAnimationAfterDetach = p90c0;
                func_01B19388(&trackerAnimationAfterDetach);
                trackerTransformDetach = p7d00;
                func_01B16458(&trackerTransformDetach);
                trackerTransformAfterDetach = p7d00;
                func_01B163B0(&trackerTransformAfterDetach);
                s4->state = 60;
                goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
            }
            break;
        case 60:
            s4->state = 61;
            /* fallthrough */
        case 61: {
            p73d0->v.w = 0.28f;
            p73d0->v.x = 1.0f;
            p73d0->v.y = 1.0f;
            p73d0->v.z = 1.0f;
            sceVu0CopyVector(&p7370->v.x, p5290->position);
            p7bb0->position = p7370;
            previousAnimationBeforeRestart = p8fc0;
            func_01B19388(&previousAnimationBeforeRestart);
            {
                Msg50 *m = &m50;
                {
                    TypedAnimationInit *an = (TypedAnimationInit *)m;
                    ((TypedAnimationInit *)&m50)->object = p8fc0;
                    an->parent = &D_01B00D40;
                    ((TypedAnimationInit *)&m50)->resource = D_01B1B71C;
                    an->data = D_01B1B6F0;
                    ((TypedAnimationInit *)&m50)->transform = p7bb0;
                    ((TypedAnimationInit *)&m50)->index = 0;
                    func_01B19338((AnimationNodeInit *)an);
                }
                {
                    TypedResourceInit *res = (TypedResourceInit *)m;
                    ResourceNode *node = &D_01B09B30[1];
                    res->parent = (EgoNode *)D_01B00D00;
                    ((TypedResourceInit *)&m50)->source = p7bb0;
                    res->target = D_01B00A30;
                    ((TypedResourceInit *)&m50)->resource = D_01B00848;
                    res->index = 3;
                    ((TypedResourceInit *)&m50)->object = node;
                    func_01B18AC8((ResourceNodeInit *)res);
                    m50.countdown.object = node;
                }
                m50.countdown.frames = 0;
                func_01B18A90(&m->countdown);
            }
            s4->w2C = 0;
            s4->state++;
            break;
        }
        case 62:
            if (s4->w2C >= 8) {
                Msg50 *m = &m50;
                m50.blur.position = p7370;
                m->blur.parent = &D_01B00D40;
                m->blur.transform = &D_01B00AC0;
                m50.blur.object = p6e40;
                EgdBlur2_init(&m->blur);
                START_BLUR_FADE_29(m50, m, colorFade, p6e40, ego_color_scalar_fade_start);
                s4->w2C = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->w2C >= 30) {
                Msg50 *m = &m50;
                initWhiteFade(p6f40);
                orderWhiteFade(&m50.color, p6f40, &p6f40->target.a);
                rf2 = 1.0f / 30.0f;
                m50.color.transition = p6f40;
                m->color.step = rf2;
                m->color.repetitions = 1;
                EgoFlash_start_fade_and_detach(&m->color);
                s4->state++;
            }
            break;
        case 64:
            if (s4->w2C >= 58) {
                firstAnimationDetach = p8ec0;
                EgoNdPart_free(&firstAnimationDetach);
                firstAnimationAfterDetach = p8ec0;
                func_01B19388(&firstAnimationAfterDetach);
                s4->state = 70;
                goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
            }
            break;
        case 70:
            D_01B09BD8.state = 20;
            D_01B09E50.state = 700;
            s4->w2C = 0;
            s4->state++;
            break;
        case 71:
            if (s4->w2C > 0) {
                blurDetach = p6e40;
                func_01B0F970(&blurDetach);
                blurAfterDetach = p6e40;
                func_01B0F3A0(&blurAfterDetach);
                animationDetach = p91c0;
                EgoNdPart_free(&animationDetach);
                animationAfterDetach = p91c0;
                func_01B19388(&animationAfterDetach);
                previousAnimationDetach = p8fc0;
                EgoNdPart_free(&previousAnimationDetach);
                previousAnimationAfterDetach = p8fc0;
                func_01B19388(&previousAnimationAfterDetach);
                trackerDetach = p5290;
                EgoThLine_detach(&trackerDetach);
                trackerAfterDetach = p5290;
                func_01B0D230(&trackerAfterDetach);
                secondTrackerDetach = p52d0;
                EgoThLine_detach(&secondTrackerDetach);
                secondTrackerAfterDetach = p52d0;
                func_01B0D230(&secondTrackerAfterDetach);
                particleDetach = p5130;
                func_01B0F068(&particleDetach);
                particleAfterDetach = p5130;
                func_01B0EE80(&particleAfterDetach);
                secondParticleDetach = p5190;
                func_01B0F068(&secondParticleDetach);
                secondParticleAfterDetach = p5190;
                func_01B0EE80(&secondParticleAfterDetach);
                linkedDetach = p51f0;
                EgoThTgt_detach(&linkedDetach);
                linkedAfterDetach = p51f0;
                func_01B0F140(&linkedAfterDetach);
                secondLinkedDetach = p5240;
                EgoThTgt_detach(&secondLinkedDetach);
                secondLinkedAfterDetach = p5240;
                func_01B0F140(&secondLinkedAfterDetach);
                s4->state++;
            }
            break;
        case 72:
            if (s4->w2C >= 2) {
                Msg50 *m = &m50;
                initWhiteFadeOut(p6f40);
                orderWhiteFade(&m50.color, p6f40, &p6f40->current.a);
                rf2 = 0.1f;
                m50.color.transition = p6f40;
                m->color.step = rf2;
                m->color.repetitions = 1;
                EgoFlash_start_fade_and_detach(&m->color);
                s4->state++;
            }
            break;
        case 73:
            if (s4->w2C >= 75) {
                Msg50 *m = &m50;
                p6d40->factors[3] = 1.0f;
                p6d40->factors[2] = 1.0f;
                p6d40->factors[1] = 1.0f;
                p6d40->factors[0] = 1.0f;
                p6d40->color[2] = 1.0f;
                p6d40->color[1] = 1.0f;
                p6d40->color[0] = 1.0f;
                m50.lightFade.fade.object = p6d40;
                m->lightFade.fade.rate = 0.1f;
                m->lightFade.endThreshold = 1.0f;
                m50.lightFade.fade.mode = 0;
                EgoBgVal_start_fade_with_threshold(&m->lightFade);
                s4->state++;
            }
            break;
        case 74:
            if (s4->w2C >= 90) {
                s4->state = 10000;
                goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
            }
            break;
        case 10000:
            D_01B09DD0.state = 10000;
            D_01B09BD8.state = 10000;
            D_01B09E08.state = 10000;
            D_01B09E50.state = 10000;
            mE8 = p7000;
            func_01B11290(&mE8);
            mEC = p7000;
            func_01B11188(&mEC);
            mF0 = arg->p0;
            EgoListItm_unlink(&mF0);
            break;
    }

    s4->w28 = (s32)((u32)s4->w28 + 1U);
    s4->w2C = (s32)((u32)s4->w2C + 1U);
}
