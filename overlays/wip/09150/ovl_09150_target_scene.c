/* Sequence the target effects, hide excluded battle actors, and restore them before release. */
#include "../../color_transition.h"
#include "../../effect_resource_nodes.h"
#include "../../vector_ops.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0x10];
    s32 frame;
    u16 hidden[32], hiddenCount;
} Controller;
typedef struct {
    void *node;
    Controller *controller;
} Update;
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
    u8 pad[0x30];
    float offset[3];
} PositionNode;
typedef struct {
    u8 pad[0x20];
    float currentColor[4], targetColor[4];
    u8 gap[0x20];
    float targetAmbient[4];
} Fade;
typedef struct {
    u8 pad[0x2c];
    u32 flags;
} Emitter;
typedef struct {
    void *object, *parent, *source;
} NodeSetup;
typedef struct {
    Emitter *object;
    void *parent;
    ComponentTransformNode *frame;
    void *position;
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
extern int D_01B0070C;
extern int D_01B00710, D_01B00714;
extern void *D_01B0DBFC;
extern u8 D_01B00720[], D_01B00830[], D_01B00890[], D_01B00AE8[], D_01B00B08[], D_01B0DBD0[];
extern float D_01B00850[4];
extern Emitter D_01B00B28, D_01B00B60, D_01B00B98, D_01B00BD0;
extern TargetGroup D_01B00C10;
extern ColorTransition D_01B01150;
extern Fade D_01B011B0;
extern PositionNode D_01B01270;
extern VectorNode D_01B012B0, D_01B012E0;
extern ComponentTransformNode D_01B008C0, D_01B01310;
extern AnimationNode D_01B01460, D_01B01560, D_01B01660;
extern void func_01B02E70(TargetSetup *), func_01B07E78(NodeSetup *), func_01B0AFC0(SoundSetup *),
    func_01B0AF88(SoundStart *), func_01B071C0(NodeSetup *), func_01B02B40(NodeSetup *),
    func_01B0B830(AnimationNodeInit *), func_01B072F0(LightFadeMessage *), func_01B08348(NodeSetup *),
    func_01B096D0(ComponentTransformInit *), func_01B02D98(ColorTransitionMessage *),
    func_01B073D0(LightFadeMessage *), func_01B0C888(void *);
extern void func_002DD0B0(float *, const float *), MsGetChrBtlPos(int, float *),
    MsSetChrTransparent(int, int, float), MsSetChrVisible(int, int), func_001C5E90(int, int, int);
extern int MsEffectGetTargetFlag(int);
extern u8 *MsGetBattleList(int, int *);

void func_01B01E68(Update *u)
{
    Controller *s = u->controller;
    Message msg;
    float pos[4] __attribute__((aligned(16))), sum[4] __attribute__((aligned(16))),
        origin[4] __attribute__((aligned(16)));
    int i, j, n, accepted;
    float scale;
    u8 *actors;
    void *release;
again:
    switch (s->state) {
    case 0:
        msg.group.object = &D_01B00C10;
        msg.group.parent = D_01B00AE8;
        msg.group.targetSelector = D_01B0070C;
        msg.group.context = 0;
        msg.group.flags = 1;
        func_01B02E70(&msg.group);
        msg.node.object = &D_01B012B0;
        msg.node.parent = D_01B00AE8;
        func_01B07E78(&msg.node);
        func_002DD0B0(origin, D_01B00850);
        sum[0] = 0;
        sum[1] = 0;
        sum[2] = 0;
        sum[3] = 1;
        accepted = 0;
        for (i = 0; i < D_01B00714; ++i) {
            if (MsEffectGetTargetFlag(D_01B00720[i])) {
                MsGetChrBtlPos(D_01B00720[i], pos);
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
        OVL_VEC3_OP("vadd", D_01B012B0.value, origin, pos);
        D_01B012B0.value[3] = 1;
        msg.sound.object = &D_01B00B28;
        msg.sound.parent = D_01B00AE8;
        msg.sound.frame = &D_01B008C0;
        msg.sound.position = &D_01B012B0;
        msg.sound.resource = D_01B00708;
        msg.sound.index = 0;
        func_01B0AFC0(&msg.sound);
        D_01B00B28.flags |= 6;
        msg.start.object = &D_01B00B28;
        msg.start.delay = 0;
        func_01B0AF88(&msg.start);
        msg.node.object = &D_01B011B0;
        msg.node.parent = D_01B00B08;
        func_01B071C0(&msg.node);
        D_01B011B0.currentColor[0] = 1;
        D_01B011B0.targetColor[3] = 1;
        D_01B011B0.targetColor[2] = 1;
        D_01B011B0.targetColor[1] = 1;
        D_01B011B0.targetColor[0] = 1;
        D_01B011B0.currentColor[3] = 1;
        D_01B011B0.currentColor[2] = 1;
        D_01B011B0.currentColor[1] = 1;
        msg.node.object = &D_01B01150;
        msg.node.parent = D_01B00B08;
        func_01B02B40(&msg.node);
        s->state = 10;
        /* fall through */
    case 10:
        s->state = 40;
        goto again;
    case 40:
        msg.particle.object = &D_01B01460;
        msg.particle.parent = D_01B00B08;
        msg.particle.transform = &D_01B008C0;
        msg.particle.resource = D_01B0DBFC;
        msg.particle.data = D_01B0DBD0;
        msg.particle.index = 2;
        func_01B0B830(&msg.particle);
        s->frame = 0;
        s->state++;
        break;
    case 41:
        if (s->frame < 10)
            break;
        D_01B011B0.targetAmbient[3] = D_01B011B0.targetAmbient[2] = D_01B011B0.targetAmbient[1] =
            D_01B011B0.targetAmbient[0] = 0;
        D_01B011B0.targetColor[2] = D_01B011B0.targetColor[1] = D_01B011B0.targetColor[0] = 0;
        msg.fade.object = &D_01B011B0;
        msg.fade.mode = 0;
        msg.fade.rate = 0.05f;
        func_01B072F0(&msg.fade);
        s->hiddenCount = 0;
        actors = MsGetBattleList(16, &n);
        for (i = 0; i < n; ++i) {
            for (j = 0; j < D_01B00C10.count; ++j) {
                if (D_01B00C10.entries[j].actor == actors[i])
                    goto nextActor;
            }
            MsSetChrTransparent(actors[i], 15, 0);
            s->hidden[s->hiddenCount++] = actors[i];
        nextActor:;
        }
        s->frame = 0;
        s->state++;
        break;
    case 42:
        if (s->frame < 40)
            break;
        for (i = 0; i < s->hiddenCount; i++)
            MsSetChrVisible(s->hidden[i], 0);
        s->state = 20;
        goto again;
    case 20:
        msg.node.object = &D_01B01270;
        msg.node.parent = D_01B00AE8;
        msg.node.source = &D_01B012B0;
        func_01B08348(&msg.node);
        D_01B01270.offset[0] = 0;
        D_01B01270.offset[1] = -10;
        D_01B01270.offset[2] = 0;
        msg.node.object = &D_01B012E0;
        msg.node.parent = D_01B00AE8;
        func_01B07E78(&msg.node);
        D_01B012E0.value[0] = D_01B012E0.value[1] = D_01B012E0.value[2] = 1;
        D_01B012E0.value[3] = 0.56f;
        msg.transform.object = &D_01B01310;
        msg.transform.parent = D_01B00AE8;
        msg.transform.componentData = &D_01B008C0;
        msg.transform.position = &D_01B01270;
        msg.transform.rotation = D_01B00890;
        msg.transform.scale = &D_01B012E0;
        func_01B096D0(&msg.transform);
        msg.particle.object = &D_01B01560;
        msg.particle.parent = D_01B00B08;
        msg.particle.transform = &D_01B01310;
        msg.particle.resource = D_01B0DBFC;
        msg.particle.data = D_01B0DBD0;
        msg.particle.index = 1;
        func_01B0B830(&msg.particle);
        msg.sound.object = &D_01B00B60;
        msg.sound.parent = D_01B00AE8;
        msg.sound.frame = &D_01B01310;
        msg.sound.position = D_01B00830;
        msg.sound.resource = D_01B00708;
        msg.sound.index = 2;
        func_01B0AFC0(&msg.sound);
        msg.start.object = &D_01B00B60;
        msg.start.delay = 0;
        func_01B0AF88(&msg.start);
        s->frame = 0;
        s->state++;
        break;
    case 21:
        if (s->frame >= 122) {
            s->state = 30;
            goto again;
        }
        break;
    case 30:
        msg.sound.object = &D_01B00B98;
        msg.sound.parent = D_01B00AE8;
        msg.sound.frame = &D_01B01310;
        msg.sound.position = D_01B00830;
        msg.sound.resource = D_01B00708;
        msg.sound.index = 1;
        func_01B0AFC0(&msg.sound);
        msg.start.object = &D_01B00B98;
        msg.start.delay = 0;
        func_01B0AF88(&msg.start);
        msg.sound.object = &D_01B00BD0;
        msg.sound.parent = D_01B00AE8;
        msg.sound.frame = &D_01B01310;
        msg.sound.position = D_01B00830;
        msg.sound.resource = D_01B00708;
        msg.sound.index = 3;
        func_01B0AFC0(&msg.sound);
        msg.start.object = &D_01B00BD0;
        msg.start.delay = 0;
        func_01B0AF88(&msg.start);
        msg.particle.object = &D_01B01660;
        msg.particle.parent = D_01B00B08;
        msg.particle.transform = &D_01B01310;
        msg.particle.resource = D_01B0DBFC;
        msg.particle.data = D_01B0DBD0;
        msg.particle.index = 0;
        func_01B0B830(&msg.particle);
        D_01B01150.current.r = D_01B01150.current.g = D_01B01150.current.b = 255;
        D_01B01150.current.a = 128;
        D_01B01150.target.r = D_01B01150.target.g = D_01B01150.target.b = 0;
        D_01B01150.target.a = 128;
        msg.color.transition = &D_01B01150;
        msg.color.step = 0.05f;
        msg.color.repetitions = 1;
        func_01B02D98(&msg.color);
        s->frame = 0;
        s->state++;
        break;
    case 31:
        if (s->frame >= 90) {
            func_001C5E90(D_01B00710, -5, 0);
            s->state = 50;
            goto again;
        }
        break;
    case 50:
        s->frame = 0;
        s->state = 51;
        break;
    case 51:
        if (s->frame < 15)
            break;
        for (i = 0; i < s->hiddenCount; i++) {
            MsSetChrVisible(s->hidden[i], 1);
            MsSetChrTransparent(s->hidden[i], 15, 1);
        }
        s->frame = 0;
        s->state++;
        break;
    case 52:
        if (s->frame < 15)
            break;
        D_01B011B0.targetAmbient[3] = D_01B011B0.targetAmbient[2] = D_01B011B0.targetAmbient[1] =
            D_01B011B0.targetAmbient[0] = 1;
        D_01B011B0.targetColor[2] = D_01B011B0.targetColor[1] = D_01B011B0.targetColor[0] = 1;
        msg.fade.object = &D_01B011B0;
        msg.fade.mode = 0;
        msg.fade.rate = 0.05f;
        msg.fade.threshold = 1;
        func_01B073D0(&msg.fade);
        s->state = 10000;
        goto again;
    case 10000:
        release = u->node;
        func_01B0C888(&release);
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
