/* Summon scene controller. It selects affected actors, spawns twelve child effects,
 * applies their motions, and releases the scene after the final particle finishes. */
#include "../../color_transition.h"
#include "../../vector_ops.h"
#include "../../effect_resource_nodes.h"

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
/* The scene uses the light-modulated variant constructed by 01B04128 and
 * updated by 01B04280. Its transform and flags are at +0x60 and +0xF8. */
typedef struct {
    u8 pad00[0x60];
    ComponentTransformNode *transform;
    void *manager;
    u8 pad68[0x90];
    u32 flags;
    s32 delay;
    void *effectState;
    void *parameter;
    Light *modulator;
} LitParticle;

typedef struct {
    LitParticle *object;
    void *parent;
    ComponentTransformNode *transform;
    void *resource;
    void *data;
    s32 index;
    Light *modulator;
} LitParticleInit;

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
    LitParticle particle;
    u8 pad16c[4];
    Rotation rotation;
    ResourceNode sound;
    u8 actorMotionTask[40];
    u8 effect[0x1c0]; /* func_01B02720 reads the matrix at +0x180. */
} Scene;
typedef struct {
    void *node;
    Scene *scene;
} Update;
typedef union {
    struct {
        void *object, *parent;
    } node;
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
    AnimationNodeInit particle;
    LitParticleInit litParticle;
    ResourceNodeInit sound;
    ComponentTransformInit transform;
    struct {
        void *object;
        int delay;
    } start;
    ColorTransitionMessage color;
} Message;

extern struct Oef2Hdr *D_01B00848;
extern void *D_01B0F77C;
extern int D_01B0085C, D_01B00860;
extern float D_01B00864, D_01B009A0[4];
extern u8 D_01B00868[], D_01B00980[], D_01B009B0[], D_01B009E0[], D_01B00A10[], D_01B00C38[], D_01B00C58[],
    D_01B012D0[], D_01B01300[], D_01B0F750[];
