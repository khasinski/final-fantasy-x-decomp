/* Spawn one child per damage hit at the target center, then restore the other battle actors. */
#include "color_transition.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"

typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target;
typedef struct {
    Target targets[8];
    u8 pad500[0x20];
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
    u8 pad[0x2c];
    u32 flags;
    u8 pad30[8];
} Emitter;
/* Constructor 030F0 starts one hit's particle, transform and sound; update 02F78 releases them and
 * writes state 255 when the slot is reusable. */
typedef struct {
    u8 body[0x2dc];
    int state;
    u8 tail[0x40];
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

extern struct Oef2Hdr *D_01B00708;
extern int D_01B00720, D_01B00724, D_01B00728;
extern void *D_01B0EA8C;
extern u8 D_01B00730[], D_01B008A0[], D_01B00AF8[], D_01B00B18[], D_01B0EA60[];
extern float D_01B00860[4];
extern VectorNode D_01B00840;
extern Emitter D_01B011A0[2];
extern TargetGroup D_01B00C00;
extern ColorTransition D_01B01210;
extern Fade D_01B00B40;
extern VectorNode D_01B01140[2];
extern ComponentTransformNode D_01B008D0, D_01B01270;
extern AnimationNode D_01B013C0[2];
extern void func_01B043D0(void *), func_01B093D8(void *), func_01B0BE50(void *), func_01B0BE18(void *),
    func_01B08720(void *), func_01B040A0(void *), func_01B0C6C0(void *), func_01B08850(void *),
    func_01B0A560(void *), func_01B042A8(void *), func_01B08930(void *),
    func_01B0D718(void *), func_01B04368(void *), func_01B04118(void *);
extern void func_002DD0B0(float *, const float *), MsGetChrBtlPos(int id, float *v);
extern int MsSetChrTransparent(int id, float f, int b), MsSetChrVisible(int a, int b);
extern int MsGetDamageInfo(int, int, int *, int *, int *), MsEffectCheckMotion(int v);
extern void MsEffectEndMotion(int id, int value), func_001CDD38(int);
extern float func_001ACED8(void);
extern void func_01B030F0(DamageEffect *, TargetGroup *, float *, int, float);
extern s8 MsEffectGetTargetFlag(u8 id);
extern u8 *MsGetBattleList(int, int *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
DEF_CALL1(func_01B0D718)
DEF_CALL1(func_01B04368)
DEF_CALL1(func_01B04118)
DEF_CALL2(func_01B093D8)
DEF_CALL2(func_01B08720)
DEF_CALL2(func_01B040A0)

typedef union {
    void *p;
    int i;
    float f;
} Word;

static __inline__ void start_group(void *group, void *parent, int selector, void *context, u8 flags)
{
    struct {
        void *group, *parent;
        int selector;
        void *context;
        u8 flags;
    } m;
    m.group = group;
    m.parent = parent;
    m.selector = selector;
    m.context = context;
    m.flags = flags;
    func_01B043D0(&m);
}

static __inline__ void start_sound(void *sound, void *parent, void *frame, void *position, void *resource, int index)
{
    Word m[6];
    m[0].p = sound;
    m[1].p = parent;
    m[2].p = frame;
    m[3].p = position;
    m[4].p = resource;
    m[5].i = index;
    func_01B0BE50(m);
}

static __inline__ void play_sound(void *sound, int delay)
{
    Word m[2];
    m[0].p = sound;
    m[1].i = delay;
    func_01B0BE18(m);
}

static __inline__ void start_particles(void *node, void *parent, void *transform, void *resource, void *data, int index)
{
    Word m[6];
    m[0].p = node;
    m[1].p = parent;
    m[2].p = transform;
    m[3].p = resource;
    m[4].p = data;
    m[5].i = index;
    func_01B0C6C0(m);
}

static __inline__ void start_transform(void *node, void *parent, void *data, void *position, void *rotation, void *scale)
{
    void *m[6];
    m[0] = node;
    m[1] = parent;
    m[2] = data;
    m[3] = position;
    m[4] = rotation;
    m[5] = scale;
    func_01B0A560(m);
}

static __inline__ void fade_light(Fade *fade, int mode, float rate)
{
    Word m[4];
    m[0].p = fade;
    m[1].i = mode;
    m[2].f = rate;
    func_01B08850(m);
}

static __inline__ void restore_light(Fade *fade, int mode, float rate, float threshold)
{
    Word m[4];
    m[0].p = fade;
    m[1].i = mode;
    m[2].f = rate;
    m[3].f = threshold;
    func_01B08930(m);
}

static __inline__ void start_color(ColorTransition *transition, float step, int repetitions)
{
    Word m[3];
    m[0].p = transition;
    m[1].f = step;
    m[2].i = repetitions;
    func_01B042A8(m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    func_002DD0B0(origin, D_01B00860);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00728; i++) {
        if (MsEffectGetTargetFlag(D_01B00730[i])) {
            MsGetChrBtlPos(D_01B00730[i], pos);
            OVL_VEC3_OP("vsub", pos, pos, origin);
            OVL_VEC3_OP("vadd", sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_OP("vadd", dst, origin, pos);
    dst[3] = 1.0f;
}

void func_01B03370(Update *u)
{
    Controller *s = u->controller;
    TargetGroup *targets = &D_01B00C00;
    int i, j;
again:
    switch (s->state) {
    case 0:
        start_group(targets, D_01B00AF8, D_01B00720, 0, 1);
        call_func_01B093D8(&D_01B01140[0], D_01B00AF8);
        calc_center(D_01B01140[0].value);
        D_01B01140[0].value[1] -= 10.0f;
        start_sound(&D_01B011A0[0], D_01B00AF8, &D_01B008D0, &D_01B01140[0], D_01B00708, 0);
        D_01B011A0[0].flags |= 6;
        play_sound(&D_01B011A0[0], 0);
        call_func_01B08720(&D_01B00B40, D_01B00B18);
        D_01B00B40.currentColor[0] = D_01B00B40.currentColor[1] = D_01B00B40.currentColor[2] = D_01B00B40.currentColor[3] = D_01B00B40.targetColor[0] = D_01B00B40.targetColor[1] = D_01B00B40.targetColor[2] = D_01B00B40.targetColor[3] = 1;
        call_func_01B040A0(&D_01B01210, D_01B00B18);
        s->state = 70;
        /* fall through */
    case 70:
        start_particles(&D_01B013C0[0], D_01B00B18, &D_01B008D0, D_01B0EA8C, D_01B0EA60, 2);
        s->frame = 0;
        s->state++;
        break;
    case 71:
        if (s->frame < 10)
            break;
        D_01B00B40.targetColor[0] = D_01B00B40.targetColor[1] = D_01B00B40.targetColor[2] = D_01B00B40.targetAmbient[0] = D_01B00B40.targetAmbient[1] = D_01B00B40.targetAmbient[2] = D_01B00B40.targetAmbient[3] = 0;
        fade_light(&D_01B00B40, 0, 0.05f);
        {
            int listCount;
            u8 *list;
            Target *entries;
            int k;
            s->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            entries = targets->targets;
            for (k = 0; k < listCount; k++, list++) {
                for (j = 0; j < targets->count; j++)
                    if (entries[j].actor == *list)
                        goto nextActor;
                MsSetChrTransparent(*list, 0.0f, 15);
                s->hidden[s->hiddenCount] = *list;
                s->hiddenCount++;
            nextActor:;
            }
        }
        s->frame = 0;
        s->state++;
        break;
    case 72:
        if (s->frame < 40)
            break;
        {
            int k;
            for (k = 0; k < s->hiddenCount; k++)
                MsSetChrVisible(s->hidden[k], 0);
        }
        s->state = 80;
        goto again;
    case 80: {
        VectorNode *scale = &D_01B01140[1];
        ComponentTransformNode *transform = &D_01B01270;
        AnimationNode *particles = &D_01B013C0[1];
        call_func_01B093D8(scale, D_01B00AF8);
        scale->value[2] = scale->value[1] = scale->value[0] = 1;
        scale->value[3] = 0.56f;
        start_transform(transform, D_01B00AF8, &D_01B008D0, &D_01B01140[0], D_01B008A0, scale);
        start_particles(particles, D_01B00B18, &D_01B01270, D_01B0EA8C, D_01B0EA60, 1);
        start_sound(&D_01B011A0[1], D_01B00AF8, &D_01B01270, &D_01B00840, D_01B00708, 1);
        play_sound(&D_01B011A0[1], 0);
        s->frame = 0;
        s->state++;
        break;
    }
    case 81:
        if (s->frame >= 122) {
            s->state = 10;
            goto again;
        }
        break;
    case 10: {
        /* MsGetDamageInfo writes all three summaries here; only its hit count is used. */
        int unused;
        int k;
        s->remaining = MsGetDamageInfo(D_01B00724, targets->targets[0].actor, &unused, &unused, &unused);
        for (k = 5; k >= 0; k--)
            s->effects[k].state = 255;
        s->emitted = 0;
        s->delay = 0;
        s->state++;
    }
        /* fall through */
    case 11:
        if (s->delay-- > 0)
            break;
        /* State 10 clears six slots. The spawn sequence cycles through the first five. */
        j = s->remaining % 5;
        if (s->effects[j].state != 255)
            break;
        D_01B01210.current.r = D_01B01210.current.g = D_01B01210.current.b = 255;
        D_01B01210.current.a = 128;
        D_01B01210.target.r = D_01B01210.target.g = D_01B01210.target.b = 0;
        D_01B01210.target.a = 128;
        start_color(&D_01B01210, 0.05f, 1);
        {
            DamageEffect *effect = &s->effects[j];
            float *center = D_01B01140[0].value;
            float scale = (func_001ACED8() - 0.99f) * 0.4f + 0.8f;
            func_01B030F0(effect, targets, center, s->emitted == 0, scale);
        }
        s->remaining--;
        s->emitted++;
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
            MsSetChrTransparent(s->hidden[i], 1.0f, 15);
        }
        s->frame = 0;
        s->state++;
        break;
    case 63:
        if (s->frame < 15)
            break;
        D_01B00B40.targetColor[0] = D_01B00B40.targetColor[1] = D_01B00B40.targetColor[2] = D_01B00B40.targetAmbient[0] = D_01B00B40.targetAmbient[1] = D_01B00B40.targetAmbient[2] = D_01B00B40.targetAmbient[3] = 1;
        restore_light(&D_01B00B40, 0, 0.05f, 1);
        call_func_01B04368(&D_01B01210);
        call_func_01B04118(&D_01B01210);
        s->state = 10000;
        goto again;
    case 10000:
        call_func_01B0D718(u->node);
        break;
    }
    s->frame++;
}
