/* Spawn one child per damage event at the target center, then restore the other battle actors. */
#include "../../color_transition.h"
#include "../../effect_resource_nodes.h"
#include "../../vector_ops.h"

typedef struct {
    u8 pad00[0x54];
    int actor;
    u8 pad58[0x48];
} Target;
typedef struct {
    u8 node[0x20];
    Target entries[8];
    int count;
} TargetGroup;
typedef struct {
    u8 pad[0x20];
    float value[4];
} VectorNode;
typedef struct {
    u8 pad[0x20];
    float currentColor[4], targetColor[4];
    u8 gap[0x20];
    float targetAmbient[4];
} Fade;
typedef struct {
    u8 node[0x1c];
    ComponentTransformNode *frame;
    VectorNode *position;
    void *sound;
    int field28;
    u32 flags;
    int delay, volume;
} Emitter;
/* Constructor 030F0 starts the particle, transform and sound. Update 02F78
 * releases those children and writes state 255 when this slot is reusable. */
typedef struct {
    u8 task[0x20];
    AnimationNode particle;
    VectorNode position;
    VectorNode scale;
    ComponentTransformNode transform;
    float initialScale;
    int field2d4, frame, state;
    TargetGroup *targets;
    Emitter sound;
    u8 tail[4];
} DamageEffect;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 frame, delay, remaining, emitted;
    u8 pad2c[4];
    DamageEffect effects[6];
    u16 hidden[32], hiddenCount;
} Controller;
typedef struct {
    void *node;
    Controller *controller;
} Update;
typedef struct {
    void *object, *parent;
} NodeSetup;
typedef struct {
    Emitter *object;
    void *parent;
    ComponentTransformNode *frame;
    VectorNode *position;
    struct Oef2Hdr *resource;
    int index;
} SoundSetup;
typedef struct {
    Emitter *object;
    int delay;
} SoundStart;
typedef struct {
    TargetGroup *object;
    void *parent;
    int targetSelector;
    void *context;
    u8 flags;
} TargetSetup;
typedef struct {
    Fade *object;
    int mode;
    float rate, threshold;
} LightFadeMessage;
typedef union {
    NodeSetup node;
    SoundSetup sound;
    SoundStart start;
    TargetSetup group;
    LightFadeMessage fade;
    ColorTransitionMessage color;
    AnimationNodeInit particle;
    ComponentTransformInit transform;
} Message;

extern struct Oef2Hdr *D_01B00708;
extern int D_01B00720;
extern int D_01B00724, D_01B00728;
extern void *D_01B0EA8C;
extern VectorNode D_01B00840;
extern u8 D_01B00730[], D_01B008A0[], D_01B00AF8[], D_01B00B18[], D_01B0EA60[];
extern float D_01B00860[4];
extern Emitter D_01B011A0, D_01B011D8;
extern TargetGroup D_01B00C00;
extern ColorTransition D_01B01210;
extern Fade D_01B00B40;
extern VectorNode D_01B01140, D_01B01170;
extern ComponentTransformNode D_01B008D0, D_01B01270;
extern AnimationNode D_01B013C0, D_01B014C0;
extern void func_01B043D0(TargetSetup *), func_01B093D8(NodeSetup *), func_01B0BE50(SoundSetup *),
    func_01B0BE18(SoundStart *), func_01B08720(NodeSetup *), func_01B040A0(NodeSetup *),
    func_01B0C6C0(AnimationNodeInit *), func_01B08850(LightFadeMessage *),
    func_01B0A560(ComponentTransformInit *), func_01B042A8(ColorTransitionMessage *),
    func_01B08930(LightFadeMessage *), func_01B0D718(void **);
extern void func_002DD0B0(float *, const float *), MsGetChrBtlPos(int, float *),
    MsSetChrTransparent(int, int, float), MsSetChrVisible(int, int);
extern int MsEffectGetTargetFlag(int);
extern u8 *MsGetBattleList(int, int *);

extern int MsGetDamageInfo(int, int, int *, int *, int *);
extern float func_001ACED8(void);
extern void func_01B030F0(DamageEffect *child, TargetGroup *targets, float *center, int firstHit,
                          float scale);
