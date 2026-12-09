#include "../../model_light_fade.h"
/* Group 11 effect 09208. State controller at 0x01B0DFA0.
 * The outer dispatch has 33 explicit state values. The controller signals three
 * companion callbacks through their state fields and also writes D_01B0BA28.
 */
#include "../../p6_overlay.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../color_and_scalar_fade.h"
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

typedef struct {
    u8 pad00[0x54];
    int characterId;
    struct Chr *character;
} SceneCharacter;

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
extern void func_00282060(void *, int, int);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0CD88(SceneEffectGroup *object, void *firstEffect, void *secondEffect,
                          void *firstNode, void *secondNode, void *controller);
extern void func_01B0FCC8(void *);
extern void func_01B0FD48(void *);
extern void func_01B0FE70(void *);
extern void func_01B0FED8(void *);
extern void func_01B11A10(void *);
extern void func_01B11AD0(void *);
extern void func_01B11CB8(void *);
extern void func_01B11D20(void *);
extern void func_01B11D90(void *);
extern void func_01B11EE0(void *);
extern void func_01B11F68(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void func_01B12628(ColorAndScalarFade *);
extern void func_01B126B0(void *);
extern void func_01B128A8(ColorTransitionMessage *);
extern void func_01B128F8(ColorTransitionMessage *);
typedef struct {
    SceneCharacter *character;
    int bone;
    float *out;
} SceneBonePosition;

extern void func_01B13830(SceneBonePosition *);

extern void func_01B13D38(CharacterNodeInit *);
extern void func_01B13DD8(void *);
extern int func_01B13EE0(void *);
extern void func_01B16AD8(void *);

extern void func_01B16C08(LightFadeSetup *);

extern void func_01B16CE8(LightFadeWithAlpha *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B18FB0(ComponentTransformInit *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);
extern void func_01B1A868(TransformNodeInit *);

typedef struct {
    u8 pad00[0x1C];
    void *source;
    void *position;
    void *bank6Entry;
    int w28;
    u32 flags;
    int activationValue;
    int w34;
} SceneResourceEffect;

typedef struct {
    SceneResourceEffect *object;
    void *parent;
    void *source;
    void *position;
    struct Oef2Hdr *resource;
    int index;
} SceneResourceInit;

typedef struct {
    SceneResourceEffect *object;
    int value;
} SceneResourceActivation;

extern void func_01B1B6E0(SceneResourceActivation *);
extern void func_01B1B718(SceneResourceInit *);
typedef struct {
    P6PartObj *object;
    void *parent;
    ComponentTransformNode *transform;
    P6PartRes *resources;
    void *heap;
    int index;
} SceneParticleInit;

extern void func_01B1BF88(SceneParticleInit *);
extern void func_01B1BFD8(void *);
extern void func_01B1C0E0(void *);
extern void func_01B1CFE0(void *);
typedef struct {
    u8 pad00[0x20];
    float vector[4];
} SceneVectorNode;

/* CE38's three 09140 symbols resolve to the same address. DFA0 forms
 * 091D0 as 09140 + 0x90 and uses 09200 for another scale node. The
 * 0x30 stride is observable; the original array boundaries are inferred. */
extern SceneVectorNode D_01B09080[4];
extern SceneVectorNode D_01B09140[4];
extern SceneVectorNode D_01B09200;

extern ModelLight D_01B08B40;

extern ColorTransition D_01B08D40;
extern int D_01B00904;
extern unsigned char D_01B00CF0[];
extern SceneCharacter D_01B08E00;
extern unsigned char D_01B00D30[];
typedef struct {
    u8 pad00[0x16B0];
    float position[4];
} ScenePositionSource;

extern ScenePositionSource D_01B07240;
extern unsigned char D_01B00910;
extern unsigned char D_01B08C00[];
extern unsigned char D_01B00A50[];
extern unsigned char D_01B00A20[];
typedef struct {
    ComponentTransformNode node;
    struct Chr *character;
    int joint;
} SceneCharacterTransform;

extern SceneCharacterTransform D_01B089E0;
extern unsigned char D_01B09560[];

extern SceneCharacter D_01B08EA0;
typedef struct {
    u8 pad00[0x20];
    float vector[4];
    float translation[3];
    u8 pad3C[0x14];
} SceneTranslation;

extern SceneTranslation D_01B08F40[2];
extern unsigned char D_01B06FE0[];
extern unsigned char D_01B07030[];
extern unsigned char D_01B00D70[];
extern unsigned char D_01B025D0[];
extern unsigned char D_01B06F20[];
extern unsigned char D_01B00860[];
extern unsigned char D_01B06F80[];
extern unsigned char D_01B008B0[];
typedef struct {
    u8 pad00[0x20];
    float position[4];
    u8 pad30[8];
    u32 flags;
    u8 pad3C[4];
} ScenePositionEffect;

extern ScenePositionEffect D_01B07080[2];
extern SceneEffectGroup D_01B0BC08;
extern struct Oef2Hdr *D_01B00848;
extern unsigned char D_01B00AB0[];
extern SceneResourceEffect D_01B0B8C0[5];
/* Registered by 01B0C710. Its callback dispatches on the state at +0x18. */
typedef struct {
    u8 pad00[0x18];
    int state;
    SceneCharacter *character;
} CharacterController;
extern CharacterController D_01B0B9D8;
extern ComponentTransformNode D_01B095C0[6];
extern P6PartObj D_01B0AAC0[6];
extern P6PartRes *D_01B1E36C;
extern unsigned char D_01B1E340[];
extern int D_01B00854;
extern int D_01B00850;

/* 01B0DF40 installs the 01B0CE38 callback and sets its initial state to 100. */
typedef struct {
    u8 pad00[0x18];
    int state;
} CompanionController;
extern CompanionController D_01B0BC50;

extern int D_01B0BA28;

typedef struct {
    u8 pad00[0x20];
    float currentColor[4];
    float targetColor[4];
    u8 pad40[0x20];
    float currentScalar;
    float targetScalar;
} SceneColorAndScalar;

extern SceneColorAndScalar D_01B08C40;

static inline void prepareSceneParticle(SceneParticleInit *particle, P6PartObj *object,
                                        ComponentTransformNode *transform, int index)
{
    particle->object = object;
    particle->parent = D_01B00D30;
    particle->transform = transform;
    particle->resources = D_01B1E36C;
    particle->heap = D_01B1E340;
    particle->index = index;
}

typedef union {
    union {
        void *pointer;
        u32 word;
    } slots[8];
    ColorAndScalarFade colorAndScalar;
    ColorTransitionMessage color;
    LightFadeSetup light;
    LightFadeWithAlpha lightAlpha;
    TransformNodeInit transform;
    ComponentTransformInit component;
    /* State 0 reuses the callback argument as two adjacent vectors. */
    struct {
        float adjusted[4];
        float offset[4];
    } position;
    SceneParticleInit particle;
    SceneResourceActivation activation;
    SceneResourceInit resource;
    CharacterNodeInit character;
    SceneBonePosition bone;
} SceneCommand;

void ovl_09208_dfa0(EffectUpdate *update)
{
    SceneCommand command __attribute__((aligned(16)));
    void *nodeArgs[29] __attribute__((aligned(16)));
    s32 frame;
    u32 state;
    SceneController *object;
    SceneVectorNode *particleScale = &D_01B09140[3];
    ModelLight *lighting = &D_01B08B40;
    ColorTransition *color = &D_01B08D40;
    SceneCharacter *sceneCharacter = &D_01B08E00;
    object = update->object;
dispatch:
    state = object->state;
    switch (state) {
    default:
        frame = object->stateFrames;
        break;
    case 0x0: {
        SceneCommand *message = &command;
        if (MsGetSummonerNum(D_01B00904) == 0xFF) {
            message->character.object = sceneCharacter;
            message->character.characterId = 1;
            message->character.parent = D_01B00CF0;
            message->character.flags = 0;
            func_01B13D38(&message->character);
        } else {
            int summonerId = MsGetSummonerNum(D_01B00904);
            message->character.parent = D_01B00CF0;
            message->character.characterId = summonerId;
            message->character.object = sceneCharacter;
            message->character.flags = 0;
            func_01B13D38(&message->character);
        }
        message->slots[0].pointer = lighting;
        message->slots[1].pointer = D_01B00D30;
        func_01B16AD8(message);
        lighting->color[0] = 0.3f;
        lighting->factors[3] = 0.3f;
        lighting->factors[2] = 0.3f;
        lighting->factors[1] = 0.3f;
        lighting->factors[0] = 0.3f;
        lighting->color[2] = 0.3f;
        lighting->color[1] = 0.3f;
        {
            message->light.rate = 0.02f;
            message->light.object = lighting;
            message->light.mode = 0;
            func_01B16C08(&message->light);
        }
        {
            float *effectVector = D_01B07240.position;

            message->position.offset[0] = 0.0f;
            message->position.offset[1] = 0.0f;
            message->position.offset[2] = 0.0f;
            message->position.offset[3] = 0.0f;
            func_001B6790(D_01B00910, object->position);
            func_002DD0B0(object->savedVector, effectVector);
            if (func_001AF358() == 0x01590000) {
                message->position.offset[2] += 80.0f;
                func_002DD020(message->position.adjusted, object->position, message->position.offset);
                MsSetChrPos(D_01B00910, message->position.adjusted);
                func_002DD020(effectVector, effectVector, message->position.offset);
            }
        }
        message->slots[0].pointer = D_01B08C00;
        message->slots[1].pointer = D_01B00CF0;
        message->slots[2].pointer = &D_01B07240;
        func_01B0FED8(message);
        {
            message->transform.scale = D_01B00A50;
            message->transform.parent = D_01B00CF0;
            message->transform.position = D_01B00A20;
            message->transform.object = &D_01B089E0;
            message->transform.rotation = D_01B09560;
            func_01B1A868(&message->transform);
        }
        message->slots[1].pointer = D_01B00CF0;
        D_01B089E0.character = D_01B08EA0.character;
        D_01B089E0.joint = 0x72;
        message->slots[2].pointer = &D_01B089E0;
        message->slots[0].pointer = &D_01B08F40[0];
        func_01B17C60(message);
        message->slots[1].pointer = D_01B00CF0;
        D_01B08F40[0].translation[0] = -0.05f;
        D_01B08F40[0].translation[1] = 3.8f;
        D_01B08F40[0].translation[2] = -0.1f;
        message->slots[0].pointer = &D_01B08F40[1];
        message->slots[2].pointer = &D_01B089E0;
        func_01B17C60(message);
        message->slots[1].pointer = D_01B00CF0;
        D_01B08F40[1].translation[0] = -0.55f;
        D_01B08F40[1].translation[1] = 15.0f;
        D_01B08F40[1].translation[2] = -0.1f;
        message->slots[0].pointer = D_01B06FE0;
        message->slots[2].pointer = D_01B08C00;
        message->slots[3].word = 0;
        func_01B11D20(message);
        message->slots[1].pointer = D_01B00CF0;
        message->slots[0].pointer = D_01B07030;
        message->slots[2].pointer = &D_01B08F40[1];
        message->slots[3].pointer = D_01B06FE0;
        func_01B11D20(message);
        func_00282060(D_01B00D70, 1, 0x80);
        func_00282060(D_01B025D0, 4, 0x60);
        message->slots[1].pointer = D_01B00D30;
        message->slots[0].pointer = D_01B06F20;
        message->slots[2].pointer = D_01B07030;
        message->slots[3].pointer = &D_01B08F40[0];
        message->slots[4].pointer = D_01B00D70;
        message->slots[5].pointer = D_01B00860;
        message->slots[6].pointer = &D_01B089E0;
        func_01B11A10(message);
        message->slots[1].pointer = D_01B00D30;
        message->slots[0].pointer = D_01B06F80;
        message->slots[2].pointer = D_01B07030;
        message->slots[3].pointer = &D_01B08F40[0];
        message->slots[4].pointer = D_01B025D0;
        message->slots[5].pointer = D_01B008B0;
        message->slots[6].pointer = &D_01B089E0;
        func_01B11A10(message);
        message->slots[1].pointer = D_01B00D30;
        message->slots[0].pointer = &D_01B07080[0];
        message->slots[2].pointer = D_01B06F20;
        func_01B0FCC8(message);
        message->slots[1].pointer = D_01B00D30;
        message->slots[0].pointer = &D_01B07080[1];
        message->slots[2].pointer = D_01B06F20;
        func_01B0FCC8(message);
        func_01B0CD88(&D_01B0BC08, D_01B06F20, D_01B06F80,
                      D_01B06FE0, D_01B07030, &D_01B07080[0]);
        message->resource.parent = D_01B00CF0;
        message->resource.source = D_01B00AB0;
        message->resource.resource = D_01B00848;
        message->resource.object = &D_01B0B8C0[0];
        message->resource.position = &D_01B09140[0];
        message->resource.index = 0;
        func_01B1B718(&message->resource);
        message->activation.object = &D_01B0B8C0[0];
        message->activation.value = 0;
        func_01B1B6E0(&message->activation);
        D_01B0B9D8.state = 0xA;
        object->state = 0xAU;
        object->stateFrames = 0;
        goto dispatch;
    }
    case 0xA:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            func_0014D3F0(7, 0, (int)op_oef2_a_get(D_01B00848, 5, 0));
        advanceState:
            frame = object->stateFrames;
        incrementState:
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0xB:
        frame = object->stateFrames;
        if (frame >= 0x19) {
            command.slots[0].pointer = &D_01B09080[0];
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.component.object = &D_01B095C0[0];
            command.component.componentData = D_01B00AB0;
            D_01B09080[0].vector[2] = 1.0f;
            D_01B09080[0].vector[3] = 0.080000006f;
            command.component.parent = D_01B00CF0;
            command.component.position = &D_01B08F40[0];
            command.component.rotation = D_01B09560;
            command.component.scale = &D_01B09080[0];
            D_01B09080[0].vector[0] = 1.0f;
            D_01B09080[0].vector[1] = 1.0f;
            func_01B18FB0(&command.component);
            prepareSceneParticle(&command.particle, &D_01B0AAC0[0], &D_01B095C0[0], 5);
            func_01B1BF88(&command.particle);
            goto advanceState;
        }
        break;
    case 0xC:
        frame = object->stateFrames;
        if (frame >= 0x35) {
            P6PartObj *particle = &D_01B0AAC0[4];
            command.slots[0].pointer = particleScale;
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            particleScale->vector[0] = 1.0f;
            particleScale->vector[3] = 0.05f;
            particleScale->vector[1] = 1.0f;
            particleScale->vector[2] = 1.0f;
            command.slots[0].pointer = &D_01B09140[2];
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.bone.character = &D_01B08EA0;
            command.bone.bone = D_01B00854;
            command.bone.out = D_01B09140[2].vector;
            func_01B13830(&command.bone);
            command.component.object = &D_01B095C0[4];
            command.component.componentData = D_01B00AB0;
            D_01B09140[2].vector[3] = 1.0f;
            command.component.parent = D_01B00CF0;
            command.component.position = &D_01B09140[2];
            command.component.rotation = D_01B09560;
            command.component.scale = particleScale;
            func_01B18FB0(&command.component);
            command.particle.object = particle;
            command.particle.transform = &D_01B095C0[4];
            command.particle.parent = D_01B00D30;
            command.particle.resources = D_01B1E36C;
            command.particle.heap = D_01B1E340;
            command.particle.index = 8;
            func_01B1BF88(&command.particle);
            goto advanceState;
        }
        break;
    case 0xD:
        frame = object->stateFrames;
        if (frame >= 0x36) {
            command.slots[0].pointer = &D_01B09140[1];
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.bone.bone = D_01B00850;
            command.bone.out = D_01B09140[1].vector;
            command.bone.character = &D_01B08EA0;
            func_01B13830(&command.bone);
            command.component.object = &D_01B095C0[3];
            command.component.componentData = D_01B00AB0;
            command.component.parent = D_01B00CF0;
            D_01B09140[1].vector[3] = 1.0f;
            command.component.position = &D_01B09140[1];
            command.component.rotation = D_01B09560;
            command.component.scale = particleScale;
            func_01B18FB0(&command.component);
            prepareSceneParticle(&command.particle, &D_01B0AAC0[3], &D_01B095C0[3], 8);
            func_01B1BF88(&command.particle);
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
            command.slots[0].pointer = &D_01B09080[1];
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.component.object = &D_01B095C0[1];
            command.component.componentData = D_01B00AB0;
            D_01B09080[1].vector[2] = 1.0f;
            D_01B09080[1].vector[3] = 0.03f;
            command.component.parent = D_01B00CF0;
            command.component.position = &D_01B08F40[0];
            command.component.rotation = D_01B09560;
            command.component.scale = &D_01B09080[1];
            D_01B09080[1].vector[0] = 1.0f;
            D_01B09080[1].vector[1] = 1.0f;
            func_01B18FB0(&command.component);
            command.particle.object = &D_01B0AAC0[1];
            command.particle.parent = D_01B00D30;
            command.particle.resources = D_01B1E36C;
            command.particle.transform = &D_01B095C0[1];
            command.particle.heap = D_01B1E340;
            command.particle.index = 7;
            func_01B1BF88(&command.particle);
            frame = 0;
            object->stateFrames = 0;
            goto incrementState;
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
            goto incrementState;
        }
        break;
    case 0x20:
        frame = object->stateFrames;
        if (frame >= 9) {
            command.slots[0].pointer = color;
            command.slots[1].pointer = D_01B00D30;
            func_01B126B0(&command);
            color->target.r = 255.0f;
            color->current.a = 128.0f;
            command.color.transition = color;
            command.color.step = 1.0f / 24.0f;
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.a = 0.0f;
            command.color.repetitions = 1;
            func_01B128A8(&command.color);
            command.slots[0].pointer = &D_01B09080[2];
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            func_002DD0B0(D_01B09080[2].vector, D_01B08F40[0].vector);
            command.slots[0].pointer = &D_01B09080[3];
            command.slots[1].pointer = D_01B00CF0;
            func_01B17790(&command);
            command.component.object = &D_01B095C0[2];
            D_01B09080[3].vector[3] = 0.048f;
            command.component.rotation = D_01B09560;
            command.component.scale = &D_01B09080[3];
            D_01B09080[3].vector[0] = 1.0f;
            D_01B09080[3].vector[1] = 1.0f;
            D_01B09080[3].vector[2] = 1.0f;
            command.component.parent = D_01B00CF0;
            command.component.componentData = D_01B00AB0;
            command.component.position = &D_01B08F40[0];
            func_01B18FB0(&command.component);
            command.particle.object = &D_01B0AAC0[2];
            command.particle.transform = &D_01B095C0[2];
            command.particle.resources = D_01B1E36C;
            command.particle.heap = D_01B1E340;
            command.particle.index = 2;
            command.particle.parent = D_01B00D30;
            func_01B1BF88(&command.particle);
            particleScale->vector[2] = 1.0f;
            particleScale->vector[3] = 0.4f;
            particleScale->vector[0] = 1.0f;
            particleScale->vector[1] = 1.0f;
            D_01B095C0[3].position = &D_01B08F40[0];
            nodeArgs[0] = &D_01B0AAC0[3];
            func_01B1BFD8(&nodeArgs[0]);
            command.particle.object = &D_01B0AAC0[3];
            command.particle.parent = D_01B00D30;
            command.particle.transform = &D_01B095C0[3];
            command.particle.resources = D_01B1E36C;
            command.particle.heap = D_01B1E340;
            command.particle.index = 9;
            func_01B1BF88(&command.particle);
            command.resource.parent = D_01B00CF0;
            command.resource.source = D_01B00AB0;
            command.resource.position = &D_01B08F40[0];
            command.resource.resource = D_01B00848;
            command.resource.index = 1;
            command.resource.object = &D_01B0B8C0[1];
            func_01B1B718(&command.resource);
            command.activation.object = &D_01B0B8C0[1];
            command.activation.value = 0;
            func_01B1B6E0(&command.activation);
            D_01B0BC08.state = 0xA;
            frame = 0;
            object->stateFrames = 0;
            goto incrementState;
        }
        break;
    case 0x21:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            object->state = 0x28U;
            goto dispatch;
        }
        break;
    case 0x28:
        command.slots[0].pointer = &D_01B09200;
        command.slots[1].pointer = D_01B00CF0;
        func_01B17790(&command);
        command.component.object = &D_01B095C0[5];
        command.component.componentData = D_01B00AB0;
        D_01B09200.vector[2] = 1.0f;
        D_01B09200.vector[3] = 0.12f;
        command.component.parent = D_01B00CF0;
        command.component.position = D_01B08C00;
        command.component.rotation = D_01B09560;
        command.component.scale = &D_01B09200;
        D_01B09200.vector[0] = 1.0f;
        D_01B09200.vector[1] = 1.0f;
        func_01B18FB0(&command.component);
        command.particle.object = &D_01B0AAC0[5];
        command.particle.parent = D_01B00D30;
        command.particle.resources = D_01B1E36C;
        command.particle.transform = &D_01B095C0[5];
        command.particle.heap = D_01B1E340;
        command.particle.index = 3;
        func_01B1BF88(&command.particle);
        D_01B0BA28 = 0x1E;
        frame = 0;
        object->stateFrames = 0;
        goto incrementState;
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
            D_01B0BA28 = 0xA;
            D_01B0BC50.state = 0xB4;
            frame = 0;
            object->stateFrames = 0;
            goto incrementState;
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
    case 0x33:
        func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00848, 5, 0));
        D_01B0BC50.state = 0x19A;
        D_01B09080[0].vector[2] = 1.0f;
        D_01B09080[0].vector[3] = 0.0385f;
        D_01B09080[0].vector[0] = 1.0f;
        D_01B09080[0].vector[1] = 1.0f;
        nodeArgs[1] = &D_01B0AAC0[0];
        func_01B1BFD8(&nodeArgs[1]);
        prepareSceneParticle(&command.particle, &D_01B0AAC0[0], &D_01B095C0[0], 4);
        func_01B1BF88(&command.particle);
        command.resource.parent = D_01B00CF0;
        command.resource.source = D_01B00AB0;
        command.resource.position = &D_01B08F40[0];
        command.resource.resource = D_01B00848;
        command.resource.index = 2;
        command.resource.object = &D_01B0B8C0[2];
        func_01B1B718(&command.resource);
        command.activation.object = &D_01B0B8C0[2];
        command.activation.value = 0;
        func_01B1B6E0(&command.activation);
        frame = 0;
        object->stateFrames = 0;
        goto incrementState;
    case 0x34:
        if (D_01B09080[3].vector[3] > 0.03f) {
            D_01B09080[3].vector[3] = (float)(D_01B09080[3].vector[3] - 0.001f);
        }
        frame = object->stateFrames;
        if (frame >= 0x43) {
            D_01B0BC08.state = 0x1E;
            D_01B0BC50.state = 0x190;
            D_01B0B9D8.state = 0x3C;
            particleScale->vector[2] = 1.0f;
            particleScale->vector[3] = 0.044999998f;
            particleScale->vector[0] = 1.0f;
            particleScale->vector[1] = 1.0f;
            D_01B095C0[4].position = &D_01B07080[0];
            nodeArgs[2] = &D_01B0AAC0[4];
            func_01B1BFD8(&nodeArgs[2]);
            command.particle.object = &D_01B0AAC0[4];
            command.particle.parent = D_01B00D30;
            command.particle.resources = D_01B1E36C;
            command.particle.transform = &D_01B095C0[4];
            command.particle.heap = D_01B1E340;
            command.particle.index = 6;
            func_01B1BF88(&command.particle);
            command.resource.parent = D_01B00CF0;
            command.resource.source = D_01B00AB0;
            command.resource.position = &D_01B07080[0];
            command.resource.resource = D_01B00848;
            command.resource.index = 5;
            command.resource.object = &D_01B0B8C0[4];
            func_01B1B718(&command.resource);
            command.activation.object = &D_01B0B8C0[4];
            command.activation.value = 0;
            func_01B1B6E0(&command.activation);
            goto advanceState;
        }
        break;
    case 0x35:
        if (D_01B07080[0].flags & 1) {
            nodeArgs[3] = &D_01B0AAC0[4];
            func_01B1C0E0(&nodeArgs[3]);
            nodeArgs[4] = &D_01B0AAC0[4];
            func_01B1BFD8(&nodeArgs[4]);
            nodeArgs[5] = &D_01B095C0[4];
            func_01B190A8(&nodeArgs[5]);
            nodeArgs[6] = &D_01B095C0[4];
            func_01B19000(&nodeArgs[6]);
            object->state = 0x3CU;
            goto dispatch;
        }
        frame = object->stateFrames;
        break;
    case 0x3C:
        object->state = 0x3DU;
        /* fall through */
    case 0x3D:
        particleScale->vector[2] = 1.0f;
        particleScale->vector[3] = 0.28f;
        particleScale->vector[0] = 1.0f;
        particleScale->vector[1] = 1.0f;
        func_002DD0B0(D_01B09140[1].vector, D_01B07080[0].position);
        D_01B095C0[3].position = &D_01B09140[1];
        nodeArgs[7] = &D_01B0AAC0[3];
        func_01B1BFD8(&nodeArgs[7]);
        command.particle.object = &D_01B0AAC0[3];
        command.particle.parent = D_01B00D30;
        command.particle.resources = D_01B1E36C;
        command.particle.heap = D_01B1E340;
        command.particle.index = 0;
        command.particle.transform = &D_01B095C0[3];
        func_01B1BF88(&command.particle);
        command.resource.parent = D_01B00CF0;
        command.resource.source = &D_01B095C0[3];
        command.resource.position = D_01B00A20;
        command.resource.resource = D_01B00848;
        command.resource.index = 3;
        command.resource.object = &D_01B0B8C0[3];
        func_01B1B718(&command.resource);
        command.activation.object = &D_01B0B8C0[3];
        command.activation.value = 0;
        func_01B1B6E0(&command.activation);
        frame = 0;
        object->stateFrames = 0;
        goto incrementState;
    case 0x3E:
        frame = object->stateFrames;
        if (frame >= 8) {
            command.slots[2].pointer = &D_01B09140[1];
            command.slots[1].pointer = D_01B00D30;
            command.slots[3].pointer = D_01B00AB0;
            command.slots[0].pointer = &D_01B08C40;
            func_01B11F68(&command);
            D_01B08C40.targetColor[0] = 128.0f;
            D_01B08C40.targetColor[3] = 64.0f;
            D_01B08C40.currentScalar = 1.0f;
            D_01B08C40.targetScalar = 0.9f;
            command.colorAndScalar.object = &D_01B08C40;
            command.colorAndScalar.scalarRate = 1.0f / 29.0f;
            D_01B08C40.currentColor[2] = 64.0f;
            D_01B08C40.currentColor[1] = 64.0f;
            D_01B08C40.currentColor[0] = 64.0f;
            D_01B08C40.currentColor[3] = 0.0f;
            D_01B08C40.targetColor[2] = 128.0f;
            D_01B08C40.targetColor[1] = 128.0f;
            command.colorAndScalar.mode = 0;
            command.colorAndScalar.colorRate = 1.0f / 29.0f;
            func_01B12628(&command.colorAndScalar);
            frame = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
        }
        break;

    case 0x3F:
        frame = object->stateFrames;
        if (frame >= 0x1E) {
            color->target.r = 255.0f;
            color->target.a = 128.0f;
            command.color.transition = color;
            command.color.step = 1.0f / 30.0f;
            command.color.repetitions = 1;
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->current.a = 0.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            func_01B128F8(&command.color);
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
        func_001CE2F0(D_01B08EA0.characterId, 0);
        D_01B0BA28 = 0x14;
        D_01B0BC50.state = 0x2BC;
        frame = 0;
        object->stateFrames = 0;
        goto incrementState;
    case 0x47:
        frame = object->stateFrames;
        if (frame > 0) {
            nodeArgs[8] = &D_01B08C40;
            func_01B125C0(&nodeArgs[8]);
            nodeArgs[9] = &D_01B08C40;
            func_01B11FF0(&nodeArgs[9]);
            nodeArgs[10] = &D_01B0AAC0[5];
            func_01B1C0E0(&nodeArgs[10]);
            nodeArgs[11] = &D_01B0AAC0[5];
            func_01B1BFD8(&nodeArgs[11]);
            nodeArgs[12] = &D_01B0AAC0[3];
            func_01B1C0E0(&nodeArgs[12]);
            nodeArgs[13] = &D_01B0AAC0[3];
            func_01B1BFD8(&nodeArgs[13]);
            nodeArgs[14] = &D_01B07080[0];
            func_01B0FE70(&nodeArgs[14]);
            nodeArgs[15] = &D_01B07080[0];
            func_01B0FD48(&nodeArgs[15]);
            nodeArgs[16] = &D_01B07080[1];
            func_01B0FE70(&nodeArgs[16]);
            nodeArgs[17] = &D_01B07080[1];
            func_01B0FD48(&nodeArgs[17]);
            nodeArgs[18] = D_01B06F20;
            func_01B11CB8(&nodeArgs[18]);
            nodeArgs[19] = D_01B06F20;
            func_01B11AD0(&nodeArgs[19]);
            nodeArgs[20] = D_01B06F80;
            func_01B11CB8(&nodeArgs[20]);
            nodeArgs[21] = D_01B06F80;
            func_01B11AD0(&nodeArgs[21]);
            nodeArgs[22] = D_01B06FE0;
            func_01B11EE0(&nodeArgs[22]);
            nodeArgs[23] = D_01B06FE0;
            func_01B11D90(&nodeArgs[23]);
            nodeArgs[24] = D_01B07030;
            func_01B11EE0(&nodeArgs[24]);
            nodeArgs[25] = D_01B07030;
            func_01B11D90(&nodeArgs[25]);
            goto advanceState;
        }
        break;
    case 0x48:
        frame = object->stateFrames;
        if (frame >= 2) {
            color->target.r = 255.0f;
            color->current.a = 128.0f;
            command.color.transition = color;
            command.color.step = 0.1f;
            command.color.repetitions = 1;
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.a = 0.0f;
            func_01B128F8(&command.color);
            func_001C5E90(D_01B00904, -5, 0);
            command.lightAlpha.fade.object = lighting;
            command.lightAlpha.fade.rate = 0.02f;
            command.lightAlpha.alpha = 1.0f;
            lighting->factors[3] = 1.0f;
            lighting->factors[2] = 1.0f;
            lighting->factors[1] = 1.0f;
            lighting->factors[0] = 1.0f;
            lighting->color[2] = 1.0f;
            lighting->color[1] = 1.0f;
            lighting->color[0] = 1.0f;
            command.lightAlpha.fade.mode = 0;
            func_01B16CE8(&command.lightAlpha);
            goto advanceState;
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
        D_01B0BA28 = (s32)state;
        D_01B0BC50.state = (s32)state;
        D_01B0B9D8.state = (s32)state;
        D_01B0BC08.state = (s32)state;
        nodeArgs[26] = sceneCharacter;
        func_01B13EE0(&nodeArgs[26]);
        nodeArgs[27] = sceneCharacter;
        func_01B13DD8(&nodeArgs[27]);
        {
            nodeArgs[28] = update->node;
            func_01B1CFE0(&nodeArgs[28]);
        }
        frame = object->stateFrames;
        break;
    }
    object->stateFrames = (s32)((u32)frame + 1U);
    object->totalFrames = (s32)((u32)object->totalFrames + 1U);
}
