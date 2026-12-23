/* Summon scene controller. It selects affected actors, spawns twelve child effects,
 * applies their motions, and releases the scene after the final particle finishes. */
#include "../../color_transition.h"
#include "../../vector_ops.h"
#include "../../effect_resource_nodes.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad[0x54];
    int actor;
    u8 rest[0x18];
    int motionMode;
    u8 tail[0x2c];
} __attribute__((aligned(16))) Actor;
typedef struct {
    u8 node[0x20];
    Actor actors[8];
    int count;
} Group_09247_summon_scene;
typedef struct {
    u8 node[0x20];
    float value[4];
} VectorNode_09247_summon_scene;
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
} Child_09247_summon_scene;
/* The scene uses the light-modulated particle constructed by 01B04128 and updated by 01B04280. */
typedef struct {
    u8 pad00[0xf8];
    u32 flags;
    u8 pad[0x14];
} LitParticle;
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
    Rotation rotation;
    ResourceNode sound;
    u8 actorMotionTask[40];
    u8 effect[0x1c0]; /* meteor_decal_init reads the matrix at +0x180. */
} Scene_09247_summon_scene;
typedef struct {
    void *node;
    Scene_09247_summon_scene *scene;
} Update_09247_summon_scene;

extern struct Oef2Hdr *g_effect_oef2;
extern void *g_particle_cfg;
extern int g_caster_id, g_target_count;
extern float g_caster_ground_y, g_root_pos_vec[4];
extern u8 g_target_ids[], g_root_pos[], g_ego_unit_scale[], g_root_rot[], g_root_mat[], g_scene_root[], g_effect_root[],
    g_chr_draw[], g_screen_shake[], g_particle_heap_mgr[];
extern ComponentTransformNode g_scene_mats[3];
extern AnimationNode g_meteor_part;
extern ResourceNode g_scene_ses[3];
extern Group_09247_summon_scene g_battle_chrs;
extern Actor g_caster_ego_chr;
extern Rotation g_meteor_rot;
extern Child_09247_summon_scene g_rocks[16];
extern VectorNode_09247_summon_scene g_scene_vecs[3];
extern Light g_bg_light;
extern ColorTransition g_screen_flash;
extern void EgoChrs_init(void *), EgoChr_init(void *), EgoVec_init(void *), EgoIVec_init(void *),
    EgoChr_get_yaw16_thunk(void *), EgoShake_init(void *), EgoSe_init(void *), EgoSe_start_thunk(void *),
    EgoBgVal_init(void *), EgoBgVal_start_fade(void *), EgoStdMat_init(void *), EgoNdPart_init(void *),
    EgoChr_set_draw_situation_thunk(void *), EgoChrDraw_init(void *), EgoChr_play_motion_then_loop_thunk(void *), EgoShake_start(void *),
    EgoNdPartL_init(void *), EgoFlash_init(void *), EgoFlash_start_fade(void *), EgoFlash_start_fade_and_detach(void *),
    EgoBgVal_start_fade_with_threshold(void *), EgoChrDraw_enable(void *), EgoListItm_unlink(void *);
extern void meteor_caster_motion_start(void *, Actor *);
extern void meteor_rock_start(Child_09247_summon_scene *, float *, int, Actor **, int);
extern void meteor_decal_init(void *, VectorNode_09247_summon_scene *, Rotation *);
extern s8 MsEffectGetTargetFlag(u8 id);
extern int MsGetSaveChrSummon(int a);
struct Oef2Hdr;

#include "../../types/Word_09150.h"

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
DEF_CALL1(EgoChrDraw_enable)
DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(EgoVec_init)
DEF_CALL2(EgoIVec_init)
DEF_CALL2(EgoChr_get_yaw16_thunk)
DEF_CALL2(EgoShake_init)
DEF_CALL2(EgoBgVal_init)
DEF_CALL2(EgoFlash_init)

static __inline__ void start_group(Group_09247_summon_scene *group, void *parent, int actor, int mode)
{
    Word_09150 m[4];
    m[0].p = group;
    m[1].p = parent;
    m[2].i = actor;
    m[3].i = mode;
    EgoChrs_init(m);
}