extern ComponentTransformNode D_01B014A0, D_01B015F0, D_01B01740;
extern AnimationNode D_01B01890;
extern ResourceNode D_01B01990, D_01B019C8, D_01B01A00;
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
extern void func_01B0CB40(ResourceNodeInit *);
extern void func_01B0CB08(void *);
extern void func_01B09410(void *);
extern void func_01B09540(void *);
extern void func_01B02CB8(Child *, float *, int, Actor **, int);
extern void func_01B0B250(ComponentTransformInit *);
extern void func_01B0D3B0(AnimationNodeInit *);
extern void func_01B05E90(void *);
extern void func_01B04DC8(void *);
extern void func_001C5E90(int, int, int);
extern void func_01B06280(void *);
extern void func_01B04FF8(void *);
extern void func_01B04128(LitParticleInit *);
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
    /* State 0 computes the target center in three aligned vectors. Later
     * constructor messages reuse this storage after the center is saved. */
    union {
        struct {
            union {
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
            } init;
            float pos[4] __attribute__((aligned(16)));
            float sum[4] __attribute__((aligned(16)));
            float origin[4] __attribute__((aligned(16)));
        } center;
        Message command;
    } work;
    int i, j, n;
    float reciprocal;
    void *unlink, *release;
    Actor *a;
    ColorTransition *flash = &D_01B00C80;
    switch (s->state) {
    case 0:
        work.center.init.group.object = &D_01B00DA0;
        work.center.init.group.parent = D_01B00C38;
        work.center.init.group.actor = D_01B0085C;
        work.center.init.group.mode = 16;
        func_01B04B00(&work.center.init.group);
        work.center.init.actorSetup.object = &D_01B01370;
        work.center.init.actorSetup.parent = D_01B00C38;
        work.center.init.actorSetup.actor = D_01B0085C;
        work.center.init.actorSetup.flags = 0;
        func_01B06670(&work.center.init.actorSetup);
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
        func_002DD0B0(work.center.origin, D_01B009A0);
        work.center.sum[0] = work.center.sum[1] = work.center.sum[2] = 0;
        work.center.sum[3] = 1;
        n = 0;
        for (i = 0; i < D_01B00860; i++)
            if (MsEffectGetTargetFlag(D_01B00868[i])) {
                MsGetChrBtlPos(D_01B00868[i], work.center.pos);
                OVL_VEC3_OP("vsub", work.center.pos, work.center.pos, work.center.origin);
                OVL_VEC3_OP("vadd", work.center.sum, work.center.sum, work.center.pos);
                n++;
            }
        reciprocal = 1.f / n;
        VU0_LQC2(31, 0, work.center.sum);
        VU0_LQC2(29, 0, work.center.pos);
        VU0_QMTC2(30, reciprocal);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, work.center.pos);
        OVL_VEC3_OP("vadd", s->center, work.center.origin, work.center.pos);
        s->center[3] = 1;
        s->center[1] = D_01B00864;
        work.command.node.object = &D_01B01440;
        work.command.node.parent = D_01B00C38;
        func_01B0A0C8(&work.command);
        func_002DD0B0(D_01B01440.value, s->center);
        D_01B01440.value[1] -= 0.2f;
        work.command.node.object = &s->rotation;
        work.command.node.parent = D_01B00C38;
        func_01B0A598(&work.command);
        work.command.node.object = &D_01B01370;
        work.command.node.parent = s->rotation.angle;
        func_01B06600(&work.command);
        work.command.node.object = D_01B01300;
        work.command.node.parent = D_01B00C58;
        func_01B05058(&work.command);
        work.command.sound.object = &D_01B01A00;
        work.command.sound.parent = D_01B00C38;
        work.command.sound.source = D_01B00A10;
        work.command.sound.target = D_01B00980;
        work.command.sound.resource = D_01B00848;
        work.command.sound.index = 2;
        func_01B0CB40(&work.command.sound);
        work.command.start.object = &D_01B01A00;
        work.command.start.delay = 0;
        func_01B0CB08(&work.command);
        work.command.node.object = &D_01B00CE0;
        work.command.node.parent = D_01B00C58;
        func_01B09410(&work.command);
        D_01B00CE0.color[0] = 0.5f;
        D_01B00CE0.color[1] = D_01B00CE0.color[2] = 0.35f;
        D_01B00CE0.color[3] = 1;
        for (i = 0; i < 4; i++)
            D_01B00CE0.ambient[i] = 1;
        work.command.lighting.object = &D_01B00CE0;
        work.command.lighting.mode = 0;
        work.command.lighting.rate = 0.03f;
        func_01B09540(&work.command);
        goto advance;
    case 1:
        if (s->frame >= 20) {
            work.command.sound.object = &D_01B01990;
            work.command.sound.parent = D_01B00C38;
            work.command.sound.source = D_01B00A10;
            work.command.sound.target = &D_01B01440;
            work.command.sound.resource = D_01B00848;
            work.command.sound.index = 0;
            func_01B0CB40(&work.command.sound);
            work.command.start.object = &D_01B01990;
            work.command.start.delay = 0;
            func_01B0CB08(&work.command);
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
        work.command.node.object = &D_01B01340;
        work.command.node.parent = D_01B00C38;
        func_01B0A598(&work.command);
        D_01B01340.angle[0] = 0;
        D_01B01340.angle[1] = (s32)((u32)s->rotation.angle[1] - 0x4000);
        D_01B01340.angle[2] = 1820;
        work.command.transform.object = &D_01B01740;
        work.command.transform.parent = D_01B00C38;
        work.command.transform.componentData = D_01B00A10;
        work.command.transform.position = &D_01B01440;
        work.command.transform.rotation = &D_01B01340;
        work.command.transform.scale = D_01B009B0;
        func_01B0B250(&work.command.transform);
        work.command.node.object = &D_01B01410;
        work.command.node.parent = D_01B00C38;
        func_01B0A0C8(&work.command);
        D_01B01410.value[0] = D_01B01410.value[1] = D_01B01410.value[2] = 1;
        D_01B01410.value[3] = 1.25f;
        work.command.transform.object = &D_01B014A0;
        work.command.transform.parent = D_01B00C38;
        work.command.transform.componentData = &D_01B01740;
        work.command.transform.position = D_01B00980;
        work.command.transform.rotation = D_01B009E0;
        work.command.transform.scale = &D_01B01410;
        func_01B0B250(&work.command.transform);
        work.command.particle.object = &D_01B01890;
        work.command.particle.parent = D_01B00C58;
        work.command.particle.transform = &D_01B014A0;
        work.command.particle.resource = D_01B0F77C;
        work.command.particle.data = D_01B0F750;
        work.command.particle.index = 0;
        func_01B0D3B0(&work.command.particle);
        goto advance;
    case 21:
        s->state = 22;
    /* fall through */
    case 22:
        if (s->frame < 40)
            break;
        for (i = 0; i < D_01B00DA0.count; i++) {
            work.command.actor.object = &D_01B00DA0.actors[i];
            work.command.actor.value = 255;
            func_01B05E90(&work.command);
        }
        work.command.actor.object = &D_01B01370;
        work.command.actor.value = 255;
        func_01B05E90(&work.command);
        work.command.actorGroup.object = D_01B012D0;
        work.command.actorGroup.parent = D_01B00C58;
        work.command.actorGroup.actor = &D_01B01370;
        work.command.actorGroup.group = &D_01B00DA0;
        work.command.actorGroup.intensity = 255;
        func_01B04DC8(&work.command.actorGroup);
        for (i = 0; i < s->count; i++) {
            a = s->selected[i];
            func_001C5E90(D_01B0085C, a->actor, 2);
            if (MsGetSaveChrSummon(a->actor)) {
                work.command.motion.object = a;
                work.command.motion.first = 24;
                work.command.motion.second = 25;
                func_01B06280(&work.command);
                a->motionMode = 4;
            } else {
                work.command.motion.object = a;
                work.command.motion.first = 72;
                work.command.motion.second = 73;
                func_01B06280(&work.command);
                a->motionMode = 5;
            }
        }
        work.command.shake.object = D_01B01300;
        work.command.shake.values[0] = 2;
        work.command.shake.values[1] = 10;
        work.command.shake.values[2] = 5;
        work.command.shake.values[3] = 20;
        work.command.shake.values[4] = 28;
        work.command.shake.mode = 1;
        func_01B04FF8(&work.command);
        work.command.node.object = &D_01B01470;
        work.command.node.parent = D_01B00C38;
        func_01B0A0C8(&work.command);
        for (i = 0; i < 4; i++)
            D_01B01470.value[i] = 1;
        work.command.transform.object = &D_01B015F0;
        work.command.transform.parent = D_01B00C38;
        work.command.transform.componentData = D_01B00A10;
        work.command.transform.position = &D_01B01440;
        work.command.transform.rotation = &s->rotation;
        work.command.transform.scale = &D_01B01470;
        func_01B0B250(&work.command.transform);
        work.command.litParticle.object = &s->particle;
        work.command.litParticle.parent = D_01B00C58;
        work.command.litParticle.transform = &D_01B015F0;
        work.command.litParticle.resource = D_01B0F77C;
        work.command.litParticle.data = D_01B0F750;
        work.command.litParticle.index = 1;
        work.command.litParticle.modulator = &D_01B00CE0;
        func_01B04128(&work.command.litParticle);
        func_01B02720(s->effect, &D_01B01440, &s->rotation);
        work.command.sound.object = &D_01B019C8;
        work.command.sound.parent = D_01B00C38;
        work.command.sound.source = &D_01B015F0;
        work.command.sound.target = D_01B00980;
        work.command.sound.resource = D_01B00848;
        work.command.sound.index = 1;
        func_01B0CB40(&work.command.sound);
        work.command.start.object = &D_01B019C8;
        work.command.start.delay = 0;
        func_01B0CB08(&work.command);
        work.command.sound.object = &s->sound;
        work.command.sound.parent = D_01B00C38;
        work.command.sound.source = &D_01B015F0;
        work.command.sound.target = D_01B00980;
        work.command.sound.resource = D_01B00848;
        work.command.sound.index = 3;
        func_01B0CB40(&work.command.sound);
        work.command.start.object = &s->sound;
        work.command.start.delay = 0;
        func_01B0CB08(&work.command);
        func_002D02E8(D_01B00848, 17, 18, 2);
        work.command.node.object = flash;
        work.command.node.parent = D_01B00C58;
        func_01B04680(&work.command);
        flash->current.r = flash->current.g = flash->current.b = 0;
        flash->current.a = 128;
        flash->target.r = 140;
        flash->target.g = 120;
        flash->target.b = 165;
        flash->target.a = 128;
        work.command.color.transition = flash;
        work.command.color.step = 0.125f;
        work.command.color.repetitions = 1;
        func_01B04888(&work.command.color);
        goto advance;
    case 23:
        if (s->frame >= 7) {
            flash->target.r = 130;
            flash->target.g = 125;
            flash->target.b = 110;
            flash->target.a = 212;
            work.command.color.transition = flash;
            work.command.color.step = 1.f / 30;
            work.command.color.repetitions = 1;
            func_01B04888(&work.command.color);
            s->state++;
        }
    /* State 23 immediately checks the next threshold with the same frame. */
    case 24:
        if (s->frame >= 36) {
            flash->target.r = 180;
            flash->target.g = 120;
            flash->target.b = 64;
            flash->target.a = 0;
            work.command.color.transition = flash;
            work.command.color.step = 1.f / 62;
            work.command.color.repetitions = 1;
            func_01B048D8(&work.command.color);
            s->state++;
        }
        break;
    case 25:
        if (s->frame >= 40) {
            D_01B00CE0.color[0] = D_01B00CE0.color[1] = D_01B00CE0.color[2] = 1;
            work.command.lighting.object = &D_01B00CE0;
            work.command.lighting.mode = 0;
            work.command.lighting.rate = .02f;
            work.command.lighting.threshold = 1;
            func_01B09620(&work.command);
            s->state = 10000;
        }
        break;
    case 10000:
        if (!(s->particle.flags & 4))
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
