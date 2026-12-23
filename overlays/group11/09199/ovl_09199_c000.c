#include "p8_particle_setup.h"
#include "../../particle_tracker.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../blur_node.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_animation_restart.h"
#include "../../scene_translation.h"
#include "../../scene_controller_state.h"

#include "ovl_resident.h"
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

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850;
extern s32 D_01B00854;
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B00904;
extern u8 D_01B00A20[];
extern u8 D_01B00A50[];
extern ComponentTransformNode D_01B00AB0;
extern EgoNode D_01B00CF0;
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
extern BlurNode D_01B06E30;
extern ColorTransition D_01B06F30;
extern EgoChr D_01B06FF0;
extern EgoChr D_01B07090;
extern SceneTranslation D_01B07130[2];
extern EgoVec D_01B07270[9];
/* DEBT(ORDER): Separate relocations for the state 22 initializer and
   the two joint W stores at D_01B07270 indices 1, 5 and 6 respectively. */
extern EgoVec D_01B072A0;
extern EgoVec D_01B07360;
extern EgoVec D_01B07390;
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

struct AtelRumbleBank;
extern s32 MsGetSummonerNum(s32);

extern void thors_hammer_arcs_start(void *, void *, void *, void *, void *, void *);
extern void EgoThLine_init(ParticleTrackerInit *);
extern void func_01B0DCA0(void *);
extern void EgoThLine_detach(void *);
extern void EgoGrpPos_init(void *);
extern void EgoThCst_init(ParticleNodeInit *);
extern void func_01B0F8B8(void *);
extern void func_01B0FAA0(void *);
extern void EgoThTgt_init(LinkedEffectInit *);
extern void func_01B0FB78(LinkedEffectNode **);
extern void EgoThTgt_detach(LinkedEffectNode **);
extern void EgdBlur2_init(BlurNodeInit *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade(ColorTransitionMessage *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
typedef struct {
    EgoChr *object;
    s32 bone;
    float *position;
} BonePositionMessage_09199_c000;

extern void func_01B11618(BonePositionMessage_09199_c000 *);
extern void func_01B11B20(CharacterNodeInit *);
extern void func_01B11BC0(EgoChr **);
extern void func_01B11CC8(EgoChr **);
extern void func_01B148C0(ModelLightInit *);
extern void EgoBgVal_start_fade(void *);

extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);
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
extern void EgoNdPart_free(void *);
extern void EgoListItm_unlink(SceneTaskLink **);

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
    BonePositionMessage_09199_c000 bonePosition;
    ColorTransitionMessage color;
    BlurNodeInit blur;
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

/* DEBT(ORDER): Pass the same message twice to preserve stack and register addressing. */
static inline void setup_animation(Msg50 *msg, Msg50 *m, AnimationNode *node,
                                   ComponentTransformNode *component, int program)
{
    int selected = program;
    /* DEBT(REG): Keep the loaded animation programs in a2 while filling the message. */
    register AnimationPrograms *resource __asm__("$6") = D_01B1C15C;
    u8 *data = D_01B1C130;
    msg->animation.object = node;
    m->animation.parent = &D_01B00D30;
    msg->animation.transform = component;
    msg->animation.resource = resource;
    m->animation.data = data;
    m->animation.index = selected;
}

void ixion_thors_hammer_scene_task(ArgC000 *arg)
{
    /* DEBT(TYPE): unpinned int/ptr locals change regalloc on pinned $3/$5 */
    typedef union { void *p; int i; } RegS;
    register void *r2 __asm__("$2");
    register RegS r3 __asm__("$3");
    register void *r4 __asm__("$4");
    register RegS r5 __asm__("$5");
    register void *r6 __asm__("$6");
    register ResourceNode *r17 __asm__("$17");
    register float step __asm__("$f2");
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
    EgoChr *mE8;
    EgoChr *mEC;
    SceneTaskLink *taskToUnlink;
    EgoVec *center = &D_01B07270[4];
    EgoVec *p73c0 = center + 3;
    EgoVec *p7270 = center - 4;
    ModelLight *p6d30 = &D_01B06D30;
    BlurNode *p6e30 = &D_01B06E30;
    ColorTransition *p6f30 = &D_01B06F30;
    /* DEBT(ORDER): Give states 12, 13, 22 and 40 a separate reference to the same
       rotation array so GCC reloads it after the position address. */
    extern u8 sharedRotation[] __asm__("D_01B07750");
    u8 *rotationBase = sharedRotation;
    SceneCharacterTransform *p6bd0 = &D_01B06BD0;
    u8 *scaleNode = D_01B00A50;
    EgoChr *p7090 = &D_01B07090;
    SceneTranslation *p7130 = &D_01B07130[0];
    SceneTranslation *p7180 = &D_01B07130[1];
    ParticleTracker *p5280 = &D_01B05280;
    EgoVec *p72a0 = center - 3;
    EgoVec *p72d0 = center - 2;
    EgoVec *p7300 = center - 1;
    EgoVec *p7360 = center + 1;
    EgoVec *p7390 = center + 2;
    EgoVec *p73f0 = center + 4;
    ComponentTransformNode *p77b0 = &D_01B077B0[0];
    ComponentTransformNode *p7900 = &D_01B077B0[1];
    AnimationNode *p8cb0 = &D_01B08CB0[0];
    AnimationNode *p8db0 = &D_01B08CB0[1];
    ComponentTransformNode *p7ba0 = &D_01B077B0[3];
    ComponentTransformNode *p7cf0 = &D_01B077B0[4];
    ParticleNode *p5120 = &D_01B05120;
    ParticleNode *p5180 = &D_01B05180;
    LinkedEffectNode *p51e0 = &D_01B051E0[0];
    LinkedEffectNode *p5230 = &D_01B051E0[1];
    ParticleTracker *p52c0 = &D_01B052C0;
    EgoChr *p6ff0 = &D_01B06FF0;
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
        m->lightInit.parent = (struct EgoNode *)&D_01B00D30;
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
        EgoBgVal_start_fade(m);
        m->p.p4 = &D_01B00CF0;
        m50.p.p0 = p6df0;
        m50.p.p8 = p5440;
        EgoGrpPos_init(m);
        {
            void *position;
            r2 = &m50.m60.message;
            m50.m60.message.object = &p6bd0->node;
            ((TransformNodeInit *)r2)->scale = scaleNode;
            /* DEBT(ORDER): Keep the command in v0 through the scale store
               before preparing the position and rotation addresses. */
            __asm__("" : "+r"(r2));
            position = D_01B00A20;
            ((TransformNodeInit *)r2)->position = position;
            ((TransformNodeInit *)r2)->parent = &D_01B00CF0;
            m50.m60.message.rotation = D_01B07750;
            func_01B18650((TransformNodeInit *)r2);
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
        p7180->translation[0] = -0.55f;
        p7180->translation[1] = 15.0f;
        p7180->translation[2] = -0.1f;
        ((LinkedEffectInit *)m)->parent = &D_01B00CF0;
        m50.linked.node = p51e0;
        m50.linked.source = p6df0;
        m50.linked.link = 0;
        EgoThTgt_init(&m->linked);
        m->linked.parent = &D_01B00CF0;
        m50.linked.node = p5230;
        m50.linked.source = p7180;
        m50.linked.link = p51e0;
        EgoThTgt_init(&m->linked);
        KeThResHd_Init(pool70, 1, 96);
        KeThResHd_Init(pool1fd0, 4, 64);
        m->particle.parent = &D_01B00D30;
        m50.particle.node = p5120;
        m50.particle.p4C = p5230;
        m50.particle.p44 = p7130;
        m50.particle.pool = pool70;
        m50.particle.p40 = p860;
        m50.particle.p48 = p6bd0;
        EgoThCst_init(&m->particle);
        m->particle.parent = &D_01B00D30;
        m50.particle.node = p5180;
        m50.particle.p4C = p5230;
        m50.particle.p44 = p7130;
        m50.particle.pool = pool1fd0;
        m50.particle.p40 = p8b0;
        m50.particle.p48 = p6bd0;
        EgoThCst_init(&m->particle);
        m->tracker.parent = &D_01B00D30;
        m50.tracker.node = p5280;
        m50.tracker.particle = p5120;
        EgoThLine_init(&m->tracker);
        m->tracker.parent = &D_01B00D30;
        m50.tracker.node = p52c0;
        m50.tracker.particle = p5120;
        EgoThLine_init(&m->tracker);
        thors_hammer_arcs_start(&D_01B09DF8, p5120, p5180, p51e0, p5230, p5280);
        {
            struct Oef2Hdr *res = D_01B00848;
            void *src = &D_01B00AB0;
            m->resource.parent = &D_01B00CF0;
            m->resource.source = src;
            m50.resource.resource = res;
            /* DEBT(ORDER): Store the resource node before clearing its index. */
            *(ResourceNode *volatile *)&m50.resource.object = &D_01B09AB0[0];
            /* DEBT(ORDER): Clear the index after the node address is ready. */
            *(volatile s32 *)&m50.resource.index = 0;
            m50.resource.target = center;
        }
        func_01B19500(&m->resource);
        m50.countdown.object = &D_01B09AB0[0];
        m50.countdown.frames = 0;
        func_01B194C8(&m->countdown);
        D_01B09DC0.state = 10;
        s7->state = 10;
        s7->w2C = 0;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 10:
        if (s7->w2C >= 15) {
            TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00848, 5, 0));
            s7->state++;
        }
        break;
    case 11:
        if (s7->w2C >= 25) {
            Msg50 *m = &m50;
            m50.p.p0 = p7270;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            {
                /* DEBT(ORDER): Write component data before the scale factor and position. */
                m50.transform.object = p77b0;
                *(void *volatile *)&m->transform.componentData = &D_01B00AB0;
                p7270->v.x = 1.0f;
                p7270->v.y = 1.0f;
                p7270->v.z = 1.0f;
                *(volatile float *)&p7270->v.w = 0.08000000566244125f;
                /* DEBT(ORDER): Use the typed ring parent at offset 4 and separate
                   transform stores to keep the parent after the Z and W writes. */
                ((EgoStdMatInit *)m)->ringParent = &D_01B00CF0;
                *(void *volatile *)&((ComponentTransformInit *)&m50)->position = p7130;
                r2 = D_01B07750;
                ((ComponentTransformInit *)&m50)->rotation = r2;
                ((ComponentTransformInit *)&m50)->scale = p7270;
            }
            func_01B16D98(&m->transform);
            r3.i = 5;
            setup_animation(&m50, m, p8cb0, p77b0, r3.i);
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
            p73c0->v.x = 1.0f;
            /* DEBT(ORDER): Write W before Y and Z, then attach the position node. */
            *(volatile float *)&p73c0->v.w = 0.05f;
            *(volatile float *)&p73c0->v.y = 1.0f;
            *(volatile float *)&p73c0->v.z = 1.0f;
            *(void *volatile *)&m50.p.p0 = p7390;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            m50.bonePosition.object = p7090;
            m50.bonePosition.bone = D_01B00854;
            m50.bonePosition.position = &p7390->v.x;
            func_01B11618(&m->bonePosition);
            {
                r4 = &D_01B07390;
                m50.transform.object = p7cf0;
                m->transform.componentData = &D_01B00AB0;
                /* DEBT(ORDER): Keep the W store after component data while using a separate position pointer. */
                __asm__("" : "+r"(r4) : "m"(m50.transform.componentData));
                /* DEBT(ORDER): Keep r4 in a0 through the object store
                   so the position address is ready before the parent store. */
                __asm__("" : "+m"(m50.transform.object) : "r"(r4));
                ((EgoVec *)r4)->v.w = 1.0f;
                m->transform.parent = &D_01B00CF0;
                m50.transform.position = p7390;
                m50.transform.rotation = rotationBase;
                m50.transform.scale = p73c0;
            }
            func_01B16D98(&m->transform);
            r3.i = 8;
            setup_animation(&m50, m, p90b0, p7cf0, r3.i);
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
            m50.bonePosition.position = &p7360->v.x;
            func_01B11618(&m->bonePosition);
            {
                EgoVec *pos = p7360;
                r4 = &D_01B07360;
                m50.transform.object = p7ba0;
                m->transform.componentData = &D_01B00AB0;
                /* DEBT(ORDER): Keep the W store separate from the position pointer store. */
                *(volatile float *)&((EgoVec *)r4)->v.w = 1.0f;
                ((EgoStdMatInit *)m)->ringParent = &D_01B00CF0;
                m50.transform.position = pos;
                m50.transform.rotation = rotationBase;
                m50.transform.scale = p73c0;
            }
            func_01B16D98(&m->transform);
            {
                void *parent;
                /* DEBT(FAKE): Artificial v1 clobber selects a0 for the table address. */
                __asm__("" : : : "$3");
                r6 = D_01B1C15C;
                parent = &D_01B00D30;
                m->animation.parent = parent;
                m50.animation.resource = r6;
                r3.p = D_01B1C130;
                r5.i = 8;
                m->animation.data = r3.p;
                m->animation.index = r5.i;
            }
            {
                r3.p = &D_01B08CB0[3];
                r5.p = &D_01B077B0[3];
                /* DEBT(ORDER): Form both addresses before the final two stores. */
                __asm__("" : "+r"(r3.p), "+r"(r5.p));
                m50.animation.object = r3.p;
                m50.animation.transform = r5.p;
            }
            func_01B19D70(&m->animation);
            s7->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
            EgoNode *parent = &D_01B00CF0;
            Msg50 *m = &m50;
            m50.p.p0 = &D_01B072A0;
            m->p.p4 = parent;
            func_01B15578(m);
            m50.transform.object = p7900;
            m->transform.componentData = &D_01B00AB0;
            p72a0->v.x = 1.0f;
            p72a0->v.y = 1.0f;
            p72a0->v.z = 1.0f;
            p72a0->v.w = 0.03f;
            /* DEBT(ORDER): As in state 11, store the ring parent after Z and W. */
            ((EgoStdMatInit *)m)->ringParent = parent;
            ((ComponentTransformInit *)&m50)->position = p7130;
            ((ComponentTransformInit *)&m50)->rotation = rotationBase;
            ((ComponentTransformInit *)&m50)->scale = p72a0;
            func_01B16D98(&m->transform);
            r3.i = 7;
            setup_animation(&m50, m, p8db0, p7900, r3.i);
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
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
            EgoFlash_init(m);
            {
                initWhiteFadeOut(p6f30);
                orderWhiteFade(&m50.color, p6f30, &p6f30->current.a);
                step = 1.0f / 24.0f;
                m50.color.transition = p6f30;
                m->color.step = step;
                /* DEBT(ORDER): Delay the unit scale load until after the fade call. */
                __asm__("" : "+m"(m50.color.step) : : "$f20");
                m->color.repetitions = 1;
            }
            EgoFlash_start_fade(&m->color);
            m->p.p0 = p72d0;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            sceVu0CopyVector(&p72d0->v.x, &p7130->node.v);
            m->p.p0 = p7300;
            m->p.p4 = &D_01B00CF0;
            func_01B15578(m);
            {
                ComponentTransformNode *parent;
                /* DEBT(ORDER): Keep the object and W stores before the rotation
                   and scale pointers, then write XYZ before the scene parent. */
                m50.transform.object = p7a50;
                parent = &D_01B00AB0;
                *(volatile float *)&p7300->v.w = 0.048f;
                ((volatile ComponentTransformInit *)&m50)->rotation = rotationBase; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ComponentTransformInit *)&m50)->scale = p7300; /* DEBT(FAKE): volatile cast steers store order */
                *(volatile float *)&p7300->v.x = 1.0f;
                *(volatile float *)&p7300->v.y = 1.0f;
                *(volatile float *)&p7300->v.z = 1.0f;
                ((volatile ComponentTransformInit *)&m->transform)->parent = &D_01B00CF0; /* DEBT(FAKE): volatile cast steers store order */
                m->transform.componentData = parent;
                m50.transform.position = p7130;
            }
            func_01B16D98(&m->transform);
            m->animation.object = p8eb0;
            m50.animation.transform = p7a50;
            m50.animation.resource = D_01B1C15C;
            m->animation.data = D_01B1C130;
            m->animation.index = 2;
            m->animation.parent = &D_01B00D30;
            func_01B19D70(&m->animation);
            p73c0->v.x = 1.0f;
            p73c0->v.y = 1.0f;
            p73c0->v.z = 1.0f;
            p73c0->v.w = 0.4f;
            p7ba0->position = p7130;
            m80 = p8fb0;
            func_01B19DC0(&m80);
            {
                /* DEBT(ORDER): Load the program table before storing the parent and transform in order. */
                AnimationPrograms *programs = *(void *volatile *)&D_01B1C15C;
                m50.animation.object = p8fb0;
                *(void *volatile *)&m->animation.parent = &D_01B00D30;
                *(ComponentTransformNode *volatile *)&m50.animation.transform = p7ba0;
                m50.animation.resource = programs;
                m->animation.data = D_01B1C130;
                m->animation.index = 9;
            }
            func_01B19D70(&m->animation);
            m->resource.parent = &D_01B00CF0;
            m->resource.source = &D_01B00AB0;
            /* DEBT(ORDER): Use typed stores for the last four fields so the index
               precedes the object store in the call delay slot. */
            ((ResourceNodeInit *)&m50)->target = p7130;
            ((ResourceNodeInit *)&m50)->resource = D_01B00848;
            ((ResourceNodeInit *)m)->index = 1;
            ((ResourceNodeInit *)&m50)->object = &D_01B09AB0[1];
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
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 40: {
        Msg50 *m = &m50;
        m50.p.p0 = p73f0;
        m->p.p4 = &D_01B00CF0;
        func_01B15578(m);
        p73f0->v.x = 1.0f;
        p73f0->v.y = 1.0f;
        p73f0->v.z = 1.0f;
        p73f0->v.w = 0.12f;
        m50.transform.object = p7e40;
        m->transform.componentData = &D_01B00AB0;
        /* DEBT(ORDER): As in state 11, store the ring parent after Z and W. */
        ((EgoStdMatInit *)m)->ringParent = &D_01B00CF0;
        ((ComponentTransformInit *)&m50)->position = p6df0;
        ((ComponentTransformInit *)&m50)->rotation = rotationBase;
        ((ComponentTransformInit *)&m50)->scale = p73f0;
        func_01B16D98(&m->transform);
        r3.i = 3;
        setup_animation(&m50, m, p91b0, p7e40, r3.i);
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
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 50:
        s7->state = 51;
        /* fallthrough */
    case 51: {
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00848, 5, 0));
        /* DEBT(FAKE): Reserve s1 for resource setup so the header base stays in s2. */
        {
            void **stop;
            /* DEBT(ORDER): The single iteration keeps the scale node in s6 across the restart. */
            do {
                D_01B09E40.state = 410;
                stop = &m84;
                /* DEBT(FAKE): The empty output delays the stop argument until after the
                   signal setup. The node assignment below supplies the actual value. */
                __asm__("" : "=m"(m84), "+r"(stop) :  : "$17");
                p7270->v.x = 1.0f;
                p7270->v.y = 1.0f;
                p7270->v.z = 1.0f;
                p7270->v.w = 0.0385f;
                m84 = p8cb0;
            } while (0);
            func_01B19DC0(stop);
        }
        {
            Msg50 *m = &m50;
            prepareRestart(&m50.animation, &m->animation, p8cb0, p77b0,
                           D_01B1C15C, D_01B1C130, &D_01B00D30, 4);
            func_01B19D70(&m->animation);
            {
                ResourceNodeInit *message = &m50.resource;
                /* DEBT(ORDER): Load the header before the parent store. */
                struct Oef2Hdr *resource = *(struct Oef2Hdr *volatile *)&D_01B00848;
                void *source;
                r5.i = 2;
                r17 = &D_01B09AB0[2];
                *(void *volatile *)&message->parent = &D_01B00CF0;
                source = &D_01B00AB0;
                /* DEBT(ORDER): Prepare the source before reusing v0 for the target. */
                __asm__("" : "+r"(source));
                message->source = source;
                m50.resource.target = p7130;
                /* DEBT(ORDER): Keep the header live until the target is stored so its
                   store separates the two halves of the node address. */
                __asm__("" : "+r"(resource) : "r"(r4), "r"(r5.i), "m"(m50.resource.target));
                m50.resource.resource = resource;
                message->index = r5.i;
                {
                    ResourceNodeInit *arg = message;
                    m50.resource.object = r17;
                    func_01B19500(arg);
                }
            }
            m50.countdown.object = &D_01B09AB0[2];
            m50.countdown.frames = 0;
            func_01B194C8(&m->countdown);
        }
        s7->w2C = 0;
        s7->state++;
        break;
    }
    case 52:
        if (p7300->v.w > 0.03f) {
            p7300->v.w -= 0.001f;
        }
        if (s7->w2C >= 67) {
            D_01B09DC0.state = 60;
            D_01B09DF8.state = 30;
            D_01B09E40.state = 400;
            p73c0->v.x = 1.0f;
            p73c0->v.y = 1.0f;
            p73c0->v.z = 1.0f;
            p73c0->v.w = 0.044999998062849045f;
            p7cf0->position = p5280;
            m88 = p90b0;
            func_01B19DC0(&m88);
            {
                AnimationNodeInit *message = &m50.animation;
                prepareRestart(&m50.animation, message, p90b0, p7cf0,
                               D_01B1C15C, D_01B1C130, &D_01B00D30, 6);
                func_01B19D70(message);
            }
            {
                ResourceNodeInit *message = &m50.resource;
                /* DEBT(ORDER): Load the header before writing the parent and source in that order. */
                struct Oef2Hdr *resource = *(struct Oef2Hdr *volatile *)&D_01B00848;
                r5.i = 5;
                r17 = &D_01B09AB0[4];
                /* DEBT(FAKE): Create a dummy a0 live range across address calculations. */
                __asm__("" : "=r"(r4));
                *(void *volatile *)&message->parent = &D_01B00CF0;
                *(void *volatile *)&message->source = &D_01B00AB0;
                m50.resource.target = p5280;
                /* DEBT(FAKE): End the dummy range with the index ready at the target store. */
                __asm__("" : "+m"(m50.resource.target) : "r"(r4), "r"(r5.i));
                m50.resource.resource = resource;
                message->index = r5.i;
                message->object = r17;
                func_01B19500(message);
            }
            m50.countdown.frames = 0;
            m50.countdown.object = &D_01B09AB0[4];
            func_01B194C8(&m50.countdown);
            s7->state++;
        }
        break;
    case 53:
        if (p5280->flags & 1) {
            m8C = p90b0;
            EgoNdPart_free(&m8C);
            m90 = p90b0;
            func_01B19DC0(&m90);
            m94 = p7cf0;
            func_01B16E90(&m94);
            m98 = p7cf0;
            func_01B16DE8(&m98);
            s7->state = 60;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 60:
        s7->state = 61;
        /* fallthrough */
    case 61: {
        p73c0->v.x = 1.0f;
        p73c0->v.y = 1.0f;
        p73c0->v.z = 1.0f;
        p73c0->v.w = 0.28f;
        sceVu0CopyVector(&p7360->v.x, p5280->position);
        p7ba0->position = p7360;
        m9C = p8fb0;
        func_01B19DC0(&m9C);
        {
            Msg50 *m = &m50;
            {
                r5.p = D_01B1C130;
                r6 = *(void *volatile *)&D_01B1C15C; /* DEBT(FAKE): volatile read steers load order */
                m50.animation.object = p8fb0;
                *(void *volatile *)&m->animation.parent = &D_01B00D30;
                m50.animation.resource = r6;
                m->animation.data = r5.p;
                m50.animation.transform = p7ba0;
                m50.animation.index = 0;
                func_01B19D70(&m->animation);
            }
            {
                r6 = *(struct Oef2Hdr *volatile *)&D_01B00848; /* DEBT(FAKE): volatile read steers load order */
                r17 = &D_01B09AB0[3];
                /* DEBT(ORDER): Store the parent before the source and target addresses. */
                *(void *volatile *)&m->resource.parent = &D_01B00CF0;
                {
                    void *target = D_01B00A20;
                    void *source = p7ba0;
                    r5.i = 3;
                    m50.resource.source = source;
                    m->resource.target = target;
                    m50.resource.resource = r6;
                }
                m->resource.index = r5.i;
                m->resource.object = r17;
                func_01B19500(&m->resource);
                m50.countdown.object = r17;
                m50.countdown.frames = 0;
            }
            func_01B194C8(&m->countdown);
        }
        s7->w2C = 0;
        s7->state++;
        break;
    }
    case 62:
        if (s7->w2C >= 8) {
            Msg50 *m = &m50;
            m50.blur.position = p7360;
            m->blur.parent = &D_01B00D30;
            m->blur.transform = &D_01B00AB0;
            m->blur.object = p6e30;
            EgdBlur2_init(&m->blur);
            START_BLUR_FADE_29(m50, m, colorFade, p6e30, ego_color_scalar_fade_start);
            s7->w2C = 0;
            s7->state++;
        }
        /* fallthrough */
    case 63:
        if (s7->w2C >= 30) {
            Msg50 *m = &m50;
            initWhiteFade(p6f30);
            orderWhiteFade(&m50.color, p6f30, &p6f30->target.a);
            step = 1.0f / 30.0f;
            m50.color.transition = p6f30;
            m->color.step = step;
            m->color.repetitions = 1;
            EgoFlash_start_fade_and_detach(&m->color);
            s7->state++;
        }
        break;
    case 64:
        if (s7->w2C >= 58) {
            s7->state = 70;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
            EgoNdPart_free(&mA8);
            mAC = p91b0;
            func_01B19DC0(&mAC);
            mB0 = p8fb0;
            EgoNdPart_free(&mB0);
            mB4 = p8fb0;
            func_01B19DC0(&mB4);
            mB8 = p5280;
            EgoThLine_detach(&mB8);
            mBC = p5280;
            func_01B0DCA0(&mBC);
            mC0 = p52c0;
            EgoThLine_detach(&mC0);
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
            EgoThTgt_detach(&mD8);
            mDC = p51e0;
            func_01B0FB78(&mDC);
            mE0 = p5230;
            EgoThTgt_detach(&mE0);
            mE4 = p5230;
            func_01B0FB78(&mE4);
            s7->state++;
        }
        break;
    case 72:
        if (s7->w2C >= 2) {
            Msg50 *m = &m50;
            initWhiteFadeOut(p6f30);
            orderWhiteFade(&m50.color, p6f30, &p6f30->current.a);
            step = 0.1f;
            m50.color.transition = p6f30;
            m->color.step = step;
            m->color.repetitions = 1;
            EgoFlash_start_fade_and_detach(&m->color);
            s7->state++;
        }
        break;
    case 73:
        if (s7->w2C >= 90) {
            s7->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000: {
        Msg50 *call;
        r3.p = &m50;
        m50.lightFade.fade.object = p6d30;
        ((Msg50 *)r3.p)->lightFade.fade.rate = 0.1f;
        ((Msg50 *)r3.p)->lightFade.endThreshold = 1.0f;
        *(u32 *)&D_01B09DC0.state = 10000;
        /* DEBT(ORDER): Keep the message pointer live across the first shutdown signal. */
        __asm__("" : "+r"(r3.p) : "m"(D_01B09DC0.state));
        call = r3.p;
        /* DEBT(ORDER): Keep the argument move between the stores to factors[3] and factors[2]. */
        __asm__("" : "+r"(call));
        p6d30->factors[2] = 1.0f;
        p6d30->factors[1] = 1.0f;
        p6d30->factors[0] = 1.0f;
        p6d30->color[2] = 1.0f;
        p6d30->color[1] = 1.0f;
        p6d30->color[0] = 1.0f;
        p6d30->factors[3] = 1.0f;
        D_01B09BC8.state = 10000;
        D_01B09DF8.state = 10000;
        D_01B09E40.state = 10000;
        m50.lightFade.fade.mode = 0;
        EgoBgVal_start_fade_with_threshold(&call->lightFade);
        mE8 = p6ff0;
        func_01B11CC8(&mE8);
        mEC = p6ff0;
        func_01B11BC0(&mEC);
        taskToUnlink = arg->task;
        EgoListItm_unlink(&taskToUnlink);
        break;
    }
    }

    s7->w2C = (s32)((u32)s7->w2C + 1U);
    s7->w28 = (s32)((u32)s7->w28 + 1U);
}
