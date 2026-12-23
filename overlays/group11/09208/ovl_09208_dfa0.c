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
} SceneController_09208;

typedef struct {
    void *node;
    SceneController_09208 *object;
} EffectUpdate_09208;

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

extern void TkSetVibrateStream(int, int, void *);
extern int MsGetBattleScene(void);
extern int MsGetChrPos(int, float *);
extern void MsSetChrPos(int, float *);
extern int MsSetDamage(int, int, int);
extern void MsEffectEndMotion(int, int);
/* Both calls pass the full script word in a0 and consume the returned v0. */
extern int MsGetSummonerNum(int);
struct Pool;
extern void KeThResHd_Init(struct Pool *, u8, u8);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0CopyVector(void *, void *);
extern void thors_hammer_arcs_start(SceneEffectGroup *object, void *firstEffect, void *secondEffect,
                          void *firstNode, void *secondNode, void *controller);
extern void EgoThLine_init(ParticleTrackerInit *);
extern void func_01B0FD48(void *);
extern void EgoThLine_detach(void *);
extern void EgoGrpPos_init(void *);
extern void EgoThCst_init(ParticleNodeInit *);
extern void func_01B11AD0(void *);
extern void func_01B11CB8(void *);
extern void EgoThTgt_init(LinkedEffectInit *);
extern void func_01B11D90(void *);
extern void EgoThTgt_detach(void *);
extern void EgdBlur2_init(BlurNodeInit *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoFlash_init(ColorTransitionInit *);
extern void EgoFlash_start_fade(ColorTransitionMessage *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
/* 13830 forwards to 15B00, which passes character->chr and the bone
 * to Ch_ElemGetPos with a null input and the supplied output vector. */
typedef struct {
    EgoChr *character;
    int bone;
    EgoFloat4 *out;
} SceneBonePosition;

extern void func_01B13830(SceneBonePosition *);

extern void func_01B13D38(CharacterNodeInit *);
extern void func_01B13DD8(void *);
extern int func_01B13EE0(void *);
extern void func_01B16AD8(ModelLightInit *);

extern void EgoBgVal_start_fade(LightFadeSetup *);

extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);
extern void func_01B17790(void *);

extern void func_01B18FB0(EgoStdMatInit *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);
extern void func_01B1A868(TransformNodeInit *);

extern void func_01B1B6E0(ResourceCountdown *);
extern void func_01B1B718(ResourceNodeInit *);
extern void func_01B1BF88(EgoPartArg *);
extern void func_01B1BFD8(void *);
extern void EgoNdPart_free(void *);
extern void EgoListItm_unlink(void *);

/* CE38's three 09140 symbols resolve to the same address. DFA0 forms
 * 091D0 as 09140 + 0x90 and uses 09200 for another scale node. The
 * 0x30 stride is observable; the original array boundaries are inferred. */
extern EgoVec D_01B09080[4];
extern EgoVec D_01B09140[5];
/* DEBT(ORDER): The linker aliases nodes 1 and 2 at their array addresses.
 * Separate references preserve the two address loads in each bone setup. */
extern EgoVec D_01B09170;
extern EgoVec D_01B091A0;

extern ModelLight D_01B08B40;

extern ColorTransition D_01B08D40;
extern int D_01B00904;
extern EgoNode D_01B00CF0;
extern EgoChr D_01B08E00;
extern EgoNode D_01B00D30;
typedef struct {
    u8 pad00[0x16B0];
    float position[4];
} ScenePositionSource;

extern ScenePositionSource D_01B07240;
extern unsigned char D_01B00910;
extern EgoVec D_01B08C00;
extern unsigned char D_01B00A50[];
extern unsigned char D_01B00A20[];

extern SceneCharacterTransform D_01B089E0;
extern EgoIVec D_01B09560;

extern EgoChr D_01B08EA0;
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
    EgoVec position;
    ParticleTracker tracker;
} ScenePositionEffect;

extern ScenePositionEffect D_01B07080[2];
extern SceneEffectGroup D_01B0BC08;
extern struct Oef2Hdr *D_01B00848;
extern EgoStdMat D_01B00AB0;
extern ResourceNode D_01B0B8C0[5];
/* Registered by 01B0C710. Its callback dispatches on the state at +0x18. */
typedef struct {
    u8 pad00[0x18];
    int state;
    EgoChr *character;
} CharacterController;
extern CharacterController D_01B0B9D8;
extern EgoStdMat D_01B095C0[6];
extern EgoNdPart D_01B0AAC0[6];
extern EgoPartRes *D_01B1E36C;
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

