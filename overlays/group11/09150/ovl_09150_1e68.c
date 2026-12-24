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

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id;
extern int g_caster_id, g_target_count;
extern void *g_particle_cfg;
extern u8 g_target_ids[], g_root_pos[], g_root_rot[], g_scene_root[], g_effect_root[], g_particle_heap_mgr[];
extern float g_root_pos_vec[4];
extern Emitter_09150_1e68 g_scene_ses[4];
extern TargetGroup_09150_1e68 g_target_group;
extern ColorTransition g_screen_flash;
extern Fade_09150_1e68 g_bg_light;
extern PositionNode_09150_1e68 g_target_center_raised_pos;
extern VectorNode_09150_1e68 g_scene_vecs[2];
extern ComponentTransformNode g_root_mat, g_center_part_mat;
extern AnimationNode g_scene_parts[3];
extern void EgoTgts_init(void *), EgoVec_init(void *), EgoSe_init(void *), EgoSe_start_thunk(void *),
    EgoBgVal_init(void *), EgoFlash_init(void *), EgoNdPart_init(void *), EgoBgVal_start_fade(void *),
    EgoOfsVec_init(void *), EgoStdMat_init(void *), EgoFlash_start_fade_and_detach(void *), EgoBgVal_start_fade_with_threshold(void *),
    EgoListItm_unlink(void *);
extern s8 MsEffectGetTargetFlag(u8 id);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL3(name) static __inline__ void call_##name(void *a, void *b, void *c) { void *m[3]; m[0] = a; m[1] = b; m[2] = c; name(m); }
DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(EgoVec_init)
DEF_CALL2(EgoBgVal_init)
DEF_CALL2(EgoFlash_init)
DEF_CALL3(EgoOfsVec_init)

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
    EgoSe_init(m);
}

static __inline__ void play_sound(void *sound, int delay)
{
    Word m[2];
    m[0].p = sound;
    m[1].i = delay;
    EgoSe_start_thunk(m);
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
    EgoNdPart_init(m);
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
    EgoStdMat_init(m);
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
    sceVu0CopyVector(origin, g_root_pos_vec);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < g_target_count; i++) {
        if (MsEffectGetTargetFlag(g_target_ids[i])) {
            MsGetChrBtlPos(g_target_ids[i], pos);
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
        start_group(&g_target_group, g_scene_root, g_effect_id, 0, 1);
        call_EgoVec_init(&g_scene_vecs[0], g_scene_root);
        calc_center(g_scene_vecs[0].value);
        start_sound(&g_scene_ses[0], g_scene_root, &g_root_mat, &g_scene_vecs[0], g_effect_oef2, 0);
        g_scene_ses[0].flags |= 6;
        play_sound(&g_scene_ses[0], 0);
        call_EgoBgVal_init(&g_bg_light, g_effect_root);
        g_bg_light.currentColor[0] = g_bg_light.currentColor[1] = g_bg_light.currentColor[2] = g_bg_light.currentColor[3] = g_bg_light.targetColor[0] = g_bg_light.targetColor[1] = g_bg_light.targetColor[2] = g_bg_light.targetColor[3] = 1;
        call_EgoFlash_init(&g_screen_flash, g_effect_root);
        s->state = 10;
        /* fall through */
    case 10:
        s->state = 40;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 40:
        start_particles(&g_scene_parts[0], g_effect_root, &g_root_mat, g_particle_cfg, g_particle_heap_mgr, 2);
        s->frame = 0;
        s->state++;
        break;
    case 41:
        if (s->frame < 10)
            break;
        g_bg_light.targetColor[0] = g_bg_light.targetColor[1] = g_bg_light.targetColor[2] = g_bg_light.targetAmbient[0] = g_bg_light.targetAmbient[1] = g_bg_light.targetAmbient[2] = g_bg_light.targetAmbient[3] = 0;
        fade_light(&g_bg_light, 0, 0.05f);
        {
            TargetGroup_09150_1e68 *group = &g_target_group;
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
        VectorNode_09150_1e68 *scale = &g_scene_vecs[1];
        PositionNode_09150_1e68 *position = &g_target_center_raised_pos;
        ComponentTransformNode *transform = &g_center_part_mat;
        AnimationNode *particles = &g_scene_parts[1];
        call_EgoOfsVec_init(&g_target_center_raised_pos, g_scene_root, &g_scene_vecs[0]);
        g_target_center_raised_pos.offset[0] = 0;
        g_target_center_raised_pos.offset[1] = -10;
        g_target_center_raised_pos.offset[2] = 0;
        call_EgoVec_init(scale, g_scene_root);
        scale->value[2] = scale->value[1] = scale->value[0] = 1;
        scale->value[3] = 0.56f;
        start_transform(transform, g_scene_root, &g_root_mat, &g_target_center_raised_pos, g_root_rot, scale);
        start_particles(particles, g_effect_root, &g_center_part_mat, g_particle_cfg, g_particle_heap_mgr, 1);
        start_sound(&g_scene_ses[1], g_scene_root, &g_center_part_mat, g_root_pos, g_effect_oef2, 2);
        play_sound(&g_scene_ses[1], 0);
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
        start_sound(&g_scene_ses[2], g_scene_root, &g_center_part_mat, g_root_pos, g_effect_oef2, 1);
        play_sound(&g_scene_ses[2], 0);
        start_sound(&g_scene_ses[3], g_scene_root, &g_center_part_mat, g_root_pos, g_effect_oef2, 3);
        play_sound(&g_scene_ses[3], 0);
        start_particles(&g_scene_parts[2], g_effect_root, &g_center_part_mat, g_particle_cfg, g_particle_heap_mgr, 0);
        g_screen_flash.current.r = g_screen_flash.current.g = g_screen_flash.current.b = 255;
        g_screen_flash.current.a = 128;
        g_screen_flash.target.r = g_screen_flash.target.g = g_screen_flash.target.b = 0;
        g_screen_flash.target.a = 128;
        start_color(&g_screen_flash, 0.05f, 1);
        s->frame = 0;
        s->state++;
        break;
    case 31:
        if (s->frame >= 90) {
            MsSetDamage(g_caster_id, -5, 0);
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
        g_bg_light.targetColor[0] = g_bg_light.targetColor[1] = g_bg_light.targetColor[2] =
            g_bg_light.targetAmbient[0] = g_bg_light.targetAmbient[1] = g_bg_light.targetAmbient[2] =
                g_bg_light.targetAmbient[3] = 1;
        restore_light(&g_bg_light, 0, 0.05f, 1);
        s->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        call_EgoListItm_unlink(u->node);
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
