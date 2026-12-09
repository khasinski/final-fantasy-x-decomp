#include "../../color_transition.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"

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

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
} Obj6E50;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Fog6D50;

typedef struct {
    u8 pad00[0x20];
    float vec20[4];
} Node30;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30[4];
    void *target;
} Obj7150;

typedef struct {
    u8 pad00[0x150];
    struct Chr *chr;
    s32 w154;
} Obj6BF0;

typedef struct {
    u8 pad00[0x54];
    s32 w54;
    struct Chr *chr;
} Obj70B0;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    ParticleNode *particle;
    u8 pad34[4];
    s32 w38;
    u8 pad3C[4];
} ParticleTracker;

typedef struct LinkedEffectNode {
    u8 pad00[0x40];
    void *source;
    struct LinkedEffectNode *link;
    u8 pad48[8];
} LinkedEffectNode;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B00908;
extern u8 D_01B00918;
extern u8 D_01B00A30[];
extern u8 D_01B00A60[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern ParticleNode D_01B00D40;
struct Pool;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290[2];
extern Table5450 D_01B05450;
extern Obj6BF0 D_01B06BF0;
extern Fog6D50 D_01B06D50;
extern u8 D_01B06E10[];
extern Obj6E50 D_01B06E50;
extern ColorTransition D_01B06F50;
extern u8 D_01B07010[];
extern Obj70B0 D_01B070B0;
extern Obj7150 D_01B07150;
extern u8 D_01B071A0[];
extern Node30 D_01B07290[9];
extern u8 D_01B07770[];
extern ComponentTransformNode D_01B077D0[6];
extern AnimationNode D_01B08CD0[6];
extern ResourceNode D_01B09B40[3];
extern s32 D_01B09C00;
extern u8 D_01B09C20[];
extern s32 D_01B09C38;
extern s32 D_01B09C80;
extern u8 D_01B1B400[];
extern void *D_01B1B42C;

extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001AF358(void);
extern int func_001B6790(int, float *);
extern int MsSetChrPos(u8, float *);
extern int func_001C5E90(s32, s32, s32);
extern void MsEffectEndMotion(s32, s32);
extern u8 MsGetSummonerNum(u8);
extern void func_00282060(struct Pool *, u8, u8);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A910(void *, void *, void *, void *, void *, void *);
typedef struct {
    ParticleTracker *node;
    void *parent;
    ParticleNode *particle;
} ParticleTrackerInit;

extern void func_01B0CD80(ParticleTrackerInit *);
extern void func_01B0CE00(void *);
extern void func_01B0CF28(void *);
extern void func_01B0EAC8(ParticleNodeInit *);
extern void func_01B0EB88(void *);
extern void func_01B0ED70(void *);
typedef struct {
    LinkedEffectNode *node;
    void *parent;
    void *source;
    LinkedEffectNode *link;
} LinkedEffectInit;

extern void func_01B0EDD8(LinkedEffectInit *);
extern void func_01B0EE48(void *);
extern void func_01B0EF98(void *);
extern void func_01B0F020(void *);
extern void func_01B0F0A8(void *);
extern void func_01B0F678(void *);
extern void func_01B0F6E0(void *);
extern void func_01B0F768(void *);
extern void func_01B0F9B0(ColorTransitionMessage *);
typedef struct {
    Obj70B0 *object;
    s32 bone;
    float *position;
} BonePositionMessage;

extern void func_01B108E8(BonePositionMessage *);
typedef struct {
    void *object;
    void *parent;
    s32 character;
    u8 flags;
} CharacterInit;

extern void func_01B10DF0(CharacterInit *);
extern void func_01B10E90(void *);
extern void func_01B10F98(void *);
extern void func_01B13DA0(void *);
typedef struct {
    Node30 *node;
    void *parent;
} ScaleNodeInit;

extern void func_01B14848(ScaleNodeInit *);
typedef struct {
    Obj7150 *node;
    void *parent;
    void *target;
} PositionNodeInit;

extern void func_01B14D18(PositionNodeInit *);

extern void func_01B16068(ComponentTransformInit *);
extern void func_01B160B8(void *);
typedef struct {
    ComponentTransformNode *node;
    u8 changed; /* Written by the callback before it visits the transform components. */
    u8 value;
} NodeValueMessage;

extern void func_01B160F0(NodeValueMessage *);
extern void func_01B16160(void *);
extern void func_01B17920(TransformNodeInit *);
extern void func_01B18798(void *);
extern void func_01B187D0(ResourceNodeInit *);
extern void func_01B19040(AnimationNodeInit *);
extern void func_01B19090(void *);
extern void func_01B19198(void *);
extern void func_01B1A098(void *);

typedef union {
    ParticleTrackerInit trackerInit;
    LinkedEffectInit linkedInit;
    PositionNodeInit positionInit;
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
    CharacterInit character;
    BonePositionMessage bonePosition;
    NodeValueMessage nodeValue;
    ColorTransitionMessage color;
    struct {
        void *p0;
        s32 w4;
        float f8;
        float fC;
    } d8;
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
    Node30 *p7290 = &D_01B07290[0];
    Node30 *p73e0 = p7290 + 7;
    Table5450 *p5450 = &D_01B05450;
    ColorTransition *p6f50 = &D_01B06F50;
    Obj6BF0 *p6bf0 = &D_01B06BF0;
    Fog6D50 *p6d50 = &D_01B06D50;
    Obj6E50 *p6e50 = &D_01B06E50;
    Obj70B0 *p70b0 = &D_01B070B0;
    Obj7150 *p7150 = &D_01B07150;
    ParticleTracker *p5290 = &D_01B05290[0];
    Node30 *p72c0 = p7290 + 1;
    Node30 *p72f0 = p7290 + 2;
    Node30 *p7320 = p7290 + 3;
    Node30 *p7380 = p7290 + 5;
    Node30 *p73b0 = p7290 + 6;
    Node30 *p7410 = p7290 + 8;
    ComponentTransformNode *p7bc0 = &D_01B077D0[3];
    ComponentTransformNode *p7d10 = &D_01B077D0[4];
    struct Pool *p0d80 = &D_01B00D80;
    struct Pool *p1fe0 = &D_01B01FE0;
    ParticleNode *p5130 = &D_01B05130;
    ParticleNode *p5190 = &D_01B05190;
    LinkedEffectNode *p51f0 = &D_01B051F0[0];
    LinkedEffectNode *p5240 = &D_01B051F0[1];
    ParticleTracker *p52d0 = &D_01B05290[1];
    u8 *p6e10 = D_01B06E10;
    u8 *p7010 = D_01B07010;
    u8 *p71a0 = D_01B071A0;
    u8 *p7770 = D_01B07770;
    ComponentTransformNode *p77d0 = &D_01B077D0[0];
    ComponentTransformNode *p7a70 = &D_01B077D0[2];
    ComponentTransformNode *p7e60 = &D_01B077D0[5];
    AnimationNode *p8cd0 = &D_01B08CD0[0];
    AnimationNode *p8ed0 = &D_01B08CD0[2];
    AnimationNode *p8fd0 = &D_01B08CD0[3];
    AnimationNode *p90d0 = &D_01B08CD0[4];
    AnimationNode *p91d0 = &D_01B08CD0[5];
    ObjB4A0 *s4 = arg->obj;

retry:
    switch (s4->state) {
        case 0:
            if (MsGetSummonerNum(D_01B00908) == 0xFF) {
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m->character.character = 1;
                m50.character.object = p7010;
                m50.character.flags = 0;
                func_01B10DF0(&m->character);
            } else {
                s32 v = MsGetSummonerNum(D_01B00908);
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m50.character.character = v;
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
            m->nodeInit.parent = D_01B00D20;
            m->nodeInit.scale = D_01B00A60;
            m50.nodeInit.object = p6bf0;
            m50.nodeInit.rotation = p7770;
            func_01B17920(&m->nodeInit);
            p6bf0->chr = p70b0->chr;
            p6bf0->w154 = 114;
            m->positionInit.parent = D_01B00D20;
            m50.positionInit.node = p7150;
            m50.positionInit.target = p6bf0;
            func_01B14D18(&m->positionInit);
            m->linkedInit.parent = D_01B00D00;
            p7150->f30[0] = -0.25f;
            p7150->f30[1] = 4.0f;
            p7150->f30[2] = -0.1f;
            m50.linkedInit.node = p51f0;
            m50.linkedInit.source = p6e10;
            m50.linkedInit.link = 0;
            func_01B0EDD8(&m->linkedInit);
            m->linkedInit.parent = D_01B00D00;
            m50.linkedInit.node = p5240;
            m50.linkedInit.source = p71a0;
            m50.linkedInit.link = p51f0;
            func_01B0EDD8(&m->linkedInit);
            func_00282060(p0d80, 1, 96);
            func_00282060(p1fe0, 4, 64);
            m50.particle.p4C = p5240;
            m50.particle.node = p5130;
            m->particle.parent = &D_01B00D40;
            m50.particle.p44 = p7150;
            m50.particle.pool = p0d80;
            m50.particle.p40 = D_01B00860;
            m50.particle.p48 = p6bf0;
            func_01B0EAC8(&m->particle);
            m->particle.parent = &D_01B00D40;
            m50.particle.node = p5190;
            m50.particle.p4C = p5240;
            m50.particle.p44 = p7150;
            m50.particle.pool = p1fe0;
            m50.particle.p40 = D_01B008B0;
            m50.particle.p48 = p6bf0;
            func_01B0EAC8(&m->particle);
            m->trackerInit.parent = &D_01B00D40;
            m50.trackerInit.node = p5290;
            m50.trackerInit.particle = p5130;
            func_01B0CD80(&m->trackerInit);
            m->trackerInit.parent = &D_01B00D40;
            m50.trackerInit.node = p52d0;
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
            m->transform.componentData = D_01B00AC0;
            p7290->vec20[0] = 1.0f;
            p7290->vec20[1] = 1.0f;
            p7290->vec20[2] = 1.0f;
            p7290->vec20[3] = 0.08000000566244125f;
            m->transform.position = p7150;
            m->transform.rotation = p7770;
            m->transform.scale = p7290;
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
            p73e0->vec20[0] = 1.0f;
            p73e0->vec20[1] = 1.0f;
            p73e0->vec20[2] = 1.0f;
            p73e0->vec20[3] = 0.05f;
            m50.scaleInit.node = p73b0;
            func_01B14848(&m->scaleInit);
            m50.bonePosition.object = p70b0;
            m50.bonePosition.bone = D_01B00850[1];
            m50.bonePosition.position = p73b0->vec20;
            func_01B108E8(&m->bonePosition);
            transform->object = p7d10;
            transform->parent = D_01B00D00;
            transform->componentData = D_01B00AC0;
            {
                Node30 *t = &D_01B07290[6];
                t->vec20[3] = 1.0f;
                transform->position = t;
            }
            transform->rotation = p7770;
            transform->scale = p73e0;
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
            m50.bonePosition.position = p7380->vec20;
            m50.bonePosition.object = p70b0;
            func_01B108E8(&m->bonePosition);
            transform->object = p7bc0;
            transform->parent = D_01B00D00;
            transform->componentData = D_01B00AC0;
            {
                Node30 *t = &D_01B07290[5];
                t->vec20[3] = 1.0f;
                transform->position = t;
            }
            transform->rotation = p7770;
            transform->scale = p73e0;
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
            m->transform.componentData = D_01B00AC0;
            p72c0->vec20[0] = 1.0f;
            p72c0->vec20[1] = 1.0f;
            p72c0->vec20[2] = 1.0f;
            p72c0->vec20[3] = 0.03f;
            m50.transform.position = p7150;
            m50.transform.rotation = p7770;
            m50.transform.scale = p72c0;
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
            m50.p.p0 = p6f50;
            m->p.p4 = &D_01B00D40;
            func_01B0F768(m);
            p6f50->current.r = 255.0f;
            p6f50->current.g = 255.0f;
            p6f50->current.b = 255.0f;
            p6f50->current.a = 128.0f;
            p6f50->target.r = 255.0f;
            p6f50->target.g = 255.0f;
            p6f50->target.b = 255.0f;
            p6f50->target.a = 0.0f;
            m50.scaleInit.node = p72f0;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            func_002DD0B0(p72f0->vec20, p7150->f20);
            m50.scaleInit.node = p7320;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m50.transform.object = p7a70;
            m->transform.parent = D_01B00D00;
            m->transform.componentData = D_01B00AC0;
            p7320->vec20[0] = 1.0f;
            p7320->vec20[1] = 1.0f;
            p7320->vec20[2] = 1.0f;
            p7320->vec20[3] = 0.048f;
            m50.transform.position = p7150;
            m50.transform.rotation = p7770;
            m50.transform.scale = p7320;
            func_01B16068(&m->transform);
            {
                AnimationNodeInit *message = &m50.animation;
                m50.animation.object = p8ed0;
                message->parent = &D_01B00D40;
                m50.animation.transform = p7a70;
                m50.animation.resource = D_01B1B42C;
                message->data = D_01B1B400;
                message->index = 10;
                func_01B19040(message);
            }
            D_01B09C38 = 10;
            p73e0->vec20[0] = 1.0f;
            p73e0->vec20[1] = 1.0f;
            p73e0->vec20[2] = 1.0f;
            p73e0->vec20[3] = 0.4f;
            p7bc0->position = &D_01B07150;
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
            m50.scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m->transform.object = p7e60;
            m->transform.componentData = D_01B00AC0;
            p7410->vec20[0] = 1.0f;
            p7410->vec20[1] = 1.0f;
            p7410->vec20[2] = 1.0f;
            p7410->vec20[3] = 0.12f;
            m50.transform.parent = D_01B00D00;
            m->transform.position = p6e10;
            m->transform.rotation = p7770;
            m->transform.scale = p7410;
            func_01B16068(&m->transform);
            m50.nodeValue.node = p7e60;
            m50.nodeValue.value = 0xFF;
            func_01B160F0(&m->nodeValue);
            {
                AnimationNodeInit *message = &m50.animation;
                m50.animation.object = p91d0;
                m50.animation.parent = &D_01B00D40;
                m50.animation.transform = p7e60;
                m50.animation.resource = D_01B1B42C;
                message->data = D_01B1B400;
                message->index = 3;
                func_01B19040(message);
            }
            D_01B09C00 = 50;
            /* DEBT(ORDER): Keep the scene phase store ahead of resetting this controller's frame counter. */
            __asm__("" : : : "memory");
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
            {
            Msg50 *m = &m50;
            p7290->vec20[0] = 1.0f;
            p7290->vec20[1] = 1.0f;
            p7290->vec20[2] = 1.0f;
            p7290->vec20[3] = 0.0385f;
            m50.animation.object = p8cd0;
            m50.animation.parent = &D_01B00D40;
            m50.animation.transform = p77d0;
            m50.animation.resource = D_01B1B42C;
            m50.animation.data = D_01B1B400;
            m50.animation.index = 4;
            func_01B19040(&m50.animation);
            m50.resource.object = &D_01B09B40[0];
            m50.resource.parent = D_01B00D00;
            m50.resource.source = D_01B00AC0;
            m50.resource.target = p7150;
            m50.resource.resource = D_01B00848;
            m50.resource.index = 2;
            func_01B187D0(&m50.resource);
            m50.p.p0 = &D_01B09B40[0];
            m50.p.p4 = 0;
            func_01B18798(m);
            s4->stateFrames = 0;
            s4->state++;
            }
            break;
        }
        case 52: {
            if (p7320->vec20[3] > 0.03f) {
                p7320->vec20[3] -= 0.001f;
            }
            if (s4->stateFrames >= 67) {
                D_01B09C00 = 60;
                D_01B09C38 = 30;
                p73e0->vec20[0] = 1.0f;
                p73e0->vec20[1] = 1.0f;
                p73e0->vec20[2] = 1.0f;
                p73e0->vec20[3] = 0.044999998062849045f;
                p7d10->position = p5290;
                D_01B09C80 = 400;
                m70 = p90d0;
                func_01B19090(&m70);
                {
                Msg50 *m = &m50;
                {
                    AnimationNodeInit *message = &m50.animation;
                    message->object = p90d0;
                    message->parent = &D_01B00D40;
                    message->transform = p7d10;
                    message->resource = D_01B1B42C;
                    message->data = D_01B1B400;
                    message->index = 6;
                    func_01B19040(message);
                }
                m->resource.object = &D_01B09B40[2];
                m->resource.parent = D_01B00D00;
                m->resource.source = D_01B00AC0;
                m->resource.target = p5290;
                m->resource.resource = D_01B00848;
                m->resource.index = 5;
                func_01B187D0(&m->resource);
                m->p.p0 = &D_01B09B40[2];
                m->p.p4 = 0;
                func_01B18798(m);
                }
                s4->state++;
            }
            break;
        }
        case 53:
            if (p5290->w38 & 1) {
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
            p73e0->vec20[0] = 1.0f;
            p73e0->vec20[1] = 1.0f;
            p73e0->vec20[2] = 1.0f;
            p73e0->vec20[3] = 0.28f;
            func_002DD0B0(p7380->vec20, p5290->f20);
            p7bc0->position = p7380;
            m84 = p8fd0;
            func_01B19090(&m84);
            {
            Msg50 *m = &m50;
            {
                AnimationNodeInit *message = &m50.animation;
                message->object = p8fd0;
                m50.animation.parent = &D_01B00D40;
                message->transform = p7bc0;
                message->resource = D_01B1B42C;
                message->data = D_01B1B400;
                message->index = 0;
                func_01B19040(message);
            }
            m50.resource.parent = D_01B00D00;
            m->resource.source = p7bc0;
            m->resource.target = D_01B00A30;
            m->resource.resource = D_01B00848;
            m->resource.index = 3;
            m->resource.object = &D_01B09B40[1];
            func_01B187D0(&m->resource);
            m->p.p0 = &D_01B09B40[1];
            m50.p.p4 = 0;
            func_01B18798(m);
            }
            s4->stateFrames = 0;
            s4->state++;
            break;
        }
        case 62:
            if (s4->stateFrames >= 8) {
                Msg50 *m = &m50;
                m50.p.p8 = p7380;
                m->p.p4 = &D_01B00D40;
                m->p.pC = D_01B00AC0;
                m50.p.p0 = p6e50;
                func_01B0F020(m);
                {
                Obj6E50 *q = p6e50;
                q->f20 = 64.0f;
                q->f24 = 64.0f;
                q->f28 = 64.0f;
                q->f2C = 0.0f;
                q->f30 = 128.0f;
                q->f34 = 128.0f;
                q->f38 = 128.0f;
                q->f3C = 64.0f;
                q->f60 = 1.0f;
                q->f64 = 0.9f;
                m50.d8.p0 = q;
                }
                m50.d8.w4 = 0;
                m->d8.f8 = 1.0f / 29.0f;
                m->d8.fC = 1.0f / 29.0f;
                func_01B0F6E0(m);
                s4->stateFrames = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->stateFrames >= 30) {
                Msg50 *m = &m50;
                p6f50->target.r = 255.0f;
                p6f50->target.a = 128.0f;
                p6f50->current.b = 255.0f;
                p6f50->current.g = 255.0f;
                p6f50->current.r = 255.0f;
                p6f50->current.a = 0.0f;
                p6f50->target.b = 255.0f;
                p6f50->target.g = 255.0f;
                m50.color.transition = p6f50;
                m->color.step = 1.0f / 30.0f;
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
            MsEffectEndMotion(p70b0->w54, 0);
            D_01B09C80 = 700;
            /* DEBT(ORDER): Publish phase 700 before advancing the local controller state and counter. */
            __asm__("" : : : "memory");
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
                p6f50->target.r = 255.0f;
                p6f50->current.a = 128.0f;
                p6f50->current.b = 255.0f;
                p6f50->current.g = 255.0f;
                p6f50->current.r = 255.0f;
                p6f50->target.b = 255.0f;
                p6f50->target.g = 255.0f;
                p6f50->target.a = 0.0f;
                m50.color.transition = p6f50;
                m->color.step = 0.1f;
                m->color.repetitions = 1;
                func_01B0F9B0(&m->color);
                func_001C5E90(D_01B00908, -5, 0);
                p6d50->f6C = 1.0f;
                p6d50->f68 = 1.0f;
                p6d50->f64 = 1.0f;
                p6d50->f60 = 1.0f;
                p6d50->f38 = 1.0f;
                p6d50->f34 = 1.0f;
                p6d50->f30 = 1.0f;
                m50.d8.p0 = p6d50;
                m->d8.f8 = 0.02f;
                m->d8.fC = 1.0f;
                m50.d8.w4 = 0;
                func_01B13DA0(m);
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
            D_01B09C00 = 10000;
            D_01B09C80 = 10000;
            D_01B09C38 = 10000;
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
