/* Sequence the target effects, hide excluded battle actors, and restore them before release. */
#include "color_transition.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"
#include "p7_overlay.h"

void sceVu0CopyVector(void *dst, void *src);

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0x10];
    s32 frame;
    u16 hidden[32], hiddenCount;
} Controller_09150_1e68;
typedef struct {
    void *node;
    Controller_09150_1e68 *controller;
} Update_09150_1e68;
typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target_09150_1e68;
typedef struct {
    Target_09150_1e68 targets[8];
    u8 pad500[0x20];
    int count;
} TargetGroup_09150_1e68;
typedef struct {
    u8 pad[0x20];
    float value[4];
} VectorNode_09150_1e68;
typedef struct {
    u8 pad[0x30];
    float offset[3];
} PositionNode_09150_1e68;
typedef struct {
    u8 pad[0x20];
    float currentColor[4], targetColor[4];
    u8 gap[0x20];
    float targetAmbient[4];
} Fade_09150_1e68;
typedef struct {
    u8 pad[0x2c];
    u32 flags;
    u8 pad30[8];
} Emitter_09150_1e68;

extern struct Oef2Hdr *D_01B00708;
extern int D_01B0070C;
extern int D_01B00710, D_01B00714;
extern void *D_01B0DBFC;
extern u8 D_01B00720[], D_01B00830[], D_01B00890[], D_01B00AE8[], D_01B00B08[], D_01B0DBD0[];
extern float D_01B00850[4];
extern Emitter_09150_1e68 D_01B00B28[4];
extern TargetGroup_09150_1e68 D_01B00C10;
extern ColorTransition D_01B01150;
extern Fade_09150_1e68 D_01B011B0;
extern PositionNode_09150_1e68 D_01B01270;
extern VectorNode_09150_1e68 D_01B012B0[2];
extern ComponentTransformNode D_01B008C0, D_01B01310;
extern AnimationNode D_01B01460[3];
extern void EgoTgts_init(void *), func_01B07E78(void *), func_01B0AFC0(void *), func_01B0AF88(void *),
    func_01B071C0(void *), EgoFlash_init(void *), func_01B0B830(void *), EgoBgVal_start_fade(void *),
    func_01B08348(void *), func_01B096D0(void *), EgoFlash_start_fade_and_detach(void *), EgoBgVal_start_fade_with_threshold(void *),
    EgoListItm_unlink(void *);
extern s8 MsEffectGetTargetFlag(u8 id);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL3(name) static __inline__ void call_##name(void *a, void *b, void *c) { void *m[3]; m[0] = a; m[1] = b; m[2] = c; name(m); }
DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(func_01B07E78)
DEF_CALL2(func_01B071C0)
DEF_CALL2(EgoFlash_init)
DEF_CALL3(func_01B08348)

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
    EgoTgts_init(&m);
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
    func_01B0AFC0(m);
}

static __inline__ void play_sound(void *sound, int delay)
{
    Word m[2];
    m[0].p = sound;
    m[1].i = delay;
    func_01B0AF88(m);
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
    func_01B0B830(m);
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
    func_01B096D0(m);
}

static __inline__ void fade_light(Fade_09150_1e68 *fade, int mode, float rate)
{
    Word m[4];
    m[0].p = fade;
    m[1].i = mode;
    m[2].f = rate;
    EgoBgVal_start_fade(m);
}

static __inline__ void restore_light(Fade_09150_1e68 *fade, int mode, float rate, float threshold)
{
    Word m[4];
    m[0].p = fade;
    m[1].i = mode;
    m[2].f = rate;
    m[3].f = threshold;
    EgoBgVal_start_fade_with_threshold(m);
}

