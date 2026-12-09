/* Summon scene controller. It selects affected actors, spawns twelve child effects,
 * applies their motions, and releases the scene after the final particle finishes. */
#include "../../color_transition.h"
#include "../../vector_ops.h"

typedef struct {
    u8 pad[0x54];
    int actor;
    u8 rest[0x18];
    int motionMode;
    u8 tail[0x2c];
} Actor;
typedef struct {
    u8 node[0x20];
    Actor actors[8];
    int count;
} Group;
typedef struct {
    u8 node[0x20];
    float value[4];
} VectorNode;
typedef struct {
    u8 node[0x20];
    int angle[3];
    u8 rest[4];
} Rotation;
typedef struct {
    u8 pad[0x30];
    float color[4];
    u8 rest[0x20];
    float ambient[4];
} Light;
typedef struct {
    u8 data[1196];
    int state;
} Child;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[12];
    s32 remaining, frame;
    u8 pad30[4];
    s32 delay;
    u8 pad38[8];
    float center[4];
    Actor *selected[3];
    int count;
    u8 particle[248];
    u32 particleFlags;
    u8 pad15c[20];
    Rotation rotation;
    u8 sound[56];
    u8 actorMotionTask[40];
    u8 effect[0x1c0]; /* func_01B02720 reads the matrix at +0x180. */
} Scene;
typedef struct {
    void *node;
    Scene *scene;
} Update;
typedef union {
    struct {
        void *object, *parent, *source, *reference, *rotation, *scale, *extra;
    } node;
    struct {
        void *object, *parent;
        int actor, mode;
    } group;
    struct {
        Actor *object;
        void *parent;
        int actor;
        u8 flags;
    } actorSetup;
    struct {
        void *object, *parent;
        Actor *actor;
        Group *group;
        int intensity;
    } actorGroup;
    struct {
        Actor *object;
        int first, second;
    } motion;
    struct {
        Actor *object;
        u8 value;
    } actor;
    struct {
        void *object;
        int mode;
        float rate, threshold;
    } lighting;
    struct {
        void *object;
        float values[5];
        int mode;
    } shake;
    struct {
        void *object, *parent, *transform, *resource, *heap;
        int index;
        void *light;
    } particle;
    struct {
        void *object, *parent, *frame, *position, *resource;
        int index;
    } sound;
    struct {
        void *object;
        int delay;
    } start;
    ColorTransitionMessage color;
} Message;

extern void *D_01B00848, *D_01B0F77C;
extern int D_01B0085C, D_01B00860;
extern float D_01B00864, D_01B009A0[4];
extern u8 D_01B00868[], D_01B00980[], D_01B009B0[], D_01B009E0[], D_01B00A10[], D_01B00C38[], D_01B00C58[],
    D_01B012D0[], D_01B01300[], D_01B014A0[], D_01B015F0[], D_01B01740[], D_01B01890[], D_01B01990[],
    D_01B019C8[], D_01B01A00[], D_01B0F750[];
extern Group D_01B00DA0;
extern Actor D_01B01370;
extern Rotation D_01B01340;
extern Child D_01B0F790[16];
extern VectorNode D_01B01410, D_01B01440, D_01B01470;
extern Light D_01B00CE0;
extern ColorTransition D_01B00C80;
extern void func_01B04B00(void *);
extern void func_01B06670(void *);
extern void func_01B02970(void *, Actor *);
extern void func_002DD0B0(float *, const float *);
extern void MsGetChrBtlPos(int, float *);
extern void func_01B0A0C8(void *);
extern void func_01B0A598(void *);
extern void func_01B06600(void *);
extern void func_01B05058(void *);
extern void func_01B0CB40(void *);
extern void func_01B0CB08(void *);
extern void func_01B09410(void *);
extern void func_01B09540(void *);
extern void func_01B02CB8(Child *, float *, int, Actor **, int);
extern void func_01B0B250(void *);
extern void func_01B0D3B0(void *);
extern void func_01B05E90(void *);
extern void func_01B04DC8(void *);
extern void func_001C5E90(int, int, int);
extern void func_01B06280(void *);
extern void func_01B04FF8(void *);
extern void func_01B04128(void *);
extern void func_01B02720(void *, VectorNode *, Rotation *);
extern void func_002D02E8(void *, int, int, int);
extern void func_01B04680(void *);
extern void func_01B04888(ColorTransitionMessage *);
extern void func_01B048D8(ColorTransitionMessage *);
extern void func_01B09620(void *);
extern void func_01B04DB0(void *);
extern void func_01B0E408(void *);
extern int MsEffectGetTargetFlag(int);
extern int func_001ACEA0(void);
extern int MsGetSaveChrSummon(int);

