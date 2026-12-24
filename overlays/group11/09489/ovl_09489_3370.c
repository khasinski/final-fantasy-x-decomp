/* Spawn one child per damage hit at the target center, then restore the other battle actors. */
#include "color_transition.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target_09489_3370;
typedef struct {
    Target_09489_3370 targets[8];
    u8 pad500[0x20];
    int count;
} TargetGroup_09489_3370;
typedef struct {
    u8 pad[0x20];
    float value[4];
} VectorNode_09489_3370;
typedef struct {
    u8 pad[0x20];
    float currentColor[4], targetColor[4];
    u8 gap[0x20];
    float targetAmbient[4];
} Fade_09489_3370;
typedef struct {
    u8 pad[0x2c];
    u32 flags;
    u8 pad30[8];
} Emitter_09489_3370;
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
} Controller_09489_3370;
typedef struct {
    void *node;
    Controller_09489_3370 *controller;
} Update_09489_3370;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id, g_caster_id, g_target_count;
extern void *g_particle_cfg;
extern u8 g_target_ids[], g_root_rot[], g_scene_root[], g_effect_root[], g_particle_heap_mgr[];
extern float D_01B00860[4];
extern VectorNode_09489_3370 g_root_pos;
extern Emitter_09489_3370 g_intro_ses[2];
extern TargetGroup_09489_3370 g_target_group;
extern ColorTransition g_screen_flash;
extern Fade_09489_3370 g_bg_light;
extern VectorNode_09489_3370 g_center_vecs[2];
extern ComponentTransformNode g_root_mat, g_center_part_mat;
extern AnimationNode g_intro_parts[2];
extern void EgoTgts_init(void *), EgoVec_init(void *), EgoSe_init(void *), EgoSe_start_thunk(void *),
    EgoBgVal_init(void *), EgoFlash_init(void *), EgoNdPart_init(void *), EgoBgVal_start_fade(void *),
    EgoStdMat_init(void *), EgoFlash_start_fade(void *), EgoBgVal_start_fade_with_threshold(void *),
    EgoListItm_unlink(void *), EgoNode_detach(void *), EgoFlash_free(void *);
extern int MsSetChrTransparent(int id, float f, int b), MsSetChrVisible(int a, int b);
extern int MsGetDamageInfo(int, int, int *, int *, int *), MsEffectCheckMotion(int v);
extern void MsEffectEndMotion(int id, int value), MsEffectPlayEndMotion(int);
extern void ultima_fury_blast_start(DamageEffect *, TargetGroup_09489_3370 *, float *, int, float);
extern u8 *MsGetBattleList(int, int *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
DEF_CALL1(EgoListItm_unlink)
DEF_CALL1(EgoNode_detach)
DEF_CALL1(EgoFlash_free)
DEF_CALL2(EgoVec_init)
DEF_CALL2(EgoBgVal_init)
DEF_CALL2(EgoFlash_init)

typedef union {
    void *p;
    int i;
    float f;
} Word;

#define SHARED_FN start_group
#define SHARED_S1 EgoTgts_init
#include "shared/start_group_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1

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

#define SHARED_FN start_transform
#define SHARED_S1 EgoStdMat_init
#include "shared/start_transform_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1

static __inline__ void fade_light(Fade_09489_3370 *fade, int mode, float rate)
{
    Word m[4];
    m[0].p = fade;
    m[1].i = mode;
    m[2].f = rate;
    EgoBgVal_start_fade(m);
}

static __inline__ void restore_light(Fade_09489_3370 *fade, int mode, float rate, float threshold)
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
    EgoFlash_start_fade(m);
}

#define SHARED_FN calc_center
#define SHARED_S1 D_01B00860
#define SHARED_S2 g_target_count
#define SHARED_S3 g_target_ids
#include "shared/calc_center_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

static __inline__ void hide_bystander(TargetGroup_09489_3370 *targets, Controller_09489_3370 *scene, u8 *list)
{
    Target_09489_3370 *entries = targets->targets;
    int j;

    for (j = 0; j < targets->count; j++) {
        if (entries[j].actor == *list) {
            return;
        }
    }
    MsSetChrTransparent(*list, 0.0f, 15);
    scene->hidden[scene->hiddenCount] = *list;
    scene->hiddenCount++;
}