/* DEBT(ORDER): The restart uses the same command through both pointers.
 * Keep the object, transform and resource stores relative to the frame. */
static inline void prepareParticleRestart(EgoPartArg *command, EgoPartArg *message,
                                          EgoNdPart *object, EgoStdMat *transform,
                                          EgoPartRes *programs, struct HeapMgr *table, EgoNode *owner, int index)
{
    EgoPartRes *resource = programs;
    struct HeapMgr *data = table;
    /* DEBT(REG): Use v1 for the parent while a0 holds the particle node. */
    register EgoNode *parent __asm__("$3") = owner;
    command->obj = object;
    message->parent = parent;
    command->transform = transform;
    command->res = resource;
    message->heap = data;
    message->idx = index;
}

/* DEBT(ORDER): Both pointers refer to the same command. Keep the stack-relative
 * object, transform and resource stores separate from the message pointer stores. */
static inline void prepareParticleProgram(EgoPartArg *particle, EgoPartArg *message,
                                        EgoNdPart *object, EgoStdMat *transform, int index)
{
    particle->obj = object;
    message->parent = &D_01B00D30;
    particle->transform = transform;
    particle->res = D_01B1E36C;
    message->heap = &D_01B1E340;
    if (index == 0) {
        particle->idx = 0;
    } else {
        message->idx = index;
    }
}

typedef struct {
    EgoVec *node;
    EgoNode *parent;
} SceneNodeInit;

typedef union {
    SceneNodeInit nodeInit;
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
    EgoStdMatInit component;
    /* State 0 reuses the callback argument as two adjacent vectors. */
    struct {
        float adjusted[4];
        float offset[4];
    } position;
    EgoPartArg particle;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    CharacterNodeInit character;
    SceneBonePosition bone;
} SceneCommand_09208;

