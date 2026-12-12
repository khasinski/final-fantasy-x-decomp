#include "../../scene_translation.h"
#include "../../model_light_fade.h"
/* Group 11 effect 09208. State controller at 0x01B0DFA0.
 * The outer dispatch has 33 explicit state values. The controller signals three
 * companion callbacks through their state fields and also writes D_01B0BA10.
 */
#include "../../p6_overlay.h"
#include "../../particle_tracker.h"
#include "../../effect_resource_nodes.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../blur_node.h"
#include "../../transform_node_init.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    s32 totalFrames;
    s32 stateFrames;
    float position[4];
    float savedVector[4];
} SceneController;

typedef struct {
    void *node;
    SceneController *object;
} EffectUpdate;

#ifndef NULL
#define NULL ((void *)0)
#endif

struct Oef2Hdr;
struct Chr;

/* 01B0CD88 installs the five supplied scene links at 0x1C through 0x2C. */
typedef struct {
    u8 pad00[0x18];
    int state;
    void *firstNode;
    void *secondNode;
    void *firstEffect;
    void *secondEffect;
    void *controller;
    u8 pad30[0x0C];
    int w3C;
} SceneEffectGroup;

extern void func_0014D3F0(int, int, int);
extern int func_001AF358(void);
extern int func_001B6790(int, float *);
extern void MsSetChrPos(int, float *);
extern int func_001C5E90(int, int, int);
extern void func_001CE2F0(int, int);
/* Both calls pass the full script word in a0 and consume the returned v0. */
extern int MsGetSummonerNum(int);
struct Pool;
extern void func_00282060(struct Pool *, u8, u8);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0CD88(SceneEffectGroup *object, void *firstEffect, void *secondEffect,
                          void *firstNode, void *secondNode, void *controller);
