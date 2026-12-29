/* Effect 09247 (Meteor): twelve single rocks fall around the middle of the targets, then the main impact strikes the
 * whole group. This scene task darkens the map to a red tint, starts the rocks one by one and sets off the impact,
 * which deals the damage with a screen flash, a shake and a mark on the ground. The rocks only shake the screen and
 * play hit motions. */
/* Summon scene controller. It selects affected actors, spawns twelve child effects,
 * applies their motions, and releases the scene after the final particle finishes. */
#include "scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"

/* 4-byte-aligned view of MeteorRock: 16-byte alignment from EgoVec drops 2 GCSE exprs
 * (367 -> 365 buckets) in case 10/11 and shifts 5 spill slots on the stack. */
typedef struct {
    u8 data[0x4AC];
    s32 state;
} MeteorRockSlot;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoPartRes *g_particle_cfg;
extern int g_caster_id, g_target_count;
extern float g_caster_ground_y, g_root_pos_vec[4];
extern u8 g_target_ids[];
extern EgoVec g_root_pos, g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root, g_effect_root;
extern EgoChrDrawNode g_chr_draw;
extern EgoShake g_screen_shake;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoStdMat g_scene_mats[3];
extern EgoNdPart g_meteor_part;
extern EgoSe g_scene_ses[3];
extern EgoChrs g_battle_chrs;
extern EgoChr g_caster_ego_chr;
extern EgoIVec g_meteor_rot;
extern MeteorRockSlot g_rocks[16];
extern EgoVec g_scene_vecs[3];
extern ModelLight g_bg_light;
extern ColorTransition g_screen_flash;
extern void EgoChrs_init(void *), EgoShake_init(void *), EgoChrDraw_init(void *), EgoNdPartL_init(void *),
    EgoChrDraw_enable(void *);
extern void meteor_caster_motion_start(MeteorCasterMotion *, EgoChr *);
extern void meteor_rock_start(MeteorRockSlot *, float *, int, EgoChr **, int);
extern void meteor_decal_init(void *, EgoVec *, EgoIVec *);
extern int MsGetSaveChrSummon(int a);
struct Oef2Hdr;

static __inline__ void ego_chrs_init(EgoChrs *group, EgoNode *parent, int actor, int mode)
{
    struct { EgoChrs *group; EgoNode *parent; int actor; int mode; } m;
    m.group = group;
    m.parent = parent;
    m.actor = actor;
    m.mode = mode;
    EgoChrs_init(&m);
}

static __inline__ void ego_shake_init(EgoShake *shake, EgoNode *parent)
{
    struct { EgoShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void ego_lit_part_init(EffectNode *node, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res,
                                         struct HeapMgr *heap, int index, ModelLight *light)
{
    struct {
        EffectNode *node;
        EgoNode *parent;
        EgoStdMat *transform;
        EgoPartRes *res;
        struct HeapMgr *heap;
        int index;
        ModelLight *light;
    } m;
    m.node = node;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.index = index;
    m.light = light;
    EgoNdPartL_init(&m);
}

static __inline__ void ego_chr_draw_init(EgoChrDrawNode *node, EgoNode *parent, EgoChr *actor, EgoChrs *group, int alpha)
{
    struct { EgoChrDrawNode *node; EgoNode *parent; EgoChr *actor; EgoChrs *group; int alpha; } m;
    m.node = node;
    m.parent = parent;
    m.actor = actor;
    m.group = group;
    m.alpha = alpha;
    EgoChrDraw_init(&m);
}

static __inline__ void ego_chr_draw_enable(EgoChrDrawNode *node)
{
    EgoChrDrawNode *m = node;
    EgoChrDraw_enable(&m);
}

static __inline__ void ego_chr_play_motion_then_loop(EgoChr *actor, int first, int second)
{
    struct { EgoChr *actor; int first; int second; } m;
    m.actor = actor;
    m.first = first;
    m.second = second;
    EgoChr_play_motion_then_loop_thunk(&m);
}

static __inline__ void vec3_sub(float *dst, float *a, float *b)
{
    OVL_VEC3_SUB(dst, a, b);
}

static __inline__ void vec3_add(float *dst, float *a, float *b)
{
    OVL_VEC3_ADD(dst, a, b);
}

static __inline__ void vec3_scale(float *dst, float *src, float k)
{
    VU0_KE_SCALE_XYZ(dst, src, k);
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
            vec3_sub(pos, pos, origin);
            vec3_add(sum, sum, pos);
            n++;
        }
    }
    vec3_scale(pos, sum, 1.0f / n);
    vec3_add(dst, origin, pos);
    dst[3] = 1.0f;
}