void thors_hammer_scene_task(EffectUpdate_09208 *update)
{
    /* DEBT(TYPE): unpinned int/ptr locals change regalloc on pinned $2/$3 */
    typedef union { void *p; int i; } RegS;
    register RegS r2 __asm__("$2");
    register RegS r3 __asm__("$3");
    register void *r4 __asm__("$4");
    register int r5 __asm__("$5");
    register void *r6 __asm__("$6");
    register void *r17 __asm__("$17");
    register float step __asm__("$f2");
    u8 pad00[0x50];
    SceneCommand_09208 command;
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
    SceneController_09208 *object;
    EgoVec *center = &D_01B09140[0];
    EgoVec *particleScale = center + 3;
    ModelLight *lighting = &D_01B08B40;
    EgoChr *sceneCharacter = &D_01B08E00;
    ColorTransition *color = &D_01B08D40;
    EgoStdMat *particleTransform2 = &D_01B095C0[2];
    EgoStdMat *particleTransform3 = &D_01B095C0[3];
    EgoStdMat *particleTransform4 = &D_01B095C0[4];
    EgoNdPart *particleObject0 = &D_01B0AAC0[0];
    EgoNdPart *particleObject4 = &D_01B0AAC0[4];
    EgoVec *scaleNode0 = &D_01B09080[0];
    EgoVec *copiedPosition = &D_01B09080[2];
    EgoVec *scaleNode3 = &D_01B09080[3];
    EgoVec *vectorNode1 = center + 1;
    SceneTranslation *translation0 = &D_01B08F40[0];
    ScenePositionEffect *positionEffect1 = &D_01B07080[1];
    EgoVec *node8c00 = &D_01B08C00;
    SceneCharacterTransform *characterTransform = &D_01B089E0;
    SceneTranslation *translation1 = &D_01B08F40[1];
    LinkedEffectNode *linked0 = &D_01B06FE0;
    LinkedEffectNode *linked1 = &D_01B07030;
    ParticleNode *particle0 = &D_01B06F20;
    ParticleNode *particle1 = &D_01B06F80;
    struct Pool *pool0 = &D_01B00D70;
    struct Pool *pool1 = &D_01B025D0;
    EgoVec *node91a0 = center + 2;
    EgoVec *node9200 = center + 4;
    EgoNdPart *particleObject3 = &D_01B0AAC0[3];
    ScenePositionEffect *positionEffect0 = &D_01B07080[0];
    EgoNdPart *particleObject5 = &D_01B0AAC0[5];
    EgoStdMat *particleTransform0 = &D_01B095C0[0];
    EgoStdMat *particleTransform1 = &D_01B095C0[1];
    EgoStdMat *particleTransform5 = &D_01B095C0[5];
    EgoVec *scaleNode1 = &D_01B09080[1];
    EgoChr *chr8ea0 = &D_01B08EA0;
    BlurNode *blur = &D_01B08C40;
    EgoIVec *rotation = &D_01B09560;
    ScenePositionSource *source7240 = &D_01B07240;
    unsigned char *path0 = D_01B00860;
    unsigned char *path1 = D_01B008B0;
    object = update->object;
dispatch:
    state = object->state;
    switch (state) {
    default:
        frame = object->stateFrames;
        break;
    case 0x0: {
        SceneCommand_09208 *message;
        float *effectVector;
        /* DEBT(REG): Keep the actor position in s5 and the effect vector in s6 across light setup. */
        register float *position __asm__("$21");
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
        position = object->position;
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
            EgoBgVal_start_fade(&message->light);
        }
        {
            command.position.offset[0] = 0.0f;
            command.position.offset[1] = 0.0f;
            command.position.offset[2] = 0.0f;
            command.position.offset[3] = 0.0f;
            MsGetChrPos(D_01B00910, position);
            sceVu0CopyVector(object->savedVector, effectVector);
            if (MsGetBattleScene() == 0x01590000) {
                command.position.offset[2] += 80.0f;
                sceVu0AddVector(message->position.adjusted, position, message->position.offset);
                MsSetChrPos(D_01B00910, message->position.adjusted);
                sceVu0AddVector(effectVector, effectVector, message->position.offset);
            }
        }
        command.slots[0].pointer = node8c00;
        message->slots[1].pointer = &D_01B00CF0;
        command.slots[2].pointer = source7240;
        EgoGrpPos_init(message);
        {
            r17 = &D_01B00CF0;
            message->transform.parent = r17;
            /* DEBT(ORDER): End the first use of s1 before storing the position pointer. */
            message->transform.position = D_01B00A20;
            message->transform.scale = D_01B00A50;
            command.transform.object = characterTransform;
            command.transform.rotation = rotation;
            func_01B1A868(&message->transform);
        }
        {
            SceneCharacterTransform *node = characterTransform;
            struct Chr *character = chr8ea0->chr;
            int joint = 0x72;
            ((SceneTranslationInit *)message)->parent = r17;
            node->character = character;
            node->joint = joint;
            command.translation.source = &node->node;
            command.translation.object = translation0;
        }
        func_01B17C60(&message->translation);
        translation0->translation[0] = -0.05f;
        translation0->translation[1] = 3.8f;
        /* Typed store, outside the union alias set. */
        ((SceneTranslationInit *)message)->parent = r17;
        translation0->translation[2] = -0.1f;
        command.translation.object = translation1;
        command.translation.source = &characterTransform->node;
        func_01B17C60(&message->translation);
        translation1->translation[0] = -0.55f;
        translation1->translation[1] = 15.0f;
        translation1->translation[2] = -0.1f;
        ((LinkedEffectInit *)message)->parent = r17;
        command.linked.node = linked0;
        command.linked.source = node8c00;
        command.linked.link = 0;
        EgoThTgt_init(&message->linked);
        message->linked.parent = r17;
        command.linked.node = linked1;
        command.linked.source = translation1;
        command.linked.link = linked0;
        EgoThTgt_init(&message->linked);
        KeThResHd_Init(pool0, 1, 0x80);
        KeThResHd_Init(pool1, 4, 0x60);
        message->pathParticle.parent = (ParticleNode *)&D_01B00D30;
        command.pathParticle.node = particle0;
        command.pathParticle.p4C = linked1;
        command.pathParticle.p44 = translation0;
        command.pathParticle.pool = pool0;
        command.pathParticle.p40 = path0;
        command.pathParticle.p48 = characterTransform;
        EgoThCst_init(&message->pathParticle);
        message->pathParticle.parent = (ParticleNode *)&D_01B00D30;
        command.pathParticle.node = particle1;
        command.pathParticle.p4C = linked1;
        command.pathParticle.p44 = translation0;
        command.pathParticle.pool = pool1;
        command.pathParticle.p40 = path1;
        command.pathParticle.p48 = characterTransform;
        EgoThCst_init(&message->pathParticle);
        message->tracker.parent = (ParticleNode *)&D_01B00D30;
        command.tracker.node = &positionEffect0->tracker;
        command.tracker.particle = particle0;
        EgoThLine_init(&message->tracker);
        message->tracker.parent = (ParticleNode *)&D_01B00D30;
        command.tracker.node = &positionEffect1->tracker;
        command.tracker.particle = particle0;
        EgoThLine_init(&message->tracker);
        thors_hammer_arcs_start(&D_01B0BC08, particle0, particle1,
                      linked0, linked1, positionEffect0);
        {
            /* DEBT(REG): Keep the header in a1 while preparing the target and argument. */
            struct Oef2Hdr *resource = D_01B00848;
            ResourceNodeInit *arg;
            message->resource.source = &D_01B00AB0;
            message->resource.parent = r17;
            arg = &message->resource;
            /* DEBT(ORDER): Prepare the argument before storing the header pointer. */
            __asm__("" : "+r"(r17), "+r"(arg));
            command.resource.resource = resource;
            command.resource.object = &D_01B0B8C0[0];
            command.resource.target = center;
            command.resource.index = 0;
            func_01B1B718(arg);
        }
        command.countdown.object = &D_01B0B8C0[0];
        command.countdown.frames = 0;
        func_01B1B6E0(&message->countdown);
        D_01B0B9D8.state = 0xA;
        object->state = 0xAU;
        object->stateFrames = 0;
        goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    }
    case 0xA:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00848, 5, 0));
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0xB:
        frame = object->stateFrames;
        if (frame >= 0x19) {
            SceneCommand_09208 *message = &command;
            ((SceneNodeInit *)&command)->node = scaleNode0;
            ((SceneNodeInit *)message)->parent = &D_01B00CF0;
            func_01B17790(&message->nodeInit);
            {
                /* DEBT(ORDER): Local aliases make GCC reload both array bases
                   after node initialization instead of sharing the earlier high half. */
                extern EgoVec scales[4] __asm__("D_01B09080");
                extern SceneTranslation translations[2] __asm__("D_01B08F40");
                EgoVec *scale = &scales[0];
                EgoStdMatInit *link = &command.component;
                r2.p = &D_01B00AB0;
                command.component.obj = particleTransform0;
                message->component.parent = r2.p;
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.w = 0.080000006f;
                scale->v.z = 1.0f;
                ((EgoStdMatInit *)message)->ringParent = &D_01B00CF0;
                ((EgoStdMatInit *)&command)->n0 = &translations[0].node;
                ((EgoStdMatInit *)&command)->n1 = rotation;
                ((EgoStdMatInit *)&command)->n2 = scale;
                func_01B18FB0(link);
            }
            prepareParticleProgram(&command.particle, &message->particle, particleObject0, particleTransform0, 5);
            func_01B1BF88(&message->particle);
            /* DEBT(FAKE): The index is dead after the call. A dummy output prevents
               GCC from merging the program 5 and program 8 call sequences. */
            __asm__("" : "+m"(command.particle.idx));
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0xC:
        frame = object->stateFrames;
        if (frame >= 0x35) {
            SceneCommand_09208 *message = &command;
            EgoNdPart *particle = particleObject4;
            command.slots[0].pointer = particleScale;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            particleScale->v.x = 1.0f;
            particleScale->v.w = 0.05f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            ((SceneNodeInit *)&command)->node = node91a0;
            ((SceneNodeInit *)message)->parent = &D_01B00CF0;
            func_01B17790(message);
            {
                int bone = D_01B00854;
                EgoChr *chr = chr8ea0;
                EgoVec *node = node91a0;
                EgoFloat4 *out;
                out = &node->v;
                *(EgoChr**)&command.bone.character = chr;
                *(int *)&command.bone.bone = bone;
                command.bone.out = out;
            }
            func_01B13830(&message->bone);
            {
                EgoVec *pos = node91a0;
                r4 = &D_01B091A0;
                command.component.obj = particleTransform4;
                message->component.parent = &D_01B00AB0;
                /* DEBT(ORDER): Keep the W store separate from the position pointer store. */
                *(volatile float *)&((EgoVec *)r4)->v.w = 1.0f;
                ((EgoStdMatInit *)message)->ringParent = &D_01B00CF0;
                command.component.n0 = pos;
                command.component.n1 = rotation;
                command.component.n2 = particleScale;
            }
            func_01B18FB0(&message->component);
            {
                /* DEBT(ORDER): Load the program table before storing the particle object. */
                void *heap = &D_01B1E340;
                r6 = *(EgoPartRes **)&D_01B1E36C;
                r3.i = 8;
                command.particle.obj = particle;
                message->particle.parent = &D_01B00D30;
                command.particle.transform = particleTransform4;
                command.particle.res = r6;
                message->particle.heap = heap;
                message->particle.idx = r3.i;
            }
            func_01B1BF88(&message->particle);
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0xD:
        frame = object->stateFrames;
        if (frame >= 0x36) {
            SceneCommand_09208 *message = &command;
            command.slots[0].pointer = vectorNode1;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            {
                /* DEBT(REG): Keep the joint index in a1 until the character pointer reuses it. */
                int bone = D_01B00850;
                EgoVec *node = vectorNode1;
                /* DEBT(REG): Store the output pointer from v1 before loading the character address. */
                EgoFloat4 *out;
                /* DEBT(ORDER): Materialize the node base separately from its vector offset. */
                out = &node->v;
                /* DEBT(ORDER): Keep the joint load ahead of the vector pointer store. */
                command.bone.bone = bone;
                command.bone.out = out;
                command.bone.character = chr8ea0;
            }
            func_01B13830(&message->bone);
            {
                EgoVec *pos = vectorNode1;
                r4 = &D_01B09170;
                command.component.obj = particleTransform3;
                message->component.parent = &D_01B00AB0;
                /* DEBT(ORDER): Keep the W store separate from the position pointer store. */
                *(volatile float *)&((EgoVec *)r4)->v.w = 1.0f;
                ((EgoStdMatInit *)message)->ringParent = &D_01B00CF0;
                command.component.n0 = pos;
                command.component.n1 = rotation;
                command.component.n2 = particleScale;
            }
            func_01B18FB0(&message->component);
            {
                EgoNode *parent;
                void *heap;
                /* DEBT(FAKE): Artificial v1 clobber makes GCC use a0 for the table address. */
                __asm__("" : : : "$3");
                r6 = D_01B1E36C;
                parent = &D_01B00D30;
                message->particle.parent = parent;
                command.particle.res = r6;
                heap = &D_01B1E340;
                /* DEBT(ORDER): Finish forming the heap address before storing program 8. */
                __asm__("" : : "r"(heap));
                message->particle.heap = heap;
                r5 = 8;
                message->particle.idx = r5;
                command.particle.obj = particleObject3;
                command.particle.transform = particleTransform3;
            }
            func_01B1BF88(&message->particle);
            object->state = 0x14U;
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x14:
        object->stateFrames = 0;
        object->state = 0x15U;
        /* fall through */
    case 0x15:
        frame = object->stateFrames;
        if (frame >= 0xF) {
            r4 = &D_01B0BC50;
            r3.i = 0x96;

            ((CompanionController *)r4)->state = r3.i;
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x16:
        frame = object->stateFrames;
        if (frame >= 0x14) {
            SceneCommand_09208 *message = &command;
            command.slots[0].pointer = scaleNode1;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            {
                EgoStdMat *parent = &D_01B00AB0;
                EgoStdMatInit *link = &command.component;
                command.component.obj = particleTransform1;
                link->parent = parent;
                scaleNode1->v.x = 1.0f;
                scaleNode1->v.y = 1.0f;
                scaleNode1->v.w = 0.03f;
                scaleNode1->v.z = 1.0f;
                ((EgoStdMatInit *)message)->ringParent = &D_01B00CF0;
                ((EgoStdMatInit *)&command)->n0 = &translation0->node;
                ((EgoStdMatInit *)&command)->n1 = rotation;
                ((EgoStdMatInit *)&command)->n2 = scaleNode1;
                func_01B18FB0(link);
            }
            r3.i = 7;
            prepareParticleProgram(&command.particle, &message->particle, &D_01B0AAC0[1], particleTransform1, r3.i);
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
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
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
            SceneCommand_09208 *message = &command;
            command.colorInit.transition = color;
            message->colorInit.parent = &D_01B00D30;
            EgoFlash_init(&message->colorInit);
            {
                /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the channel values. */
                initWhiteFadeOut(color);
                orderWhiteFade(&command.color, color, &color->current.a);
                step = 1.0f / 24.0f;
                command.color.transition = color;
                message->color.step = step;
                /* DEBT(ORDER): Load the unit scale into f20 after the fade call. */
                __asm__("" : "+m"(command.color.step) : : "$f20");
                message->color.repetitions = 1;
            }
            EgoFlash_start_fade(&message->color);
            command.slots[0].pointer = copiedPosition;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            sceVu0CopyVector(&copiedPosition->v, &translation0->node.v);
            command.slots[0].pointer = scaleNode3;
            message->slots[1].pointer = &D_01B00CF0;
            func_01B17790(message);
            {
                EgoStdMat *parent;
                command.component.obj = particleTransform2;
                parent = &D_01B00AB0;
                scaleNode3->v.x = 1.0f;
                scaleNode3->v.y = 1.0f;
                scaleNode3->v.z = 1.0f;
                scaleNode3->v.w = 0.048f;
                ((EgoStdMatInit *)message)->ringParent = &D_01B00CF0;
                ((EgoStdMatInit *)message)->parent = parent;
                ((EgoStdMatInit *)&command)->n0 = &translation0->node;
                ((EgoStdMatInit *)&command)->n1 = rotation;
                ((EgoStdMatInit *)&command)->n2 = scaleNode3;
            }
            func_01B18FB0(&message->component);
            {
                EgoNdPart *obj = &D_01B0AAC0[2];
                r3.p = D_01B1E36C;
                r2.i = 2;
                command.particle.transform = particleTransform2;
                command.particle.res = r3.p;
                command.particle.obj = obj;
                message->particle.heap = &D_01B1E340;
                message->particle.idx = r2.i;
                message->particle.parent = &D_01B00D30;
            }
            func_01B1BF88(&message->particle);
            particleScale->v.w = 0.4f;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleTransform3->n0 = &translation0->node;
            m70 = particleObject3;
            func_01B1BFD8(&m70);
            prepareParticleProgram(&command.particle, &message->particle, particleObject3, particleTransform3, 9);
            func_01B1BF88(&message->particle);
            message->resource.parent = &D_01B00CF0;
            message->resource.source = &D_01B00AB0;
            /* DEBT(ORDER): Use typed stores so the target precedes the index
               and the object store fills the call delay slot. */
            ((ResourceNodeInit *)&command)->target = translation0;
            ((ResourceNodeInit *)&command)->resource = D_01B00848;
            ((ResourceNodeInit *)message)->index = 1;
            ((ResourceNodeInit *)&command)->object = &D_01B0B8C0[1];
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
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x28: {
        SceneCommand_09208 *message = &command;
        command.slots[0].pointer = node9200;
        message->slots[1].pointer = &D_01B00CF0;
        func_01B17790(message);
        {
            EgoStdMat *parent = &D_01B00AB0;
            command.component.obj = particleTransform5;
            message->component.parent = parent;
            node9200->v.x = 1.0f;
            node9200->v.y = 1.0f;
            node9200->v.w = 0.12f;
            node9200->v.z = 1.0f;
            ((EgoStdMatInit *)message)->ringParent = &D_01B00CF0;
            ((EgoStdMatInit *)&command)->n0 = node8c00;
            ((EgoStdMatInit *)&command)->n1 = rotation;
            ((EgoStdMatInit *)&command)->n2 = node9200;
        }
        func_01B18FB0(&message->component);
        prepareParticleProgram(&command.particle, &message->particle, particleObject5, particleTransform5, 3);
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
            r4 = &D_01B0BC50;
            r3.i = 0xC8;

            ((CompanionController *)r4)->state = r3.i;
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x2A:
        frame = object->stateFrames;
        if (frame >= 0x32) {
            r4 = &D_01B0B9D8;
            r3.i = 0x32;

            ((CharacterController *)r4)->state = r3.i;
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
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
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x32:
        object->state = 0x33U;
        /* fall through */
    case 0x33: {
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00848, 5, 0));
        /* DEBT(FAKE): Reserve s1 for the later resource node so the header base stays in s2. */
        __asm__ volatile("" ::: "$17");
        D_01B0BC50.state = 0x19A;
        scaleNode0->v.w = 0.0385f;
        scaleNode0->v.x = 1.0f;
        scaleNode0->v.y = 1.0f;
        scaleNode0->v.z = 1.0f;
        m74 = particleObject0;
        func_01B1BFD8(&m74);
        {
            SceneCommand_09208 *message = &command;
            prepareParticleRestart(&command.particle, &message->particle, particleObject0, particleTransform0,
                                   D_01B1E36C, &D_01B1E340, &D_01B00D30, 4);
            func_01B1BF88(&message->particle);
            {
                ResourceNodeInit *message = &command.resource;
                struct Oef2Hdr *resource = *(struct Oef2Hdr *volatile *)&D_01B00848; /* DEBT(FAKE): volatile read steers load order */
                int index = 2;
                void *source;
                r17 = &D_01B0B8C0[2];
                *(void *volatile *)&message->parent = &D_01B00CF0;
                source = &D_01B00AB0;
                /* DEBT(ORDER): Prepare the source before reusing v0 for the target. */
                __asm__("" : "+r"(source));
                message->source = source;
                command.resource.target = translation0;
                /* DEBT(FAKE): End the dummy a0 range and delay the header store until the
                 * target is written. The next assignment supplies the actual header. */
                __asm__("" : "+m"(command.resource.target), "=m"(command.resource.resource) : "r"(r4), "r"(index));
                command.resource.resource = resource;
                message->index = index;
                {
                    ResourceNodeInit *arg = message;
                    command.resource.object = r17;
                    func_01B1B718(arg);
                }
                command.countdown.object = r17;
                command.countdown.frames = 0;
                func_01B1B6E0(&command.countdown);
            }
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
            D_01B0B9D8.state = 0x3C;
            D_01B0BC08.state = 0x1E;
            D_01B0BC50.state = 0x190;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.044999998f;
            particleTransform4->n0 = &positionEffect0->position;
            m78 = particleObject4;
            func_01B1BFD8(&m78);
            {
                EgoPartArg *message = &command.particle;
                prepareParticleRestart(&command.particle, message, particleObject4, particleTransform4,
                                       D_01B1E36C, &D_01B1E340, &D_01B00D30, 6);
                func_01B1BF88(message);
            }
            {
                ResourceNodeInit *message = &command.resource;
                struct Oef2Hdr *resource = *(struct Oef2Hdr *volatile *)&D_01B00848; /* DEBT(FAKE): volatile read steers load order */
                r5 = 5;
                r17 = &D_01B0B8C0[4];
                /* DEBT(FAKE): Create a dummy a0 live range across address calculations. */
                __asm__("" : "=r"(r4));
                *(void *volatile *)&message->parent = &D_01B00CF0;
                *(void *volatile *)&message->source = &D_01B00AB0;
                command.resource.target = positionEffect0;
                /* DEBT(FAKE): End the dummy range with the index ready at the target store. */
                __asm__("" : "+m"(command.resource.target) : "r"(r4), "r"(r5));
                command.resource.resource = resource;
                message->index = r5;
                ((ResourceNodeInit *)&command)->object = r17;
                func_01B1B718(message);
            }
            command.countdown.frames = 0;
            command.countdown.object = &D_01B0B8C0[4];
            func_01B1B6E0(&command.countdown);
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x35: {
        if (positionEffect0->tracker.flags & 1) {
            m7C = particleObject4;
            EgoNdPart_free(&m7C);
            m80 = particleObject4;
            func_01B1BFD8(&m80);
            m84 = particleTransform4;
            func_01B190A8(&m84);
            m88 = particleTransform4;
            func_01B19000(&m88);
            object->state = 0x3CU;
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        frame = object->stateFrames;
        break;
    }
    case 0x3C:
        object->state = 0x3DU;
        /* fall through */
    case 0x3D: {
        SceneCommand_09208 *message;
        particleScale->v.w = 0.28f;
        particleScale->v.x = 1.0f;
        particleScale->v.y = 1.0f;
        particleScale->v.z = 1.0f;
        sceVu0CopyVector(&vectorNode1->v, &positionEffect0->position.v);
        particleTransform3->n0 = vectorNode1;
        m8C = particleObject3;
        func_01B1BFD8(&m8C);
        message = &command;
        prepareParticleProgram(&command.particle, &message->particle, particleObject3, particleTransform3, 0);
        func_01B1BF88(&message->particle);
        {
            r6 = *(struct Oef2Hdr *volatile *)&D_01B00848; /* DEBT(FAKE): volatile read steers load order */
            r5 = 3;
            r17 = &D_01B0B8C0[3];
            /* DEBT(ORDER): Store the parent before the transform and target pointers. */
            *(void *volatile *)&message->resource.parent = &D_01B00CF0;
            command.resource.source = particleTransform3;
            message->resource.target = D_01B00A20;
            command.resource.resource = r6;
            message->resource.index = r5;
            command.resource.object = r17;
        }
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
            SceneCommand_09208 *message = &command;
            blur = &D_01B08C40;
            command.blurInit.position = (BlurPositionNode *)vectorNode1;
            message->blurInit.parent = &D_01B00D30;
            message->blurInit.transform = (ComponentTransformNode *)&D_01B00AB0;
            command.blurInit.object = blur;
            EgdBlur2_init(&message->blurInit);
            START_BLUR_FADE_29(command, message, colorAndScalar, blur, ego_color_scalar_fade_start);
            frame = 0;
            object->stateFrames = 0;
            object->state = (u32)(object->state + 1);
        }
        goto check3F; /* DEBT(GOTO): skip redundant reload on fallthrough to case 0x3F */
    case 0x3F:
        frame = object->stateFrames;
    check3F:
        if (frame >= 0x1E) {
            SceneCommand_09208 *message = &command;
            /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the two color values. */
            initWhiteFade(color);
            orderWhiteFade(&command.color, color, &color->target.a);
            step = 1.0f / 30.0f;
            command.color.transition = color;
            message->color.step = step;
            message->color.repetitions = 1;
            EgoFlash_start_fade_and_detach(&message->color);
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x40:
        frame = object->stateFrames;
        if (frame >= 0x3A) {
            MsSetChrPos(D_01B00910, object->position);
            {
                float *saved = object->savedVector;
                sceVu0CopyVector(source7240->position, saved);
            }
            object->state = 0x46U;
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x46:
        MsEffectEndMotion(chr8ea0->id, 0);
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
            EgoNdPart_free(&m98);
            m9C = particleObject5;
            func_01B1BFD8(&m9C);
            mA0 = particleObject3;
            EgoNdPart_free(&mA0);
            mA4 = particleObject3;
            func_01B1BFD8(&mA4);
            mA8 = positionEffect0;
            EgoThLine_detach(&mA8);
            mAC = positionEffect0;
            func_01B0FD48(&mAC);
            mB0 = positionEffect1;
            EgoThLine_detach(&mB0);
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
            EgoThTgt_detach(&mC8);
            mCC = linked0;
            func_01B11D90(&mCC);
            mD0 = linked1;
            EgoThTgt_detach(&mD0);
            mD4 = linked1;
            func_01B11D90(&mD4);
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x48:
        frame = object->stateFrames;
        if (frame >= 2) {
            SceneCommand_09208 *message = &command;
            /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the two color values. */
            initWhiteFadeOut(color);
            orderWhiteFade(&command.color, color, &color->current.a);
            step = 0.1f;
            command.color.transition = color;
            message->color.step = step;
            message->color.repetitions = 1;
            EgoFlash_start_fade_and_detach(&message->color);
            MsSetDamage(D_01B00904, -5, 0);
            command.lightThreshold.fade.object = lighting;
            message->lightThreshold.fade.rate = 0.02f;
            message->lightThreshold.endThreshold = 1.0f;
            lighting->factors[2] = 1.0f;
            lighting->factors[1] = 1.0f;
            lighting->factors[0] = 1.0f;
            lighting->color[2] = 1.0f;
            lighting->color[1] = 1.0f;
            lighting->color[0] = 1.0f;
            lighting->factors[3] = 1.0f;
            command.lightThreshold.fade.mode = 0;
            EgoBgVal_start_fade_with_threshold(&message->lightThreshold);
            frame = object->stateFrames;
            object->state = (u32)(object->state + 1);
        }
        break;
    case 0x49:
        frame = object->stateFrames;
        if (frame >= 0x32) {
            object->state = 0x2710U;
            goto dispatch; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 0x2710:
        D_01B0B9D8.state = (s32)state;
        D_01B0BA10.state = (s32)state;
        D_01B0BC08.state = (s32)state;
        D_01B0BC50.state = (s32)state;
        mD8 = sceneCharacter;
        func_01B13EE0(&mD8);
        mDC = sceneCharacter;
        func_01B13DD8(&mDC);
        {
            mE0 = update->node;
            EgoListItm_unlink(&mE0);
        }
        frame = object->stateFrames;
        break;
    }
    object->stateFrames = (s32)((u32)frame + 1U);
    object->totalFrames = (s32)((u32)object->totalFrames + 1U);
}