static __inline__ void start_actor(Actor *actor, void *parent, int id, u8 flags)
{
    struct {
        Actor *actor;
        void *parent;
        int id;
        u8 flags;
    } m;
    m.actor = actor;
    m.parent = parent;
    m.id = id;
    m.flags = flags;
    EgoChr_init(&m);
}

static __inline__ void show_actor(Actor *actor, u8 alpha)
{
    struct {
        Actor *actor;
        u8 alpha;
    } m;
    m.actor = actor;
    m.alpha = alpha;
    EgoChr_set_draw_situation_thunk(&m);
}

static __inline__ void start_sound(ResourceNode *sound, void *parent, void *source, void *target, void *resource, int index)
{
    Word_09150 m[6];
    m[0].p = sound;
    m[1].p = parent;
    m[2].p = source;
    m[3].p = target;
    m[4].p = resource;
    m[5].i = index;
    EgoSe_init(m);
}

static __inline__ void play_sound(ResourceNode *sound, int delay)
{
    Word_09150 m[2];
    m[0].p = sound;
    m[1].i = delay;
    EgoSe_start_thunk(m);
}

#define SHARED_FN start_transform
#define SHARED_S1 EgoStdMat_init
#include "shared/start_transform_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN start_particles
#define SHARED_S1 EgoNdPart_init
#include "shared/start_particles_09150.inc.c"
#undef SHARED_FN
#undef SHARED_S1

static __inline__ void start_lit_particles(void *node, void *parent, void *transform, void *resource, void *data,
                                           int index, Light *light)
{
    Word_09150 m[7];
    m[0].p = node;
    m[1].p = parent;
    m[2].p = transform;
    m[3].p = resource;
    m[4].p = data;
    m[5].i = index;
    m[6].p = light;
    EgoNdPartL_init(m);
}

static __inline__ void fade_light(Light *light, int mode, float rate)
{
    Word_09150 m[4];
    m[0].p = light;
    m[1].i = mode;
    m[2].f = rate;
    EgoBgVal_start_fade(m);
}

static __inline__ void restore_light(Light *light, int mode, float rate, float threshold)
{
    Word_09150 m[4];
    m[0].p = light;
    m[1].i = mode;
    m[2].f = rate;
    m[3].f = threshold;
    EgoBgVal_start_fade_with_threshold(m);
}

static __inline__ void start_actor_group(void *node, void *parent, Actor *actor, Group_09247_summon_scene *group, int alpha)
{
    Word_09150 m[5];
    m[0].p = node;
    m[1].p = parent;
    m[2].p = actor;
    m[3].p = group;
    m[4].i = alpha;
    EgoChrDraw_init(m);
}

static __inline__ void set_motion(Actor *actor, int first, int second)
{
    Word_09150 m[3];
    m[0].p = actor;
    m[1].i = first;
    m[2].i = second;
    EgoChr_play_motion_then_loop_thunk(m);
}

static __inline__ void shake(void *node, float a, float b, float c, float d, float e, int mode)
{
    Word_09150 m[7];
    m[0].p = node;
    m[1].f = a;
    m[2].f = b;
    m[3].f = c;
    m[4].f = d;
    m[5].f = e;
    m[6].i = mode;
    EgoShake_start(m);
}

static __inline__ void blend_color(ColorTransition *transition, float step, int repetitions)
{
    Word_09150 m[3];
    m[0].p = transition;
    m[1].f = step;
    m[2].i = repetitions;
    EgoFlash_start_fade(m);
}