void meteor_scene_task(EgoTaskCall *update)
{
    MeteorScene *s = update->context;
    EgoChrs *group = &g_battle_chrs;
    ColorTransition *flash = &g_screen_flash;
    int i, j;
    EgoInt4 *angle;
    EgoStdMat *transform;

    switch (s->state) {
    case 0: {
        EgoIVec *rotation;
        float *center;
        /* DEBT(FAKE): dead store, deleted by flow after gcse. Seen first, the impact transform's high part
           is hoisted ahead of the others in case 22, so its copy lives longest and leaves the register
           to the first impact sound node, as in retail. */
        transform = &g_scene_mats[1];
        ego_chrs_init(group, &g_scene_root, g_caster_id, 16);
        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        meteor_caster_motion_start(&s->actorMotionTask, &g_caster_ego_chr);
        s->count = 0;
        for (i = 0; i < group->count; i++) {
            if (group->chrs[i].id == g_caster_id)
                continue;
            for (j = 0; j < g_target_count; j++)
                if (group->chrs[i].id == g_target_ids[j])
                    goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            continue;
        found:
            s->selected[s->count] = &group->chrs[i];
            s->count++;
        }
        calc_center(s->center);
        rotation = &s->rotation;
        angle = &s->rotation.v;
        center = s->center;
        s->center[3] = 1;
        s->center[1] = g_caster_ground_y;
        ego_vec_init(&g_scene_vecs[1], &g_scene_root);
        sceVu0CopyVector(&g_scene_vecs[1].v, center);
        g_scene_vecs[1].v.y -= 0.2f;
        ego_ivec_init(rotation, &g_scene_root);
        ego_chr_get_yaw16(&g_caster_ego_chr, angle);
        ego_shake_init(&g_screen_shake, &g_effect_root);
        ego_se_init(&g_scene_ses[2], &g_scene_root, &g_root_mat, &g_root_pos, g_effect_oef2, 2);
        ego_se_start(&g_scene_ses[2], 0);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        g_bg_light.factors[0] = 1;
        g_bg_light.factors[1] = 1;
        g_bg_light.factors[2] = 1;
        g_bg_light.factors[3] = 1;
        g_bg_light.color[0] = 0.5f;
        g_bg_light.color[2] = 0.35f;
        g_bg_light.color[1] = 0.35f;
        g_bg_light.color[3] = 1;
        ego_bg_val_start_fade(&g_bg_light, 0, 0.03f);
        s->frame = 0;
        s->state++;
        break;
    }
    case 1:
        if (s->frame >= 20) {
            ego_se_init(&g_scene_ses[0], &g_scene_root, &g_root_mat, &g_scene_vecs[1], g_effect_oef2, 0);
            ego_se_start(&g_scene_ses[0], 0);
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
        meteor_rock_start(&g_rocks[i], s->center, s->rotation.v.y, s->selected, s->count);
        if (--s->remaining == 0)
            s->state = 20;
        else
            s->delay = MsRnd() % 5 + 5;
        break;
    case 20:
        ego_ivec_init(&g_meteor_rot, &g_scene_root);
        g_meteor_rot.v.x = 0;
        g_meteor_rot.v.y = s->rotation.v.y - 0x4000;
        g_meteor_rot.v.z = 1820;
        ego_std_mat_init(&g_scene_mats[2], &g_scene_root, &g_root_mat, &g_scene_vecs[1], &g_meteor_rot, &g_ego_unit_scale);
        ego_vec_init(&g_scene_vecs[0], &g_scene_root);
        g_scene_vecs[0].v.x = 1;
        g_scene_vecs[0].v.y = 1;
        g_scene_vecs[0].v.z = 1;
        g_scene_vecs[0].v.w = 1.25f;
        ego_std_mat_init(&g_scene_mats[0], &g_scene_root, &g_scene_mats[2], &g_root_pos, &g_root_rot, &g_scene_vecs[0]);
        ego_part_init(&g_meteor_part, &g_effect_root, &g_scene_mats[0], g_particle_cfg, &g_particle_heap_mgr, 0);
        s->frame = 0;
        s->state++;
        break;
    case 21:
        s->state = 22;
        /* fall through */
    case 22: {
        EgoSe *v_;
        EgoIVec *rotation;
        EffectNode *particle;
        void *effect;
        EgoSe *sound;
        if (s->frame < 40)
            break;
        for (i = 0; i < group->count; i++)
            ego_chr_set_draw_situation(&group->chrs[i], 255);
        rotation = &s->rotation;
        particle = &s->particle;
        effect = s->effect;
        sound = &s->sound;
        ego_chr_set_draw_situation(&g_caster_ego_chr, 255);
        ego_chr_draw_init(&g_chr_draw, &g_effect_root, &g_caster_ego_chr, group, 255);
        for (i = 0; i < s->count; i++) {
            MsSetDamage(g_caster_id, s->selected[i]->id, 2);
            if (MsGetSaveChrSummon(s->selected[i]->id)) {
                ego_chr_play_motion_then_loop(s->selected[i], 24, 25);
                s->selected[i]->endMotion = 4;
            } else {
                ego_chr_play_motion_then_loop(s->selected[i], 72, 73);
                s->selected[i]->endMotion = 5;
            }
        }
        ego_shake_start(&g_screen_shake, 2, 10, 5, 20, 28, 1);
        ego_vec_init(&g_scene_vecs[2], &g_scene_root);
        v_ = &g_scene_ses[1];
        g_scene_vecs[2].v.x = 1;
        g_scene_vecs[2].v.y = 1;
        g_scene_vecs[2].v.z = 1;
        g_scene_vecs[2].v.w = 1;
        transform = &g_scene_mats[1];
        ego_std_mat_init(transform, &g_scene_root, &g_root_mat, &g_scene_vecs[1], rotation, &g_scene_vecs[2]);
        ego_lit_part_init(particle, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, 1, &g_bg_light);
        meteor_decal_init(effect, &g_scene_vecs[1], rotation);
        ego_se_init(v_, &g_scene_root, transform, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(v_, 0);
        ego_se_init(sound, &g_scene_root, transform, &g_root_pos, g_effect_oef2, 3);
        ego_se_start(sound, 0);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 17, 18, 2);
        ego_flash_init(flash, &g_effect_root);
        flash->current.r = flash->current.g = flash->current.b = 0;
        flash->current.a = 128;
        flash->target.r = 140;
        flash->target.g = 120;
        flash->target.b = 165;
        flash->target.a = 128;
        ego_flash_start_fade(flash, 0.125f, 1);
        s->frame = 0;
        s->state++;
        break;
    }
    case 23:
        if (s->frame >= 7) {
            flash->target.r = 130;
            flash->target.g = 125;
            flash->target.b = 110;
            flash->target.a = 212;
            ego_flash_start_fade(flash, 1.f / 30, 1);
            s->state++;
        }
        /* fall through */
    case 24:
        if (s->frame >= 36) {
            flash->target.r = 180;
            flash->target.g = 120;
            flash->target.b = 64;
            flash->target.a = 0;
            ego_flash_start_fade_and_detach(flash, 1.f / 62, 1);
            s->state++;
        }
        break;
    case 25:
        if (s->frame >= 40) {
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.02f, 1);
            s->state = 10000;
        }
        break;
    case 10000:
        if (!(s->particle.flags & 4))
            break;
        ego_chr_draw_enable(&g_chr_draw);
        s->frame = 0;
        s->state++;
        break;
    case 10001:
        if (s->frame >= 3)
            ego_task_unlink(update->task);
        break;
    }
    s->frame++;
}