void ultima_fury_scene_task(Update_09489_3370 *u)
{
    Controller_09489_3370 *s = u->controller;
    TargetGroup_09489_3370 *targets = &g_target_group;
    int i, j;
again:
    switch (s->state) {
    case 0:
        start_group(targets, g_scene_root, g_effect_id, 0, 1);
        call_EgoVec_init(&g_center_vecs[0], g_scene_root);
        calc_center(g_center_vecs[0].value);
        g_center_vecs[0].value[1] -= 10.0f;
        start_sound(&g_intro_ses[0], g_scene_root, &g_root_mat, &g_center_vecs[0], g_effect_oef2, 0);
        g_intro_ses[0].flags |= 6;
        play_sound(&g_intro_ses[0], 0);
        call_EgoBgVal_init(&g_bg_light, g_effect_root);
        g_bg_light.currentColor[0] = g_bg_light.currentColor[1] = g_bg_light.currentColor[2] = g_bg_light.currentColor[3] = g_bg_light.targetColor[0] = g_bg_light.targetColor[1] = g_bg_light.targetColor[2] = g_bg_light.targetColor[3] = 1;
        call_EgoFlash_init(&g_screen_flash, g_effect_root);
        s->state = 70;
        /* fall through */
    case 70:
        start_particles(&g_intro_parts[0], g_effect_root, &g_root_mat, g_particle_cfg, g_particle_heap_mgr, 2);
        s->frame = 0;
        s->state++;
        break;
    case 71:
        if (s->frame < 10)
            break;
        g_bg_light.targetColor[0] = g_bg_light.targetColor[1] = g_bg_light.targetColor[2] = g_bg_light.targetAmbient[0] = g_bg_light.targetAmbient[1] = g_bg_light.targetAmbient[2] = g_bg_light.targetAmbient[3] = 0;
        fade_light(&g_bg_light, 0, 0.05f);
        {
            int listCount;
            u8 *list;
            int k;
            s->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            for (k = 0; k < listCount; k++, list++) {
                hide_bystander(targets, s, list);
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
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 80: {
        VectorNode_09489_3370 *scale = &g_center_vecs[1];
        ComponentTransformNode *transform = &g_center_part_mat;
        AnimationNode *particles = &g_intro_parts[1];
        call_EgoVec_init(scale, g_scene_root);
        scale->value[2] = scale->value[1] = scale->value[0] = 1;
        scale->value[3] = 0.56f;
        start_transform(transform, g_scene_root, &g_root_mat, &g_center_vecs[0], g_root_rot, scale);
        start_particles(particles, g_effect_root, &g_center_part_mat, g_particle_cfg, g_particle_heap_mgr, 1);
        start_sound(&g_intro_ses[1], g_scene_root, &g_center_part_mat, &g_root_pos, g_effect_oef2, 1);
        play_sound(&g_intro_ses[1], 0);
        s->frame = 0;
        s->state++;
        break;
    }
    case 81:
        if (s->frame >= 122) {
            s->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10: {
        /* MsGetDamageInfo writes all three summaries here; only its hit count is used. */
        int unused;
        int k;
        s->remaining = MsGetDamageInfo(g_caster_id, targets->targets[0].actor, &unused, &unused, &unused);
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
        g_screen_flash.current.r = g_screen_flash.current.g = g_screen_flash.current.b = 255;
        g_screen_flash.current.a = 128;
        g_screen_flash.target.r = g_screen_flash.target.g = g_screen_flash.target.b = 0;
        g_screen_flash.target.a = 128;
        start_color(&g_screen_flash, 0.05f, 1);
        {
            DamageEffect *effect = &s->effects[j];
            float *center = g_center_vecs[0].value;
            float scale = (frnd() - 0.99f) * 0.4f + 0.8f;
            ultima_fury_blast_start(effect, targets, center, s->emitted == 0, scale);
        }
        s->remaining--;
        s->emitted++;
        if (s->remaining == 0) {
            MsEffectPlayEndMotion(g_effect_id);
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
        if (MsEffectCheckMotion(g_caster_id)) {
            MsEffectEndMotion(g_caster_id, 0);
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
        g_bg_light.targetColor[0] = g_bg_light.targetColor[1] = g_bg_light.targetColor[2] = g_bg_light.targetAmbient[0] = g_bg_light.targetAmbient[1] = g_bg_light.targetAmbient[2] = g_bg_light.targetAmbient[3] = 1;
        restore_light(&g_bg_light, 0, 0.05f, 1);
        call_EgoNode_detach(&g_screen_flash);
        call_EgoFlash_free(&g_screen_flash);
        s->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        call_EgoListItm_unlink(u->node);
        break;
    }
    s->frame++;
}
