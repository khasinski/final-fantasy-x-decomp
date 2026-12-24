/* Effect 09150 (Ultima; also Supreme Gem): the task that runs the scene as a state machine, started by ultima_init.
 * After the first particles the map goes black and every battle character that is not a target fades out. The main
 * particles then start above the centre of the targets, followed by a white flash, the last particles and, 90 frames
 * later, the damage. At the end the hidden characters and the light come back. */
#include "color_transition.h"
#include "ego_ofs_vec.h"
#include "ego_tgts.h"
#include "model_light_fade.h"
#include "vector_ops.h"
#include "p7_overlay.h"

void sceVu0CopyVector(void *dst, void *src);

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1c[0x10];
    s32 frame;
    u16 hidden[32], hiddenCount;
} UltimaController;

#if defined(__R5900__)
typedef char UltimaControllerLayout[
    sizeof(UltimaController) == 0x74 &&
    offsetof(UltimaController, frame) == 0x2C &&
    offsetof(UltimaController, hidden) == 0x30 ? 1 : -1];
#endif

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id;
extern int g_caster_id, g_target_count;
extern void *g_particle_cfg;
extern u8 g_target_ids[], g_root_pos[], g_root_rot[], g_scene_root[], g_effect_root[], g_particle_heap_mgr[];
extern float g_root_pos_vec[4];
extern EgoSe g_scene_ses[4];
extern EgoTgts g_target_group;
extern ColorTransition g_screen_flash;
extern ModelLight g_bg_light;
extern EgoOfsVec g_target_center_raised_pos;
extern EgoVec g_scene_vecs[2];
extern EgoStdMat g_root_mat, g_center_part_mat;
extern EgoNdPart g_scene_parts[3];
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

static __inline__ void fade_light(ModelLight *fade, int mode, float rate)
{
    Word m[4];
    m[0].p = fade;
    m[1].i = mode;
    m[2].f = rate;
    EgoBgVal_start_fade(m);
}

static __inline__ void restore_light(ModelLight *fade, int mode, float rate, float threshold)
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

static __inline__ void calc_center(EgoFloat4 *dst)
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
    dst->w = 1.0f;
}

static inline void hide_bystander(UltimaController *s, EgoTgts *group, u8 *list)
{
    int j;

    for (j = 0; j < group->count; j++) {
        if (group->chrs[j].id == *list) {
            return;
        }
    }
    MsSetChrTransparent(*list, 0.0f, 15);
    s->hidden[s->hiddenCount] = *list;
    s->hiddenCount++;
}

void ultima_scene_task(EgoTaskCall *u)
{
    UltimaController *s = u->context;
    int i;
again:
    switch (s->state) {
    case 0:
        start_group(&g_target_group, g_scene_root, g_effect_id, 0, 1);
        call_EgoVec_init(&g_scene_vecs[0], g_scene_root);
        calc_center(&g_scene_vecs[0].v);
        start_sound(&g_scene_ses[0], g_scene_root, &g_root_mat, &g_scene_vecs[0], g_effect_oef2, 0);
        g_scene_ses[0].flags |= 6;
        play_sound(&g_scene_ses[0], 0);
        call_EgoBgVal_init(&g_bg_light, g_effect_root);
        g_bg_light.currentColor[0] = g_bg_light.currentColor[1] = g_bg_light.currentColor[2] = g_bg_light.currentColor[3] = g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.color[3] = 1;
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
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0;
        fade_light(&g_bg_light, 0, 0.05f);
        {
            EgoTgts *group = &g_target_group;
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
        EgoVec *scale = &g_scene_vecs[1];
        EgoOfsVec *position = &g_target_center_raised_pos;
        EgoStdMat *transform = &g_center_part_mat;
        EgoNdPart *particles = &g_scene_parts[1];
        call_EgoOfsVec_init(position, g_scene_root, &g_scene_vecs[0]);
        position->offset[0] = 0;
        position->offset[1] = -10;
        position->offset[2] = 0;
        call_EgoVec_init(scale, g_scene_root);
        scale->v.z = scale->v.y = scale->v.x = 1;
        scale->v.w = 0.56f;
        start_transform(transform, g_scene_root, &g_root_mat, position, g_root_rot, scale);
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
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] =
                g_bg_light.factors[3] = 1;
        restore_light(&g_bg_light, 0, 0.05f, 1);
        s->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        call_EgoListItm_unlink(u->task);
        break;
    }
    s->frame = (s32)((u32)s->frame + 1U);
}