extern void func_001CDD38(int);
extern int MsEffectCheckMotion(int);
extern void MsEffectEndMotion(int, int), func_01B04368(ColorTransition **), func_01B04118(ColorTransition **);
void func_01B03370(Update *u)
{
    Controller *s = u->controller;
    Message msg;
    float pos[4] __attribute__((aligned(16))), sum[4] __attribute__((aligned(16))),
        origin[4] __attribute__((aligned(16)));
    int i, j, n, accepted;
    float scale;
    u8 *actors;
    void *release;
    ColorTransition *fadeRelease, *fadeUnlink;
    /* MsGetDamageInfo writes all three summaries here; only its hit count is used. */
    int unusedDamageSummary;
    TargetGroup *targets = &D_01B00C00;
again:
    switch (s->state) {
    case 0:
        msg.group.object = targets;
        msg.group.parent = D_01B00AF8;
        msg.group.targetSelector = D_01B00720;
        msg.group.context = 0;
        msg.group.flags = 1;
        func_01B043D0(&msg.group);
        msg.node.object = &D_01B01140;
        msg.node.parent = D_01B00AF8;
        func_01B093D8(&msg.node);
        func_002DD0B0(origin, D_01B00860);
        sum[0] = 0;
        sum[1] = 0;
        sum[2] = 0;
        sum[3] = 1;
        accepted = 0;
        for (i = 0; i < D_01B00728; ++i) {
            if (MsEffectGetTargetFlag(D_01B00730[i])) {
                MsGetChrBtlPos(D_01B00730[i], pos);
                OVL_VEC3_OP("vsub", pos, pos, origin);
                OVL_VEC3_OP("vadd", sum, sum, pos);
                ++accepted;
            }
        }
        scale = 1.0f / accepted;
        VU0_LQC2(31, 0, sum);
        VU0_LQC2(29, 0, pos);
        VU0_QMTC2(30, scale);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, pos);
        OVL_VEC3_OP("vadd", D_01B01140.value, origin, pos);
        D_01B01140.value[3] = 1;
        D_01B01140.value[1] -= 10.0f;
        msg.sound.object = &D_01B011A0;
        msg.sound.parent = D_01B00AF8;
        msg.sound.frame = &D_01B008D0;
        msg.sound.position = &D_01B01140;
        msg.sound.resource = D_01B00708;
        msg.sound.index = 0;
        func_01B0BE50(&msg.sound);
        D_01B011A0.flags |= 6;
        msg.start.object = &D_01B011A0;
        msg.start.delay = 0;
        func_01B0BE18(&msg.start);
        msg.node.object = &D_01B00B40;
        msg.node.parent = D_01B00B18;
        func_01B08720(&msg.node);
        D_01B00B40.currentColor[0] = 1;
        D_01B00B40.targetColor[3] = 1;
        D_01B00B40.targetColor[2] = 1;
        D_01B00B40.targetColor[1] = 1;
        D_01B00B40.targetColor[0] = 1;
        D_01B00B40.currentColor[3] = 1;
        D_01B00B40.currentColor[2] = 1;
        D_01B00B40.currentColor[1] = 1;
        msg.node.object = &D_01B01210;
        msg.node.parent = D_01B00B18;
        func_01B040A0(&msg.node);
        s->state = 70;
        /* fall through */
    case 70:
        msg.particle.object = &D_01B013C0;
        msg.particle.parent = D_01B00B18;
        msg.particle.transform = &D_01B008D0;
        msg.particle.resource = D_01B0EA8C;
        msg.particle.data = D_01B0EA60;
        msg.particle.index = 2;
        func_01B0C6C0(&msg.particle);
        s->frame = 0;
        s->state++;
        break;
    case 71:
        if (s->frame < 10)
            break;
        D_01B00B40.targetAmbient[3] = D_01B00B40.targetAmbient[2] = D_01B00B40.targetAmbient[1] =
            D_01B00B40.targetAmbient[0] = 0;
        D_01B00B40.targetColor[2] = D_01B00B40.targetColor[1] = D_01B00B40.targetColor[0] = 0;
        msg.fade.object = &D_01B00B40;
        msg.fade.mode = 0;
        msg.fade.rate = 0.05f;
        func_01B08850(&msg.fade);
        s->hiddenCount = 0;
        actors = MsGetBattleList(16, &n);
        for (i = 0; i < n; ++i, ++actors) {
            for (j = 0; j < targets->count; ++j) {
                if (targets->entries[j].actor == *actors)
                    goto nextActor;
            }
            MsSetChrTransparent(*actors, 15, 0);
            s->hidden[s->hiddenCount++] = *actors;
        nextActor:;
        }
        s->frame = 0;
        s->state++;
        break;
    case 72:
        if (s->frame < 40)
            break;
        for (i = 0; i < s->hiddenCount; i++)
            MsSetChrVisible(s->hidden[i], 0);
        s->state = 80;
        goto again;
    case 80:
        msg.node.object = &D_01B01170;
        msg.node.parent = D_01B00AF8;
        func_01B093D8(&msg.node);
        D_01B01170.value[0] = D_01B01170.value[1] = D_01B01170.value[2] = 1;
        D_01B01170.value[3] = 0.56f;
        msg.transform.object = &D_01B01270;
        msg.transform.parent = D_01B00AF8;
        msg.transform.componentData = &D_01B008D0;
        msg.transform.position = &D_01B01140;
        msg.transform.rotation = D_01B008A0;
        msg.transform.scale = &D_01B01170;
        func_01B0A560(&msg.transform);
        msg.particle.object = &D_01B014C0;
        msg.particle.parent = D_01B00B18;
        msg.particle.transform = &D_01B01270;
        msg.particle.resource = D_01B0EA8C;
        msg.particle.data = D_01B0EA60;
        msg.particle.index = 1;
        func_01B0C6C0(&msg.particle);
        msg.sound.object = &D_01B011D8;
        msg.sound.parent = D_01B00AF8;
        msg.sound.frame = &D_01B01270;
        msg.sound.position = &D_01B00840;
        msg.sound.resource = D_01B00708;
        msg.sound.index = 1;
        func_01B0BE50(&msg.sound);
        msg.start.object = &D_01B011D8;
        msg.start.delay = 0;
        func_01B0BE18(&msg.start);
        s->frame = 0;
        s->state++;
        break;
    case 81:
        if (s->frame >= 122) {
            s->state = 10;
            goto again;
        }
        break;
    case 10:
        s->remaining = MsGetDamageInfo(D_01B00724, targets->entries[0].actor, &unusedDamageSummary,
                                       &unusedDamageSummary, &unusedDamageSummary);
        for (i = 5; i >= 0; --i)
            s->effects[i].state = 255;
        s->emitted = 0;
        s->delay = 0;
        s->state++;
        /* fall through */
    case 11: {
        s32 previousDelay = s->delay;
        s->delay = (s32)((u32)previousDelay - 1U);
        if (previousDelay > 0)
            break;
    }
        /* State 10 clears six slots. The spawn sequence cycles through the first five. */
        j = s->remaining % 5;
        if (s->effects[j].state != 255)
            break;
        D_01B01210.current.r = D_01B01210.current.g = D_01B01210.current.b = 255;
        D_01B01210.current.a = 128;
        D_01B01210.target.r = D_01B01210.target.g = D_01B01210.target.b = 0;
        D_01B01210.target.a = 128;
        msg.color.transition = &D_01B01210;
        msg.color.step = 0.05f;
        msg.color.repetitions = 1;
        func_01B042A8(&msg.color);
        scale = (func_001ACED8() - 0.99f) * 0.4f + 0.8f;
        func_01B030F0(&s->effects[j], targets, D_01B01140.value, s->emitted == 0, scale);
        s->remaining = (s32)((u32)s->remaining - 1U);
        s->emitted = (s32)((u32)s->emitted + 1U);
        if (s->remaining == 0) {
            func_001CDD38(D_01B00720);
            s->state = 60;
        } else {
            s->delay = 85;
        }
        break;
    case 60:
        s->state = 61;
        s->frame = 0;
        break;
    case 61:
        if (MsEffectCheckMotion(D_01B00724)) {
            MsEffectEndMotion(D_01B00724, 0);
            s->state++;
        }
        break;
    case 62:
        if (s->frame < 105)
            break;
        for (i = 0; i < s->hiddenCount; i++) {
            MsSetChrVisible(s->hidden[i], 1);
            MsSetChrTransparent(s->hidden[i], 15, 1);
        }
        s->frame = 0;
        s->state++;
        break;
    case 63:
        if (s->frame < 15)
            break;
        D_01B00B40.targetAmbient[3] = D_01B00B40.targetAmbient[2] = D_01B00B40.targetAmbient[1] =
            D_01B00B40.targetAmbient[0] = 1;
        D_01B00B40.targetColor[2] = D_01B00B40.targetColor[1] = D_01B00B40.targetColor[0] = 1;
        msg.fade.object = &D_01B00B40;
        msg.fade.mode = 0;
        msg.fade.rate = 0.05f;
        msg.fade.threshold = 1;
        func_01B08930(&msg.fade);
        fadeRelease = &D_01B01210;
        func_01B04368(&fadeRelease);
        fadeUnlink = &D_01B01210;
        func_01B04118(&fadeUnlink);
        s->state = 10000;
        goto again;
    case 10000:
        release = u->node;
        func_01B0D718(&release);
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