static __inline__ void fade_color(ColorTransition *transition, float step, int repetitions)
{
    Word_09150 m[3];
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
    /* DEBT(REG): retail keeps the hit position address in s0 for the whole scan; without the pin the
       inlined array address and this pointer get separate registers joined by a copy. */
    register float *p __asm__("$16");

    n = 0;
    sceVu0CopyVector(origin, g_root_pos_vec);
    p = pos;
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < g_target_count; i++) {
        if (MsEffectGetTargetFlag(g_target_ids[i])) {
            MsGetChrBtlPos(g_target_ids[i], pos);
            OVL_VEC3_SUB(p, p, origin);
            OVL_VEC3_ADD(sum, sum, p);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(p, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, p);
    dst[3] = 1.0f;
}

void meteor_scene_task(Update_09247_summon_scene *update)
{
    Scene_09247_summon_scene *s = update->scene;
    Group_09247_summon_scene *group = &g_battle_chrs;
    ColorTransition *flash = &g_screen_flash;
    int i, j;
    int *angle;
    ComponentTransformNode *transform;

    switch (s->state) {
    case 0: {
        Rotation *rotation;
        float *center;
        /* DEBT(FAKE): dead store, deleted by flow after gcse. Seen first, the impact transform's high part
           is hoisted ahead of the others in case 22, so its copy lives longest and leaves the register
           to the first impact sound node, as in retail. */
        transform = &g_scene_mats[1];
        start_group(group, g_scene_root, g_caster_id, 16);
        start_actor(&g_caster_ego_chr, g_scene_root, g_caster_id, 0);
        meteor_caster_motion_start(s->actorMotionTask, &g_caster_ego_chr);
        s->count = 0;
        for (i = 0; i < group->count; i++) {
            if (group->actors[i].actor == g_caster_id)
                continue;
            for (j = 0; j < g_target_count; j++)
                if (group->actors[i].actor == g_target_ids[j])
                    goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            continue;
        found:
            s->selected[s->count] = &group->actors[i];
            s->count++;
        }
        rotation = &s->rotation;
        angle = s->rotation.angle;
        calc_center(s->center);
        center = s->center;
        s->center[3] = 1;
        s->center[1] = g_caster_ground_y;
        call_EgoVec_init(&g_scene_vecs[1], g_scene_root);
        sceVu0CopyVector(g_scene_vecs[1].value, center);
        g_scene_vecs[1].value[1] -= 0.2f;
        call_EgoIVec_init(rotation, g_scene_root);
        call_EgoChr_get_yaw16_thunk(&g_caster_ego_chr, angle);
        call_EgoShake_init(g_screen_shake, g_effect_root);
        start_sound(&g_scene_ses[2], g_scene_root, g_root_mat, g_root_pos, g_effect_oef2, 2);
        play_sound(&g_scene_ses[2], 0);
        call_EgoBgVal_init(&g_bg_light, g_effect_root);
        g_bg_light.ambient[0] = 1;
        g_bg_light.ambient[1] = 1;
        g_bg_light.ambient[2] = 1;
        g_bg_light.ambient[3] = 1;
        g_bg_light.color[0] = 0.5f;
        g_bg_light.color[2] = 0.35f;
        g_bg_light.color[1] = 0.35f;
        g_bg_light.color[3] = 1;
        fade_light(&g_bg_light, 0, 0.03f);
        goto advance; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 1:
        if (s->frame >= 20) {
            start_sound(&g_scene_ses[0], g_scene_root, g_root_mat, &g_scene_vecs[1], g_effect_oef2, 0);
            play_sound(&g_scene_ses[0], 0);
            s->state = 10;
        }
        break;
    case 10:
        {
            int st = 20000;
            for (i = 15; i >= 0; i--)
                g_rocks[i].state = st;
        }
        s->remaining = 12;
        s->delay = 0;
        s->state++;
        break;
    case 11:
        if (s->delay-- > 0)
            break;
        for (i = 0; i < 16; i++)
            if (g_rocks[i].state == 20000)
                break;
        if (i == 16)
            break;
        meteor_rock_start(&g_rocks[i], s->center, s->rotation.angle[1], s->selected, s->count);
        if (--s->remaining == 0)
            s->state = 20;
        else
            s->delay = MsRnd() % 5 + 5;
        break;
    case 20:
        call_EgoIVec_init(&g_meteor_rot, g_scene_root);
        g_meteor_rot.angle[0] = 0;
        g_meteor_rot.angle[1] = s->rotation.angle[1] - 0x4000;
        g_meteor_rot.angle[2] = 1820;
        start_transform(&g_scene_mats[2], g_scene_root, g_root_mat, &g_scene_vecs[1], &g_meteor_rot, g_ego_unit_scale);
        call_EgoVec_init(&g_scene_vecs[0], g_scene_root);
        g_scene_vecs[0].value[0] = 1;
        g_scene_vecs[0].value[1] = 1;
        g_scene_vecs[0].value[2] = 1;
        g_scene_vecs[0].value[3] = 1.25f;
        start_transform(&g_scene_mats[0], g_scene_root, &g_scene_mats[2], g_root_pos, g_root_rot, &g_scene_vecs[0]);
        start_particles(&g_meteor_part, g_effect_root, &g_scene_mats[0], g_particle_cfg, g_particle_heap_mgr, 0);
        goto advance; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 21:
        s->state = 22;
        /* fall through */
    case 22: {
        ResourceNode *v_;
        Rotation *rotation;
        LitParticle *particle;
        void *effect;
        ResourceNode *sound;
        if (s->frame < 40)
            break;
        for (i = 0; i < group->count; i++)
            show_actor(&group->actors[i], 255);
        rotation = &s->rotation;
        particle = &s->particle;
        effect = s->effect;
        sound = &s->sound;
        show_actor(&g_caster_ego_chr, 255);
        start_actor_group(g_chr_draw, g_effect_root, &g_caster_ego_chr, group, 255);
        for (i = 0; i < s->count; i++) {
            MsSetDamage(g_caster_id, s->selected[i]->actor, 2);
            if (MsGetSaveChrSummon(s->selected[i]->actor)) {
                set_motion(s->selected[i], 24, 25);
                s->selected[i]->motionMode = 4;
            } else {
                set_motion(s->selected[i], 72, 73);
                s->selected[i]->motionMode = 5;
            }
        }
        shake(g_screen_shake, 2, 10, 5, 20, 28, 1);
        call_EgoVec_init(&g_scene_vecs[2], g_scene_root);
        v_ = &g_scene_ses[1];
        g_scene_vecs[2].value[0] = 1;
        g_scene_vecs[2].value[1] = 1;
        g_scene_vecs[2].value[2] = 1;
        g_scene_vecs[2].value[3] = 1;
        transform = &g_scene_mats[1];
        start_transform(transform, g_scene_root, g_root_mat, &g_scene_vecs[1], rotation, &g_scene_vecs[2]);
        start_lit_particles(particle, g_effect_root, transform, g_particle_cfg, g_particle_heap_mgr, 1, &g_bg_light);
        meteor_decal_init(effect, &g_scene_vecs[1], rotation);
        start_sound(v_, g_scene_root, transform, g_root_pos, g_effect_oef2, 1);
        play_sound(v_, 0);
        start_sound(sound, g_scene_root, transform, g_root_pos, g_effect_oef2, 3);
        play_sound(sound, 0);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 17, 18, 2);
        call_EgoFlash_init(flash, g_effect_root);
        flash->current.r = flash->current.g = flash->current.b = 0;
        flash->current.a = 128;
        flash->target.r = 140;
        flash->target.g = 120;
        flash->target.b = 165;
        flash->target.a = 128;
        blend_color(flash, 0.125f, 1);
        goto advance; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 23:
        if (s->frame >= 7) {
            flash->target.r = 130;
            flash->target.g = 125;
            flash->target.b = 110;
            flash->target.a = 212;
            blend_color(flash, 1.f / 30, 1);
            s->state++;
        }
        /* fall through */
    case 24:
        if (s->frame >= 36) {
            flash->target.r = 180;
            flash->target.g = 120;
            flash->target.b = 64;
            flash->target.a = 0;
            fade_color(flash, 1.f / 62, 1);
            s->state++;
        }
        break;
    case 25:
        if (s->frame >= 40) {
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1;
            restore_light(&g_bg_light, 0, 0.02f, 1);
            s->state = 10000;
        }
        break;
    case 10000:
        if (!(s->particle.flags & 4))
            break;
        call_EgoChrDraw_enable(g_chr_draw);
    advance:
        s->frame = 0;
        s->state++;
        break;
    case 10001:
        if (s->frame >= 3)
            call_EgoListItm_unlink(update->node);
        break;
    }
    s->frame++;
}