void func_01B02F90(Update *update)
{
    Scene *s = update->scene;
    Message m;
    float pos[4] __attribute__((aligned(16))), sum[4] __attribute__((aligned(16))),
        origin[4] __attribute__((aligned(16)));
    int i, j, n;
    float reciprocal;
    void *unlink, *release;
    Actor *a;
    ColorTransition *flash = &D_01B00C80;
    switch (s->state) {
    case 0:
        m.group.object = &D_01B00DA0;
        m.group.parent = D_01B00C38;
        m.group.actor = D_01B0085C;
        m.group.mode = 16;
        func_01B04B00(&m);
        m.actorSetup.object = &D_01B01370;
        m.actorSetup.parent = D_01B00C38;
        m.actorSetup.actor = D_01B0085C;
        m.actorSetup.flags = 0;
        func_01B06670(&m.actorSetup);
        func_01B02970(s->actorMotionTask, &D_01B01370);
        s->count = 0;
        for (i = 0; i < D_01B00DA0.count; i++) {
            a = &D_01B00DA0.actors[i];
            if (a->actor != D_01B0085C)
                for (j = 0; j < D_01B00860; j++)
                    if (a->actor == D_01B00868[j]) {
                        s->selected[s->count++] = a;
                        break;
                    }
        }
        func_002DD0B0(origin, D_01B009A0);
        sum[0] = sum[1] = sum[2] = 0;
        sum[3] = 1;
        n = 0;
        for (i = 0; i < D_01B00860; i++)
            if (MsEffectGetTargetFlag(D_01B00868[i])) {
                MsGetChrBtlPos(D_01B00868[i], pos);
                OVL_VEC3_OP("vsub", pos, pos, origin);
                OVL_VEC3_OP("vadd", sum, sum, pos);
                n++;
            }
        reciprocal = 1.f / n;
        VU0_LQC2(31, 0, sum);
        VU0_LQC2(29, 0, pos);
        VU0_QMTC2(30, reciprocal);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, pos);
        OVL_VEC3_OP("vadd", s->center, origin, pos);
        s->center[3] = 1;
        s->center[1] = D_01B00864;
        m.node.object = &D_01B01440;
        m.node.parent = D_01B00C38;
        func_01B0A0C8(&m);
        func_002DD0B0(D_01B01440.value, s->center);
        D_01B01440.value[1] -= 0.2f;
        m.node.object = &s->rotation;
        m.node.parent = D_01B00C38;
        func_01B0A598(&m);
        m.node.object = &D_01B01370;
        m.node.parent = s->rotation.angle;
        func_01B06600(&m);
        m.node.object = D_01B01300;
        m.node.parent = D_01B00C58;
        func_01B05058(&m);
        m.sound.object = D_01B01A00;
        m.sound.parent = D_01B00C38;
        m.sound.frame = D_01B00A10;
        m.sound.position = D_01B00980;
        m.sound.resource = D_01B00848;
        m.sound.index = 2;
        func_01B0CB40(&m);
        m.start.object = D_01B01A00;
        m.start.delay = 0;
        func_01B0CB08(&m);
        m.node.object = &D_01B00CE0;
        m.node.parent = D_01B00C58;
        func_01B09410(&m);
        D_01B00CE0.color[0] = 0.5f;
        D_01B00CE0.color[1] = D_01B00CE0.color[2] = 0.35f;
        D_01B00CE0.color[3] = 1;
        for (i = 0; i < 4; i++)
            D_01B00CE0.ambient[i] = 1;
        m.lighting.object = &D_01B00CE0;
        m.lighting.mode = 0;
        m.lighting.rate = 0.03f;
        func_01B09540(&m);
        goto advance;
    case 1:
        if (s->frame >= 20) {
            m.sound.object = D_01B01990;
            m.sound.parent = D_01B00C38;
            m.sound.frame = D_01B00A10;
            m.sound.position = &D_01B01440;
            m.sound.resource = D_01B00848;
            m.sound.index = 0;
            func_01B0CB40(&m);
            m.start.object = D_01B01990;
            m.start.delay = 0;
            func_01B0CB08(&m);
            s->state = 10;
        }
        break;
    case 10:
        for (i = 15; i >= 0; i--)
            D_01B0F790[i].state = 20000;
        s->remaining = 12;
        s->delay = 0;
        s->state++;
        break;
    case 11: {
        s32 previous = s->delay;
        s->delay = (s32)((u32)previous - 1);
        if (previous > 0)
            break;
    }
        for (i = 0; i < 16; i++)
            if (D_01B0F790[i].state == 20000)
                break;
        if (i == 16)
            break;
        func_01B02CB8(&D_01B0F790[i], s->center, s->rotation.angle[1], s->selected, s->count);
        s->remaining = (s32)((u32)s->remaining - 1);
        if (s->remaining == 0)
            s->state = 20;
        else
            s->delay = func_001ACEA0() % 5 + 5;
        break;
    case 20:
        m.node.object = &D_01B01340;
        m.node.parent = D_01B00C38;
        func_01B0A598(&m);
        D_01B01340.angle[0] = 0;
        D_01B01340.angle[1] = (s32)((u32)s->rotation.angle[1] - 0x4000);
        D_01B01340.angle[2] = 1820;
        m.node.object = D_01B01740;
        m.node.parent = D_01B00C38;
        m.node.source = D_01B00A10;
        m.node.reference = &D_01B01440;
        m.node.rotation = &D_01B01340;
        m.node.scale = D_01B009B0;
        func_01B0B250(&m);
        m.node.object = &D_01B01410;
        m.node.parent = D_01B00C38;
        func_01B0A0C8(&m);
        D_01B01410.value[0] = D_01B01410.value[1] = D_01B01410.value[2] = 1;
        D_01B01410.value[3] = 1.25f;
        m.node.object = D_01B014A0;
        m.node.parent = D_01B00C38;
        m.node.source = D_01B01740;
        m.node.reference = D_01B00980;
        m.node.rotation = D_01B009E0;
        m.node.scale = &D_01B01410;
        func_01B0B250(&m);
        m.particle.object = D_01B01890;
        m.particle.parent = D_01B00C58;
        m.particle.transform = D_01B014A0;
        m.particle.resource = D_01B0F77C;
        m.particle.heap = D_01B0F750;
        m.particle.index = 0;
        func_01B0D3B0(&m);
        goto advance;
    case 21:
        s->state = 22;
    /* fall through */
    case 22:
        if (s->frame < 40)
            break;
        for (i = 0; i < D_01B00DA0.count; i++) {
            m.actor.object = &D_01B00DA0.actors[i];
            m.actor.value = 255;
            func_01B05E90(&m);
        }
        m.actor.object = &D_01B01370;
        m.actor.value = 255;
        func_01B05E90(&m);
        m.actorGroup.object = D_01B012D0;
        m.actorGroup.parent = D_01B00C58;
        m.actorGroup.actor = &D_01B01370;
        m.actorGroup.group = &D_01B00DA0;
        m.actorGroup.intensity = 255;
        func_01B04DC8(&m.actorGroup);
        for (i = 0; i < s->count; i++) {
            a = s->selected[i];
            func_001C5E90(D_01B0085C, a->actor, 2);
            if (MsGetSaveChrSummon(a->actor)) {
                m.motion.object = a;
                m.motion.first = 24;
                m.motion.second = 25;
                func_01B06280(&m);
                a->motionMode = 4;
            } else {
                m.motion.object = a;
                m.motion.first = 72;
                m.motion.second = 73;
                func_01B06280(&m);
                a->motionMode = 5;
            }
        }
        m.shake.object = D_01B01300;
        m.shake.values[0] = 2;
        m.shake.values[1] = 10;
        m.shake.values[2] = 5;
        m.shake.values[3] = 20;
        m.shake.values[4] = 28;
        m.shake.mode = 1;
        func_01B04FF8(&m);
        m.node.object = &D_01B01470;
        m.node.parent = D_01B00C38;
        func_01B0A0C8(&m);
        for (i = 0; i < 4; i++)
            D_01B01470.value[i] = 1;
        m.node.object = D_01B015F0;
        m.node.parent = D_01B00C38;
        m.node.source = D_01B00A10;
        m.node.reference = &D_01B01440;
        m.node.rotation = &s->rotation;
        m.node.scale = &D_01B01470;
        func_01B0B250(&m);
        m.particle.object = s->particle;
        m.particle.parent = D_01B00C58;
        m.particle.transform = D_01B015F0;
        m.particle.resource = D_01B0F77C;
        m.particle.heap = D_01B0F750;
        m.particle.index = 1;
        m.particle.light = &D_01B00CE0;
        func_01B04128(&m);
        func_01B02720(s->effect, &D_01B01440, &s->rotation);
        m.sound.object = D_01B019C8;
        m.sound.parent = D_01B00C38;
        m.sound.frame = D_01B015F0;
        m.sound.position = D_01B00980;
        m.sound.resource = D_01B00848;
        m.sound.index = 1;
        func_01B0CB40(&m);
        m.start.object = D_01B019C8;
        m.start.delay = 0;
        func_01B0CB08(&m);
        m.sound.object = s->sound;
        m.sound.parent = D_01B00C38;
        m.sound.frame = D_01B015F0;
        m.sound.position = D_01B00980;
        m.sound.resource = D_01B00848;
        m.sound.index = 3;
        func_01B0CB40(&m);
        m.start.object = s->sound;
        m.start.delay = 0;
        func_01B0CB08(&m);
        func_002D02E8(D_01B00848, 17, 18, 2);
        m.node.object = flash;
        m.node.parent = D_01B00C58;
        func_01B04680(&m);
        flash->current.r = flash->current.g = flash->current.b = 0;
        flash->current.a = 128;
        flash->target.r = 140;
        flash->target.g = 120;
        flash->target.b = 165;
        flash->target.a = 128;
        m.color.transition = flash;
        m.color.step = 0.125f;
        m.color.repetitions = 1;
        func_01B04888(&m.color);
        goto advance;
    case 23:
        if (s->frame >= 7) {
            flash->target.r = 130;
            flash->target.g = 125;
            flash->target.b = 110;
            flash->target.a = 212;
            m.color.transition = flash;
            m.color.step = 1.f / 30;
            m.color.repetitions = 1;
            func_01B04888(&m.color);
            s->state++;
        }
    /* State 23 immediately checks the next threshold with the same frame. */
    case 24:
        if (s->frame >= 36) {
            flash->target.r = 180;
            flash->target.g = 120;
            flash->target.b = 64;
            flash->target.a = 0;
            m.color.transition = flash;
            m.color.step = 1.f / 62;
            m.color.repetitions = 1;
            func_01B048D8(&m.color);
            s->state++;
        }
        break;
    case 25:
        if (s->frame >= 40) {
            D_01B00CE0.color[0] = D_01B00CE0.color[1] = D_01B00CE0.color[2] = 1;
            m.lighting.object = &D_01B00CE0;
            m.lighting.mode = 0;
            m.lighting.rate = .02f;
            m.lighting.threshold = 1;
            func_01B09620(&m);
            s->state = 10000;
        }
        break;
    case 10000:
        if (!(s->particleFlags & 4))
            break;
        unlink = D_01B012D0;
        func_01B04DB0(&unlink);
    advance:
        s->frame = 0;
        s->state++;
        break;
    case 10001:
        if (s->frame >= 3) {
            release = update->node;
            func_01B0E408(&release);
        }
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
