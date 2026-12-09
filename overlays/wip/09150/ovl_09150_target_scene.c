/* Sequence the target effects, hide excluded battle actors, and restore them before release. */
#include "../../vector_ops.h"
#include "../../color_transition.h"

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
    u8 pad[0x74];
    int actor;
    u8 rest[0x28];
} Target;
typedef struct {
    Target entries[8];
    u8 pad[0x20];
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
    float from[4], to[4];
    u8 gap[0x20];
    float second[4];
} Fade;
typedef struct {
    u8 pad[0x2c];
    u32 flags;
} Emitter;
typedef union {
    struct {
        void *object, *parent, *source, *transform, *resource;
        int index;
    } create;
    struct {
        void *object, *parent, *resource;
        int unused;
        u8 enable;
    } group;
    struct {
        void *object, *parent;
        float rate, end;
    } fade;
    struct {
        void *object;
        float rate;
        int mode;
    } color;
    struct {
        void *object, *parent, *transform;
        int bank;
        void *data;
        int index;
    } particle;
    struct {
        void *object, *parent, *source, *reference, *rotation, *scale;
    } transform;
} Message;

extern void *D_01B00708, *D_01B0070C;
extern int D_01B00710, D_01B00714, D_01B0DBFC;
extern u8 D_01B00720[], D_01B00830[], D_01B00890[], D_01B008C0[], D_01B00AE8[], D_01B00B08[], D_01B0DBD0[];
extern float D_01B00850[4];
extern Emitter D_01B00B28, D_01B00B60, D_01B00B98, D_01B00BD0;
extern TargetGroup D_01B00C10;
extern ColorTransition D_01B01150;
extern Fade D_01B011B0;
extern PositionNode D_01B01270;
extern VectorNode D_01B012B0, D_01B012E0;
extern u8 D_01B01310[], D_01B01460[], D_01B01560[], D_01B01660[];
extern void func_01B02E70(void *), func_01B07E78(void *), func_01B0AFC0(void *), func_01B0AF88(void *),
    func_01B071C0(void *), func_01B02B40(void *), func_01B0B830(void *), func_01B072F0(void *),
    func_01B08348(void *), func_01B096D0(void *), func_01B02D98(void *), func_01B073D0(void *),
    func_01B0C888(void *);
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
        msg.group.resource = D_01B0070C;
        msg.group.unused = 0;
        msg.group.enable = 1;
        func_01B02E70(&msg);
        msg.create.object = &D_01B012B0;
        msg.create.parent = D_01B00AE8;
        func_01B07E78(&msg);
        func_002DD0B0(origin, D_01B00850);
        sum[0] = sum[1] = sum[2] = 0;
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
        msg.create.object = &D_01B00B28;
        msg.create.parent = D_01B00AE8;
        msg.create.source = D_01B008C0;
        msg.create.transform = &D_01B012B0;
        msg.create.resource = D_01B00708;
        msg.create.index = 0;
        func_01B0AFC0(&msg);
        D_01B00B28.flags |= 6;
        msg.create.object = &D_01B00B28;
        msg.create.parent = 0;
        func_01B0AF88(&msg);
        msg.create.object = &D_01B011B0;
        msg.create.parent = D_01B00B08;
        func_01B071C0(&msg);
        D_01B011B0.from[0] = 1;
        D_01B011B0.to[3] = 1;
        D_01B011B0.to[2] = 1;
        D_01B011B0.to[1] = 1;
        D_01B011B0.to[0] = 1;
        D_01B011B0.from[3] = 1;
        D_01B011B0.from[2] = 1;
        D_01B011B0.from[1] = 1;
        msg.create.object = &D_01B01150;
        msg.create.parent = D_01B00B08;
        func_01B02B40(&msg);
        s->state = 10;
        /* fall through */
    case 10:
        s->state = 40;
        goto again;
    case 40:
        msg.particle.object = D_01B01460;
        msg.particle.parent = D_01B00B08;
        msg.particle.transform = D_01B008C0;
        msg.particle.bank = D_01B0DBFC;
        msg.particle.data = D_01B0DBD0;
        msg.particle.index = 2;
        func_01B0B830(&msg);
        goto advance;
    case 41:
        if (s->frame < 10)
            break;
        D_01B011B0.second[3] = D_01B011B0.second[2] = D_01B011B0.second[1] = D_01B011B0.second[0] = 0;
        D_01B011B0.to[2] = D_01B011B0.to[1] = D_01B011B0.to[0] = 0;
        msg.fade.object = &D_01B011B0;
        msg.fade.parent = 0;
        msg.fade.rate = 0.05f;
        func_01B072F0(&msg);
        s->hiddenCount = 0;
        actors = MsGetBattleList(16, &n);
        for (i = 0; i < n; ++i) {
            for (j = 0; j < D_01B00C10.count; ++j)
                if (D_01B00C10.entries[j].actor == actors[i])
                    break;
            if (j >= D_01B00C10.count) {
                MsSetChrTransparent(actors[i], 15, 0);
                s->hidden[s->hiddenCount++] = actors[i];
            }
        }
        goto advance;
    case 42:
        if (s->frame < 40)
            break;
        for (i = 0; i < s->hiddenCount; i++)
            MsSetChrVisible(s->hidden[i], 0);
        s->state = 20;
        goto again;
    case 20:
        msg.create.object = &D_01B01270;
        msg.create.parent = D_01B00AE8;
        msg.create.source = &D_01B012B0;
        func_01B08348(&msg);
        D_01B01270.offset[0] = 0;
        D_01B01270.offset[1] = -10;
        D_01B01270.offset[2] = 0;
        msg.create.object = &D_01B012E0;
        msg.create.parent = D_01B00AE8;
        func_01B07E78(&msg);
        D_01B012E0.value[0] = D_01B012E0.value[1] = D_01B012E0.value[2] = 1;
        D_01B012E0.value[3] = 0.56f;
        msg.transform.object = D_01B01310;
        msg.transform.parent = D_01B00AE8;
        msg.transform.source = D_01B008C0;
        msg.transform.reference = &D_01B01270;
        msg.transform.rotation = D_01B00890;
        msg.transform.scale = &D_01B012E0;
        func_01B096D0(&msg);
        msg.particle.object = D_01B01560;
        msg.particle.parent = D_01B00B08;
        msg.particle.transform = D_01B01310;
        msg.particle.bank = D_01B0DBFC;
        msg.particle.data = D_01B0DBD0;
        msg.particle.index = 1;
        func_01B0B830(&msg);
        msg.create.object = &D_01B00B60;
        msg.create.parent = D_01B00AE8;
        msg.create.source = D_01B01310;
        msg.create.transform = D_01B00830;
        msg.create.resource = D_01B00708;
        msg.create.index = 2;
        func_01B0AFC0(&msg);
        msg.create.object = &D_01B00B60;
        msg.create.parent = 0;
        func_01B0AF88(&msg);
        goto advance;
    case 21:
        if (s->frame >= 122) {
            s->state = 30;
            goto again;
        }
        break;
    case 30:
        msg.create.object = &D_01B00B98;
        msg.create.parent = D_01B00AE8;
        msg.create.source = D_01B01310;
        msg.create.transform = D_01B00830;
        msg.create.resource = D_01B00708;
        msg.create.index = 1;
        func_01B0AFC0(&msg);
        msg.create.object = &D_01B00B98;
        msg.create.parent = 0;
        func_01B0AF88(&msg);
        msg.create.object = &D_01B00BD0;
        msg.create.parent = D_01B00AE8;
        msg.create.source = D_01B01310;
        msg.create.transform = D_01B00830;
        msg.create.resource = D_01B00708;
        msg.create.index = 3;
        func_01B0AFC0(&msg);
        msg.create.object = &D_01B00BD0;
        msg.create.parent = 0;
        func_01B0AF88(&msg);
        msg.particle.object = D_01B01660;
        msg.particle.parent = D_01B00B08;
        msg.particle.transform = D_01B01310;
        msg.particle.bank = D_01B0DBFC;
        msg.particle.data = D_01B0DBD0;
        msg.particle.index = 0;
        func_01B0B830(&msg);
        D_01B01150.current.r = D_01B01150.current.g = D_01B01150.current.b = 255;
        D_01B01150.current.a = 128;
        D_01B01150.target.r = D_01B01150.target.g = D_01B01150.target.b = 0;
        D_01B01150.target.a = 128;
        msg.color.object = &D_01B01150;
        msg.color.rate = 0.05f;
        msg.color.mode = 1;
        func_01B02D98(&msg);
    advance:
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
        goto advance;
    case 52:
        if (s->frame < 15)
            break;
        D_01B011B0.second[3] = D_01B011B0.second[2] = D_01B011B0.second[1] = D_01B011B0.second[0] = 1;
        D_01B011B0.to[2] = D_01B011B0.to[1] = D_01B011B0.to[0] = 1;
        msg.fade.object = &D_01B011B0;
        msg.fade.parent = 0;
        msg.fade.rate = 0.05f;
        msg.fade.end = 1;
        func_01B073D0(&msg);
        s->state = 10000;
        goto again;
    case 10000:
        release = u->node;
        func_01B0C888(&release);
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