static __inline__ void start_color(ColorTransition *transition, float step, int repetitions)
{
    Word m[3];
    m[0].p = transition;
    m[1].f = step;
    m[2].i = repetitions;
    EgoFlash_start_fade_and_detach(m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    sceVu0CopyVector(origin, D_01B00850);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00714; i++) {
        if (MsEffectGetTargetFlag(D_01B00720[i])) {
            MsGetChrBtlPos(D_01B00720[i], pos);
            OVL_VEC3_SUB(pos, pos, origin);
            OVL_VEC3_ADD(sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, pos);
    dst[3] = 1.0f;
}

static inline void hide_bystander(Controller_09150_1e68 *s, TargetGroup_09150_1e68 *group, u8 *list)
{
    int j;
    Target_09150_1e68 *targets = group->targets;

    for (j = 0; j < group->count; j++) {
        if (targets[j].actor == *list) {
            return;
        }
    }
    MsSetChrTransparent(*list, 0.0f, 15);
    s->hidden[s->hiddenCount] = *list;
    s->hiddenCount++;
}

void ultima_scene_task(Update_09150_1e68 *u)
{
    Controller_09150_1e68 *s = u->controller;
    int i;
again:
    switch (s->state) {
    case 0:
        start_group(&D_01B00C10, D_01B00AE8, D_01B0070C, 0, 1);
        call_func_01B07E78(&D_01B012B0[0], D_01B00AE8);
        calc_center(D_01B012B0[0].value);
        start_sound(&D_01B00B28[0], D_01B00AE8, &D_01B008C0, &D_01B012B0[0], D_01B00708, 0);
        D_01B00B28[0].flags |= 6;
        play_sound(&D_01B00B28[0], 0);
        call_func_01B071C0(&D_01B011B0, D_01B00B08);
        D_01B011B0.currentColor[0] = D_01B011B0.currentColor[1] = D_01B011B0.currentColor[2] = D_01B011B0.currentColor[3] = D_01B011B0.targetColor[0] = D_01B011B0.targetColor[1] = D_01B011B0.targetColor[2] = D_01B011B0.targetColor[3] = 1;
        call_EgoFlash_init(&D_01B01150, D_01B00B08);
        s->state = 10;
        /* fall through */
    case 10:
        s->state = 40;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 40:
        start_particles(&D_01B01460[0], D_01B00B08, &D_01B008C0, D_01B0DBFC, D_01B0DBD0, 2);
        s->frame = 0;
        s->state++;
        break;
    case 41:
        if (s->frame < 10)
            break;
        D_01B011B0.targetColor[0] = D_01B011B0.targetColor[1] = D_01B011B0.targetColor[2] = D_01B011B0.targetAmbient[0] = D_01B011B0.targetAmbient[1] = D_01B011B0.targetAmbient[2] = D_01B011B0.targetAmbient[3] = 0;
        fade_light(&D_01B011B0, 0, 0.05f);
        {
            TargetGroup_09150_1e68 *group = &D_01B00C10;
            int listCount;
            u8 *list;
            int k;
            s->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            for (k = 0; k < listCount; k++, list++) {
                hide_bystander(s, group, list);
            }
        }
        s->frame = 0;
        s->state++;
        break;
    case 42:
        if (s->frame < 40)
            break;
        {
            int k;
            for (k = 0; k < s->hiddenCount; k++)
                MsSetChrVisible(s->hidden[k], 0);
        }
        s->state = 20;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 20: {
        VectorNode_09150_1e68 *scale = &D_01B012B0[1];
        PositionNode_09150_1e68 *position = &D_01B01270;
        ComponentTransformNode *transform = &D_01B01310;
        AnimationNode *particles = &D_01B01460[1];
        call_func_01B08348(&D_01B01270, D_01B00AE8, &D_01B012B0[0]);
        D_01B01270.offset[0] = 0;
        D_01B01270.offset[1] = -10;
        D_01B01270.offset[2] = 0;
        call_func_01B07E78(scale, D_01B00AE8);
        scale->value[2] = scale->value[1] = scale->value[0] = 1;
        scale->value[3] = 0.56f;
        start_transform(transform, D_01B00AE8, &D_01B008C0, &D_01B01270, D_01B00890, scale);
        start_particles(particles, D_01B00B08, &D_01B01310, D_01B0DBFC, D_01B0DBD0, 1);
        start_sound(&D_01B00B28[1], D_01B00AE8, &D_01B01310, D_01B00830, D_01B00708, 2);
        play_sound(&D_01B00B28[1], 0);
        s->frame = 0;
        s->state++;
        break;
    }
    case 21:
        if (s->frame >= 122) {
            s->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 30:
        start_sound(&D_01B00B28[2], D_01B00AE8, &D_01B01310, D_01B00830, D_01B00708, 1);
        play_sound(&D_01B00B28[2], 0);
        start_sound(&D_01B00B28[3], D_01B00AE8, &D_01B01310, D_01B00830, D_01B00708, 3);
        play_sound(&D_01B00B28[3], 0);
        start_particles(&D_01B01460[2], D_01B00B08, &D_01B01310, D_01B0DBFC, D_01B0DBD0, 0);
        D_01B01150.current.r = D_01B01150.current.g = D_01B01150.current.b = 255;
        D_01B01150.current.a = 128;
        D_01B01150.target.r = D_01B01150.target.g = D_01B01150.target.b = 0;
        D_01B01150.target.a = 128;
        start_color(&D_01B01150, 0.05f, 1);
        s->frame = 0;
        s->state++;
        break;
    case 31:
        if (s->frame >= 90) {
            MsSetDamage(D_01B00710, -5, 0);
            s->state = 50;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
            MsSetChrTransparent(s->hidden[i], 1.0f, 15);
        }
        s->frame = 0;
        s->state++;
        break;
    case 52:
        if (s->frame < 15)
            break;
        D_01B011B0.targetColor[0] = D_01B011B0.targetColor[1] = D_01B011B0.targetColor[2] =
            D_01B011B0.targetAmbient[0] = D_01B011B0.targetAmbient[1] = D_01B011B0.targetAmbient[2] =
                D_01B011B0.targetAmbient[3] = 1;
        restore_light(&D_01B011B0, 0, 0.05f, 1);
        s->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        call_EgoListItm_unlink(u->node);
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