extern void func_01B0FCC8(ParticleTrackerInit *);
extern void func_01B0FD48(void *);
extern void func_01B0FE70(void *);
extern void func_01B0FED8(void *);
extern void func_01B11A10(ParticleNodeInit *);
extern void func_01B11AD0(void *);
extern void func_01B11CB8(void *);
extern void func_01B11D20(LinkedEffectInit *);
extern void func_01B11D90(void *);
extern void func_01B11EE0(void *);
extern void func_01B11F68(BlurNodeInit *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void func_01B12628(ColorAndScalarFade *);
extern void func_01B126B0(ColorTransitionInit *);
extern void func_01B128A8(ColorTransitionMessage *);
extern void func_01B128F8(ColorTransitionMessage *);
/* 13830 forwards to 15B00, which passes character->chr and the bone
 * to func_00107428 with a null input and the supplied output vector. */
typedef struct {
    P5Chr *character;
    int bone;
    P6Vec *out;
} SceneBonePosition;

extern void func_01B13830(SceneBonePosition *);

extern void func_01B13D38(CharacterNodeInit *);
extern void func_01B13DD8(void *);
extern int func_01B13EE0(void *);
extern void func_01B16AD8(ModelLightInit *);

extern void func_01B16C08(LightFadeSetup *);

extern void func_01B16CE8(LightFadeWithThreshold *);
extern int func_01B17790(void *);

extern void func_01B18FB0(P6LinkArg *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);
extern void func_01B1A868(TransformNodeInit *);

extern void func_01B1B6E0(ResourceCountdown *);
extern void func_01B1B718(ResourceNodeInit *);
extern void func_01B1BF88(P6PartArg *);
extern void func_01B1BFD8(void *);
extern void func_01B1C0E0(void *);
extern void func_01B1CFE0(void *);

/* CE38's three 09140 symbols resolve to the same address. DFA0 forms
 * 091D0 as 09140 + 0x90 and uses 09200 for another scale node. The
 * 0x30 stride is observable; the original array boundaries are inferred. */
extern P6Node30 D_01B09080[4];
extern P6Node30 D_01B09140[5];
/* DEBT(ORDER): The linker aliases nodes 1 and 2 at their array addresses.
 * Separate references preserve the two address loads in each bone setup. */
extern P6Node30 D_01B09170;
extern P6Node30 D_01B091A0;

extern ModelLight D_01B08B40;

extern ColorTransition D_01B08D40;
extern int D_01B00904;
extern P6Node D_01B00CF0;
extern P5Chr D_01B08E00;
extern P6Node D_01B00D30;
typedef struct {
    u8 pad00[0x16B0];
    float position[4];
} ScenePositionSource;

extern ScenePositionSource D_01B07240;
extern unsigned char D_01B00910;
extern P6Node30 D_01B08C00;
extern unsigned char D_01B00A50[];
extern unsigned char D_01B00A20[];

extern SceneCharacterTransform D_01B089E0;
extern P6RotNode30 D_01B09560;

extern P5Chr D_01B08EA0;
extern void func_01B17C60(SceneTranslationInit *);
extern SceneTranslation D_01B08F40[2];
extern LinkedEffectNode D_01B06FE0;
extern LinkedEffectNode D_01B07030;
extern struct Pool D_01B00D70;
extern struct Pool D_01B025D0;
extern ParticleNode D_01B06F20;
extern unsigned char D_01B00860[];
extern ParticleNode D_01B06F80;
extern unsigned char D_01B008B0[];
typedef union {
    P6Node30 position;
    ParticleTracker tracker;
} ScenePositionEffect;

extern ScenePositionEffect D_01B07080[2];
extern SceneEffectGroup D_01B0BC08;
extern struct Oef2Hdr *D_01B00848;
extern P6Obj150 D_01B00AB0;
extern ResourceNode D_01B0B8C0[5];
/* Registered by 01B0C710. Its callback dispatches on the state at +0x18. */
typedef struct {
    u8 pad00[0x18];
    int state;
    P5Chr *character;
} CharacterController;
extern CharacterController D_01B0B9D8;
extern P6Obj150 D_01B095C0[6];
extern P6PartObj D_01B0AAC0[6];
extern P6PartRes *D_01B1E36C;
extern struct HeapMgr D_01B1E340;
extern int D_01B00854;
extern int D_01B00850;

/* 01B0DF40 installs the 01B0CE38 callback and sets its initial state to 100. */
typedef struct {
    u8 pad00[0x18];
    int state;
} CompanionController;
extern CompanionController D_01B0BC50;

extern CompanionController D_01B0BA10;

extern BlurNode D_01B08C40;

static inline void prepareSceneParticle(P6PartArg *particle, P6PartObj *object,
                                        P6Obj150 *transform, int index)
{
    particle->obj = object;
    particle->parent = &D_01B00D30;
    particle->transform = transform;
    particle->res = D_01B1E36C;
    particle->heap = &D_01B1E340;
    particle->idx = index;
}

typedef union {
    union {
        void *pointer;
        u32 word;
    } slots[8];
    ParticleTrackerInit tracker;
    ParticleNodeInit pathParticle;
    LinkedEffectInit linked;
    ColorAndScalarFade colorAndScalar;
    BlurNodeInit blurInit;
    ColorTransitionInit colorInit;
    ColorTransitionMessage color;
    LightFadeSetup light;
    ModelLightInit lightInit;
    LightFadeWithThreshold lightThreshold;
    SceneTranslationInit translation;
    TransformNodeInit transform;
    P6LinkArg component;
    /* State 0 reuses the callback argument as two adjacent vectors. */
    struct {
        float adjusted[4];
        float offset[4];
    } position;
    P6PartArg particle;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    CharacterNodeInit character;
    SceneBonePosition bone;
} SceneCommand;

void ovl_09208_dfa0(EffectUpdate *update)
{
    u8 pad00[0x50];
    SceneCommand command;
    void *m70;
    void *m74;
    void *m78;
    void *m7C;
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
    void *mD8;
    void *mDC;
    void *mE0;
    s32 frame;
    u32 state;
    SceneController *object;
    P6Node30 *center = &D_01B09140[0];
    P6Node30 *particleScale = center + 3;
    ModelLight *lighting = &D_01B08B40;
    P5Chr *sceneCharacter = &D_01B08E00;
    ColorTransition *color = &D_01B08D40;
    P6Obj150 *particleTransform2 = &D_01B095C0[2];
    P6Obj150 *particleTransform3 = &D_01B095C0[3];
    P6Obj150 *particleTransform4 = &D_01B095C0[4];
    P6PartObj *particleObject0 = &D_01B0AAC0[0];
    P6PartObj *particleObject4 = &D_01B0AAC0[4];
    P6Node30 *scaleNode0 = &D_01B09080[0];
    P6Node30 *copiedPosition = &D_01B09080[2];
    P6Node30 *scaleNode3 = &D_01B09080[3];
    P6Node30 *vectorNode1 = center + 1;
    SceneTranslation *translation0 = &D_01B08F40[0];
    ScenePositionEffect *positionEffect1 = &D_01B07080[1];
    P6Node30 *node8c00 = &D_01B08C00;
    SceneCharacterTransform *characterTransform = &D_01B089E0;
    SceneTranslation *translation1 = &D_01B08F40[1];
    LinkedEffectNode *linked0 = &D_01B06FE0;
    LinkedEffectNode *linked1 = &D_01B07030;
    ParticleNode *particle0 = &D_01B06F20;
    ParticleNode *particle1 = &D_01B06F80;
    struct Pool *pool0 = &D_01B00D70;
    struct Pool *pool1 = &D_01B025D0;
    P6Node30 *node91a0 = center + 2;
    P6Node30 *node9200 = center + 4;
    P6PartObj *particleObject3 = &D_01B0AAC0[3];
    ScenePositionEffect *positionEffect0 = &D_01B07080[0];
    P6PartObj *particleObject5 = &D_01B0AAC0[5];
    P6Obj150 *particleTransform0 = &D_01B095C0[0];
    P6Obj150 *particleTransform1 = &D_01B095C0[1];
    P6Obj150 *particleTransform5 = &D_01B095C0[5];
    P6Node30 *scaleNode1 = &D_01B09080[1];
    P5Chr *chr8ea0 = &D_01B08EA0;
    BlurNode *blur = &D_01B08C40;
    P6RotNode30 *rotation = &D_01B09560;
    ScenePositionSource *source7240 = &D_01B07240;
    object = update->object;
dispatch:
    state = object->state;
    switch (state) {
    default:
        frame = object->stateFrames;
        break;
    case 0x0: {
        SceneCommand *message;
        float *effectVector;
        float *position = object->position;
        if (MsGetSummonerNum(D_01B00904) == 0xFF) {
            message = &command;
            message->character.parent = &D_01B00CF0;
            message->character.characterId = 1;
            command.character.object = sceneCharacter;
            command.character.flags = 0;
            func_01B13D38(&message->character);
        } else {
            int summonerId = MsGetSummonerNum(D_01B00904);
            message = &command;
            message->character.parent = &D_01B00CF0;
            command.character.characterId = summonerId;
            command.character.object = sceneCharacter;
            command.character.flags = 0;
            func_01B13D38(&message->character);
        }
        command.lightInit.object = lighting;
        message->lightInit.parent = &D_01B00D30;
        effectVector = source7240->position;
        func_01B16AD8(&command.lightInit);
        lighting->factors[3] = 0.3f;
        lighting->factors[2] = 0.3f;
        lighting->factors[1] = 0.3f;
        lighting->factors[0] = 0.3f;
        lighting->color[2] = 0.3f;
        lighting->color[1] = 0.3f;
        lighting->color[0] = 0.3f;
        {
            message->light.rate = 0.02f;
            command.light.object = lighting;
            command.light.mode = 0;
            func_01B16C08(&message->light);
        }
        {
            command.position.offset[0] = 0.0f;
            command.position.offset[1] = 0.0f;
            command.position.offset[2] = 0.0f;
            command.position.offset[3] = 0.0f;
            func_001B6790(D_01B00910, position);
            func_002DD0B0(object->savedVector, effectVector);
            if (func_001AF358() == 0x01590000) {
                command.position.offset[2] += 80.0f;
                func_002DD020(message->position.adjusted, position, message->position.offset);
                MsSetChrPos(D_01B00910, message->position.adjusted);
                func_002DD020(effectVector, effectVector, message->position.offset);
            }
        }
        command.slots[0].pointer = node8c00;
        message->slots[1].pointer = &D_01B00CF0;
        command.slots[2].pointer = source7240;
        func_01B0FED8(message);
        {
            message->transform.parent = &D_01B00CF0;
            message->transform.position = D_01B00A20;
            message->transform.scale = D_01B00A50;
            command.transform.object = characterTransform;
            command.transform.rotation = rotation;
            func_01B1A868(&message->transform);
        }
        D_01B089E0.joint = 0x72;
        command.translation.source = &D_01B089E0.node;
        D_01B089E0.character = D_01B08EA0.chr;
        message->translation.parent = &D_01B00CF0;
        command.translation.object = translation0;
        func_01B17C60(&message->translation);
        translation0->translation[0] = -0.05f;
        translation0->translation[1] = 3.8f;
        /* Typed store, outside the union alias set. */
        ((SceneTranslationInit *)message)->parent = &D_01B00CF0;
        translation0->translation[2] = -0.1f;
        command.translation.object = translation1;
        command.translation.source = &characterTransform->node;
        func_01B17C60(&message->translation);
        translation1->translation[0] = -0.55f;
        translation1->translation[1] = 15.0f;
        translation1->translation[2] = -0.1f;
        message->linked.parent = &D_01B00CF0;
        command.linked.node = linked0;
        command.linked.source = node8c00;
        command.linked.link = 0;
        func_01B11D20(&message->linked);
        message->linked.parent = &D_01B00CF0;
        command.linked.node = linked1;
        command.linked.source = translation1;
        command.linked.link = linked0;
        func_01B11D20(&message->linked);
        func_00282060(pool0, 1, 0x80);
        func_00282060(pool1, 4, 0x60);
        message->pathParticle.node = particle0;
        message->pathParticle.parent = (ParticleNode *)&D_01B00D30;
        message->pathParticle.p4C = linked1;
        command.pathParticle.p44 = translation0;
        message->pathParticle.pool = pool0;
        message->pathParticle.p40 = D_01B00860;
        message->pathParticle.p48 = characterTransform;
        func_01B11A10(&message->pathParticle);
        command.pathParticle.node = particle1;
        command.pathParticle.p4C = linked1;
        message->pathParticle.parent = (ParticleNode *)&D_01B00D30;
        command.pathParticle.pool = pool1;
        command.pathParticle.p44 = translation0;
        command.pathParticle.p40 = D_01B008B0;
        command.pathParticle.p48 = characterTransform;
        func_01B11A10(&message->pathParticle);
        message->tracker.parent = (ParticleNode *)&D_01B00D30;
        command.tracker.node = &positionEffect0->tracker;
        command.tracker.particle = particle0;
        func_01B0FCC8(&message->tracker);
        message->tracker.parent = (ParticleNode *)&D_01B00D30;
        command.tracker.node = &positionEffect1->tracker;
        command.tracker.particle = particle0;
        func_01B0FCC8(&message->tracker);
        func_01B0CD88(&D_01B0BC08, particle0, particle1,
                      linked0, linked1, positionEffect0);
        message->resource.parent = &D_01B00CF0;
        message->resource.source = &D_01B00AB0;
        command.resource.object = &D_01B0B8C0[0];
        message->resource.target = &D_01B09140[0];
        command.resource.resource = D_01B00848;
        command.resource.index = 0;
        func_01B1B718(&message->resource);
        command.countdown.object = &D_01B0B8C0[0];
        command.countdown.frames = 0;
        func_01B1B6E0(&message->countdown);
        D_01B0B9D8.state = 0xA;
        object->state = 0xAU;
        object->stateFrames = 0;
        goto dispatch;
    }
    case 0xA:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            func_0014D3F0(7, 0, (int)op_oef2_a_get(D_01B00848, 5, 0));
            goto advanceState;
        }
        break;
    case 0xB:
        frame = object->stateFrames;
        if (frame >= 0x19) {
            SceneCommand *message = &command;
            command.slots[0].pointer = scaleNode0;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            command.component.obj = particleTransform0;
            message->component.parent = &D_01B00AB0;
            scaleNode0->v.z = 1.0f;
            scaleNode0->v.w = 0.080000006f;
            command.component.n0 = &translation0->node;
            command.component.n1 = rotation;
            message->component.ringParent = &D_01B00CF0;
            command.component.n2 = scaleNode0;
            scaleNode0->v.x = 1.0f;
            scaleNode0->v.y = 1.0f;
            func_01B18FB0(&message->component);
            prepareSceneParticle(&message->particle, particleObject0, particleTransform0, 5);
            func_01B1BF88(&message->particle);
            goto advanceState;
        }
        break;
    case 0xC:
        frame = object->stateFrames;
        if (frame >= 0x35) {
            SceneCommand *message = &command;
            P6PartObj *particle = particleObject4;
            command.slots[0].pointer = particleScale;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            particleScale->v.x = 1.0f;
            particleScale->v.w = 0.05f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            command.slots[0].pointer = node91a0;
            command.slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            command.bone.character = chr8ea0;
            command.bone.bone = D_01B00854;
            command.bone.out = &node91a0->v;
            func_01B13830(&message->bone);
            command.component.obj = particleTransform4;
            message->component.parent = &D_01B00AB0;
            node91a0->v.w = 1.0f;
            message->component.ringParent = &D_01B00CF0;
            command.component.n0 = &D_01B091A0;
            command.component.n1 = rotation;
            command.component.n2 = particleScale;
            func_01B18FB0(&message->component);
            command.particle.obj = particle;
            command.particle.transform = particleTransform4;
            message->particle.parent = &D_01B00D30;
            command.particle.res = D_01B1E36C;
            command.particle.heap = &D_01B1E340;
            command.particle.idx = 8;
            func_01B1BF88(&message->particle);
            goto advanceState;
        }
        break;
    case 0xD:
        frame = object->stateFrames;
        if (frame >= 0x36) {
            SceneCommand *message = &command;
            command.slots[0].pointer = vectorNode1;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            command.bone.bone = D_01B00850;
            command.bone.out = &vectorNode1->v;
            command.bone.character = chr8ea0;
            func_01B13830(&message->bone);
            command.component.obj = particleTransform3;
            message->component.parent = &D_01B00AB0;
            message->component.ringParent = &D_01B00CF0;
            command.component.n0 = &D_01B09170;
            vectorNode1->v.w = 1.0f;
            command.component.n1 = rotation;
            command.component.n2 = particleScale;
            func_01B18FB0(&message->component);
            prepareSceneParticle(&command.particle, particleObject3, particleTransform3, 8);
            func_01B1BF88(&message->particle);
            object->state = 0x14U;
            goto dispatch;
        }
        break;
    case 0x14:
        object->stateFrames = 0;
        object->state = 0x15U;
        /* fall through */
    case 0x15:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            D_01B0BC50.state = 0x96;
            goto advanceState;
        }
        break;
    case 0x16:
        frame = object->stateFrames;
        if (frame >= 0x14) {
            SceneCommand *message = &command;
            command.slots[0].pointer = scaleNode1;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            command.component.obj = particleTransform1;
            message->component.parent = &D_01B00AB0;
            command.component.n2 = scaleNode1;
            scaleNode1->v.z = 1.0f;
            scaleNode1->v.w = 0.03f;
            message->component.ringParent = &D_01B00CF0;
            command.component.n0 = &translation0->node;
            command.component.n1 = rotation;
            scaleNode1->v.x = 1.0f;
            scaleNode1->v.y = 1.0f;
            func_01B18FB0(&message->component);
            message->particle.idx = 7;
            message->particle.parent = &D_01B00D30;
            command.particle.obj = &D_01B0AAC0[1];
            command.particle.res = D_01B1E36C;
            command.particle.transform = particleTransform1;
            command.particle.heap = &D_01B1E340;
            func_01B1BF88(&message->particle);
            object->stateFrames = 0;
            frame = 0;
            object->state = (u32)(object->state + 1);
            break;
        }
        break;
    case 0x17:
        frame = object->stateFrames;
        if (frame >= 0x1E) {
            object->state = (u32)(state + 1);
        }
        break;
    case 0x18:
        frame = object->stateFrames;
        if (frame >= 0x49) {
            object->state = 0x1EU;
            goto dispatch;
        }
        break;
    case 0x1E:
        object->state = 0x1FU;
        object->stateFrames = 0;
        /* fall through */
    case 0x1F:
        frame = object->stateFrames;
        if (frame >= 5) {
            D_01B0B9D8.state = 0x1E;
            frame = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
            break;
        }
        break;
    case 0x20:
        frame = object->stateFrames;
        if (frame >= 9) {
            SceneCommand *message = &command;
            command.colorInit.transition = color;
            message->colorInit.parent = &D_01B00D30;
            func_01B126B0(&message->colorInit);
            color->current.a = 128.0f;
            command.color.transition = color;
            message->color.step = 1.0f / 24.0f;
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.a = 0.0f;
            color->target.r = 255.0f;
            message->color.repetitions = 1;
            func_01B128A8(&message->color);
            command.slots[0].pointer = copiedPosition;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            func_002DD0B0(&copiedPosition->v, &translation0->node.v);
            command.slots[0].pointer = scaleNode3;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            command.component.obj = particleTransform2;
            scaleNode3->v.w = 0.048f;
            message->component.n2 = scaleNode3;
            scaleNode3->v.x = 1.0f;
            scaleNode3->v.y = 1.0f;
            scaleNode3->v.z = 1.0f;
            message->component.ringParent = &D_01B00CF0;
            message->component.n1 = rotation;
            message->component.parent = &D_01B00AB0;
            message->component.n0 = &translation0->node;
            func_01B18FB0(&message->component);
            command.particle.obj = &D_01B0AAC0[2];
            command.particle.res = D_01B1E36C;
            message->particle.parent = &D_01B00D30;
            command.particle.transform = particleTransform2;
            message->particle.heap = &D_01B1E340;
            command.particle.idx = 2;
            func_01B1BF88(&message->particle);
            particleScale->v.w = 0.4f;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleTransform3->n0 = &translation0->node;
            m70 = particleObject3;
            func_01B1BFD8(&m70);
            command.particle.res = D_01B1E36C;
            command.particle.obj = particleObject3;
            message->particle.parent = &D_01B00D30;
            command.particle.transform = particleTransform3;
            message->particle.heap = &D_01B1E340;
            message->particle.idx = 9;
            func_01B1BF88(&message->particle);
            message->resource.source = &D_01B00AB0;
            message->resource.parent = &D_01B00CF0;
            message->resource.target = translation0;
            command.resource.resource = D_01B00848;
            command.resource.index = 1;
            command.resource.object = &D_01B0B8C0[1];
            func_01B1B718(&message->resource);
            command.countdown.object = &D_01B0B8C0[1];
            command.countdown.frames = 0;
            func_01B1B6E0(&message->countdown);
            D_01B0BC08.state = 0xA;
            frame = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
            break;
        }
        break;
    case 0x21:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            object->state = 0x28U;
            goto dispatch;
        }
        break;
    case 0x28: {
        SceneCommand *message = &command;
        command.slots[0].pointer = node9200;
        message->slots[1].pointer = &D_01B00CF0;
        func_01B17790(message);
        command.component.obj = particleTransform5;
        message->component.parent = &D_01B00AB0;
        node9200->v.w = 0.12f;
        message->component.ringParent = &D_01B00CF0;
        command.component.n0 = node8c00;
        command.component.n1 = rotation;
        command.component.n2 = node9200;
        node9200->v.x = 1.0f;
        node9200->v.y = 1.0f;
        node9200->v.z = 1.0f;
        func_01B18FB0(&message->component);
        message->particle.parent = &D_01B00D30;
        command.particle.transform = particleTransform5;
        command.particle.res = D_01B1E36C;
        command.particle.idx = 3;
        command.particle.obj = particleObject5;
        command.particle.heap = &D_01B1E340;
        func_01B1BF88(&message->particle);
        D_01B0BA10.state = 0x1E;
        frame = 0;
        object->stateFrames = 0;
        object->state = (u32)(object->state + 1);
            break;
    }
    case 0x29:
        frame = object->stateFrames;
        if (frame >= 0x1E) {
            D_01B0BC50.state = 0xC8;
            goto advanceState;
        }
        break;
    case 0x2A:
        frame = object->stateFrames;
        if (frame >= 0x32) {
            D_01B0B9D8.state = 0x32;
            goto advanceState;
        }
        break;
    case 0x2B:
        frame = object->stateFrames;
        if (frame >= 0x46) {
            D_01B0BA10.state = 0xA;
            D_01B0BC50.state = 0xB4;
            frame = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
            break;
        }
        break;
    case 0x2C:
        frame = object->stateFrames;
        if (frame >= 0x78) {
            object->state = 0x32U;
            goto dispatch;
        }
        break;
    case 0x32:
        object->state = 0x33U;
        /* fall through */
    case 0x33: {
        func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00848, 5, 0));
        D_01B0BC50.state = 0x19A;
        scaleNode0->v.w = 0.0385f;
        scaleNode0->v.x = 1.0f;
        scaleNode0->v.y = 1.0f;
        scaleNode0->v.z = 1.0f;
        m74 = particleObject0;
        func_01B1BFD8(&m74);
        {
            SceneCommand *message = &command;
            command.particle.obj = particleObject0;
            message->particle.parent = &D_01B00D30;
            command.particle.res = D_01B1E36C;
            message->particle.heap = &D_01B1E340;
            message->particle.transform = particleTransform0;
            message->particle.idx = 4;
            func_01B1BF88(&message->particle);
            message->resource.resource = D_01B00848;
            message->resource.parent = &D_01B00CF0;
            message->resource.source = &D_01B00AB0;
            message->resource.target = translation0;
            message->resource.index = 2;
            message->resource.object = &D_01B0B8C0[2];
            func_01B1B718(&message->resource);
            message->countdown.object = &D_01B0B8C0[2];
            command.countdown.frames = 0;
            func_01B1B6E0(&message->countdown);
        }
        frame = 0;
        object->stateFrames = 0;
        object->state = (u32)(object->state + 1);
            break;
    }
    case 0x34:
        if (scaleNode3->v.w > 0.03f) {
            scaleNode3->v.w = (float)(scaleNode3->v.w - 0.001f);
        }
        frame = object->stateFrames;
        if (frame >= 0x43) {
            SceneCommand *message = &command;
            D_01B0BC50.state = 0x190;
            D_01B0B9D8.state = 0x3C;
            D_01B0BC08.state = 0x1E;
            particleScale->v.w = 0.044999998f;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleTransform4->n0 = &positionEffect0->position;
            m78 = particleObject4;
            func_01B1BFD8(&m78);
            message->particle.parent = &D_01B00D30;
            command.particle.res = D_01B1E36C;
            command.particle.transform = particleTransform4;
            command.particle.heap = &D_01B1E340;
            command.particle.obj = particleObject4;
            command.particle.idx = 6;
            func_01B1BF88(&message->particle);
            message->resource.parent = &D_01B00CF0;
            command.resource.source = &D_01B00AB0;
            command.resource.object = &D_01B0B8C0[4];
            command.resource.target = positionEffect0;
            command.resource.resource = D_01B00848;
            command.resource.index = 5;
            func_01B1B718(&message->resource);
            command.countdown.object = &D_01B0B8C0[4];
            command.countdown.frames = 0;
            func_01B1B6E0(&message->countdown);
            goto advanceState;
        }
        break;
    case 0x35:
        if (D_01B07080[0].tracker.flags & 1) {
            m7C = particleObject4;
            func_01B1C0E0(&m7C);
            m80 = particleObject4;
            func_01B1BFD8(&m80);
            m84 = particleTransform4;
            func_01B190A8(&m84);
            m88 = particleTransform4;
            func_01B19000(&m88);
            object->state = 0x3CU;
            goto dispatch;
        }
        frame = object->stateFrames;
        break;
    case 0x3C:
        object->state = 0x3DU;
        /* fall through */
    case 0x3D: {
        SceneCommand *message = &command;
        particleScale->v.w = 0.28f;
        particleScale->v.x = 1.0f;
        particleScale->v.y = 1.0f;
        particleScale->v.z = 1.0f;
        func_002DD0B0(&vectorNode1->v, &positionEffect0->position.v);
        particleTransform3->n0 = vectorNode1;
        m8C = particleObject3;
        func_01B1BFD8(&m8C);
        command.particle.obj = particleObject3;
        message->particle.parent = &D_01B00D30;
        message->particle.res = D_01B1E36C;
        command.particle.heap = &D_01B1E340;
        command.particle.idx = 0;
        command.particle.transform = particleTransform3;
        func_01B1BF88(&message->particle);
        message->resource.resource = D_01B00848;
        message->resource.parent = &D_01B00CF0;
        command.resource.object = &D_01B0B8C0[3];
        command.resource.source = particleTransform3;
        command.resource.target = D_01B00A20;
        message->resource.index = 3;
        func_01B1B718(&message->resource);
        command.countdown.object = &D_01B0B8C0[3];
        command.countdown.frames = 0;
        func_01B1B6E0(&message->countdown);
        frame = 0;
        object->stateFrames = 0;
        object->state = (u32)(object->state + 1);
            break;
    }
    case 0x3E:
        frame = object->stateFrames;
        if (frame >= 8) {
            SceneCommand *message = &command;
            command.blurInit.position = (BlurPositionNode *)vectorNode1;
            message->blurInit.parent = &D_01B00D30;
            message->blurInit.transform = (ComponentTransformNode *)&D_01B00AB0;
            command.blurInit.object = blur;
            func_01B11F68(&message->blurInit);
            D_01B08C40.fade.currentScalar = 1.0f;
            D_01B08C40.fade.targetScalar = 0.9f;
            message->colorAndScalar.scalarRate = 1.0f / 29.0f;
            D_01B08C40.fade.currentColor[2] = 64.0f;
            D_01B08C40.fade.currentColor[1] = 64.0f;
            D_01B08C40.fade.currentColor[0] = 64.0f;
            D_01B08C40.fade.currentColor[3] = 0.0f;
            D_01B08C40.fade.targetColor[2] = 128.0f;
            D_01B08C40.fade.targetColor[1] = 128.0f;
            D_01B08C40.fade.targetColor[0] = 128.0f;
            command.colorAndScalar.object = blur;
            D_01B08C40.fade.targetColor[3] = 64.0f;
            command.colorAndScalar.mode = 0;
            command.colorAndScalar.colorRate = 1.0f / 29.0f;
            func_01B12628(&message->colorAndScalar);
            frame = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
            goto check3F;
        }
        break;
    case 0x3F:
        frame = object->stateFrames;
    check3F:
        if (frame >= 0x1E) {
            SceneCommand *message = &command;
            message->color.repetitions = 1;
            color->target.a = 128.0f;
            command.color.transition = color;
            command.color.step = 1.0f / 30.0f;
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->current.a = 0.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            func_01B128F8(&message->color);
            goto advanceState;
        }
        break;
    case 0x40:
        frame = object->stateFrames;
        if (frame >= 0x3A) {
            MsSetChrPos(D_01B00910, object->position);
            func_002DD0B0(D_01B07240.position, object->savedVector);
            object->state = 0x46U;
            goto dispatch;
        }
        break;
    case 0x46:
        func_001CE2F0(chr8ea0->id, 0);
        D_01B0BA10.state = 0x14;
        D_01B0BC50.state = 0x2BC;
        frame = 0;
        object->stateFrames = 0;
        object->state = (u32)(object->state + 1);
            break;
    case 0x47:
        frame = object->stateFrames;
        if (frame > 0) {
            m90 = blur;
            func_01B125C0(&m90);
            m94 = blur;
            func_01B11FF0(&m94);
            m98 = particleObject5;
            func_01B1C0E0(&m98);
            m9C = particleObject5;
            func_01B1BFD8(&m9C);
            mA0 = particleObject3;
            func_01B1C0E0(&mA0);
            mA4 = particleObject3;
            func_01B1BFD8(&mA4);
            mA8 = positionEffect0;
            func_01B0FE70(&mA8);
            mAC = positionEffect0;
            func_01B0FD48(&mAC);
            mB0 = positionEffect1;
            func_01B0FE70(&mB0);
            mB4 = positionEffect1;
            func_01B0FD48(&mB4);
            mB8 = particle0;
            func_01B11CB8(&mB8);
            mBC = particle0;
            func_01B11AD0(&mBC);
            mC0 = particle1;
            func_01B11CB8(&mC0);
            mC4 = particle1;
            func_01B11AD0(&mC4);
            mC8 = linked0;
            func_01B11EE0(&mC8);
            mCC = linked0;
            func_01B11D90(&mCC);
            mD0 = linked1;
            func_01B11EE0(&mD0);
            mD4 = linked1;
            func_01B11D90(&mD4);
            goto advanceState;
        }
        break;
    case 0x48:
        frame = object->stateFrames;
        if (frame >= 2) {
            SceneCommand *message = &command;
            command.color.repetitions = 1;
            color->current.a = 128.0f;
            command.color.transition = color;
            command.color.step = 0.1f;
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.a = 0.0f;
            color->target.r = 255.0f;
            func_01B128F8(&message->color);
            func_001C5E90(D_01B00904, -5, 0);
            message->lightThreshold.fade.rate = 0.02f;
            message->lightThreshold.endThreshold = 1.0f;
            lighting->factors[3] = 1.0f;
            lighting->factors[2] = 1.0f;
            lighting->factors[1] = 1.0f;
            lighting->factors[0] = 1.0f;
            lighting->color[2] = 1.0f;
            lighting->color[1] = 1.0f;
            command.lightThreshold.fade.object = lighting;
            lighting->color[0] = 1.0f;
            command.lightThreshold.fade.mode = 0;
            func_01B16CE8(&message->lightThreshold);
        advanceState:
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x49:
        frame = object->stateFrames;
        if (frame >= 0x32) {
            object->state = 0x2710U;
            goto dispatch;
        }
        break;
    case 0x2710:
        D_01B0BA10.state = (s32)state;
        D_01B0BC50.state = (s32)state;
        D_01B0B9D8.state = (s32)state;
        D_01B0BC08.state = (s32)state;
        mD8 = sceneCharacter;
        func_01B13EE0(&mD8);
        mDC = sceneCharacter;
        func_01B13DD8(&mDC);
        {
            mE0 = update->node;
            func_01B1CFE0(&mE0);
        }
        frame = object->stateFrames;
        break;
    }
    object->stateFrames = (s32)((u32)frame + 1U);
    object->totalFrames = (s32)((u32)object->totalFrames + 1U);
}
