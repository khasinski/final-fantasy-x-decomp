/* Target scene callback registered by ego_effect_start_task. */
#include "ego.h"
#include "../../vector_ops.h"
typedef struct {
    u8 bytes[0x54];
    s32 id;
    u8 rest[0x48];
} __attribute__((aligned(16))) Actor;
typedef struct {
    u8 hdr[32];
    Actor actors[8];
    s32 count;
} Collection;
typedef struct {
    EgoTask task;
    u32 state;
    u8 rest[16];
    u32 frame;
    int count;
    u8 align[12];
    u8 children[3][0xa0];
    Actor *selected[16];
    u8 follow[1];
} Scene_09317;
typedef struct {
    u8 hdr[32];
    float v[4];
} Transform_09317;
typedef struct {
    u8 hdr[0x14c];
    u8 active;
    u8 pad14D[3]; /* The second emitter starts at offset 0x150. */
} Emitter_09317;
/* DEBT(ORDER): Keep the camera initialization address independent of the
 * reference saved for the later binding call. Both refer to g_monster2_ego_chr. */
extern u8 cameraInit[] __asm__("g_monster2_ego_chr");
extern Collection g_battle_chrs;
extern Transform_09317 g_scene_vecs[4];
extern Emitter_09317 g_scene_mats[2];
extern int g_caster_id, g_target_count;
extern float g_caster_ground_y, g_root_pos_vec[4];
extern u8 g_target_ids[];
extern void *g_particle_cfg, *g_effect_oef2;
extern u8 g_scene_root[], g_effect_root[], g_monster2_ego_chr[], g_screen_shake[], g_chr_draw[], g_screen_blur[], g_monster2_rot[],
    g_monster2_rot_vec[], g_slash_task[], g_monster2_part[], g_impact_part[], g_targets_center_se[], g_root_mat[], g_particle_heap_mgr[];
extern u8 *MsGetTargetList(int, int *);
extern s8 MsEffectGetTargetFlag(unsigned char);
extern void ego_build_ground_omd_256(void *, void *, void *), double_reaper_slash_start(void *, void *, int),
    double_reaper_hit_burst_start(void *, void *, int);
extern void EgoChrs_init(void *), EgoChr_set_draw_situation_thunk(void *), EgoChr_init(void *), EgoShake_init(void *),
    EgoChrDraw_init(void *), EgdBlur_init(void *), EgoVec_init(void *), EgoIVec_init(void *),
    EgoChr_get_yaw16_thunk(void *), EgoChr_play_motion_thunk(void *), EgoChr_face_pos_thunk(void *), EgoChr_check_motion_thunk(void *),
    EgoChr_start_motion_move_thunk(void *), EgoChr_get_ground_pos_thunk(void *), EgoStdMat_init(void *), EgoNdPart_init(void *),
    EgoSe_init(void *), EgoSe_start_thunk(void *), EgdBlur_start_fade(void *), EgoChr_play_motion_then_loop_thunk(void *),
    EgoChr_start_bounce_thunk(void *), EgoShake_start(void *), EgoChr_get_btl_pos_thunk(void *), EgoChr_detach_thunk(void *),
    EgoChr_restore_thunk(void *), EgoListItm_unlink(void *);

/* Each message is built in the frame of an inline helper, so the frames of consecutive calls share
   stack; the replies that are read back after the call are block locals of their case. */
#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL2I(name) static __inline__ void call_##name(void *a, int b) { struct { void *a; int b; } m; m.a = a; m.b = b; name(&m); }
DEF_CALL1(EgoChr_detach_thunk)
DEF_CALL1(EgoChr_restore_thunk)
DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(EgoShake_init)
DEF_CALL2(EgdBlur_init)
static __inline__ void init_transform(void *transform, void *parent)
{
    struct { void *transform; u8 *parent; } m;
    m.transform = transform;
    m.parent = parent;
    EgoVec_init(&m);
}
DEF_CALL2(EgoIVec_init)
DEF_CALL2(EgoChr_get_yaw16_thunk)
DEF_CALL2(EgoChr_face_pos_thunk)
DEF_CALL2(EgoChr_get_ground_pos_thunk)
DEF_CALL2(EgoSe_start_thunk)
DEF_CALL2(EgoChr_get_btl_pos_thunk)
DEF_CALL2I(EgoChr_play_motion_thunk)
static __inline__ void attach_emitter(void *emitter, void *parent, void *resource, void *position, void *model, void *color)
{
    struct {
        void *emitter;
        void *parent;
        void *resource;
        u8 *position;
        u8 *model;
        u8 *color;
    } m;
    m.emitter = emitter;
    m.parent = parent;
    m.resource = resource;
    m.position = position;
    m.model = model;
    m.color = color;
    EgoStdMat_init(&m);
}

#include "../../types/Word_09150.h"
#include "ovl_resident.h"

static __inline__ void start_collection(void *c, void *parent, int target, int flags)
{
    Word_09150 m[4];
    m[0].p = c;
    m[1].p = parent;
    m[2].i = target;
    m[3].i = flags;
    EgoChrs_init(m);
}

static __inline__ void show_actor(void *actor, u8 alpha)
{
    struct {
        void *actor;
        u8 alpha;
    } m;
    m.actor = actor;
    m.alpha = alpha;
    EgoChr_set_draw_situation_thunk(&m);
}

static __inline__ void start_camera(void *camera, void *parent, int kind, u8 flags)
{
    struct {
        void *camera, *parent;
        int kind;
        u8 flags;
    } m;
    m.parent = parent;
    m.flags = flags;
    m.kind = kind;
    m.camera = camera;
    EgoChr_init(&m);
}

static __inline__ void start_group(void *group, void *parent, void *collection, int alpha)
{
    Word_09150 m[4];
    m[0].p = group;
    m[1].p = parent;
    m[2].p = collection;
    m[3].i = alpha;
    EgoChrDraw_init(m);
}

static __inline__ void aim_camera(void *camera, int motion, void *target, float speed)
{
    struct {
        void *f0;
        int f1;
        void *f2;
        float f3;
    } m;
    m.f1 = motion; m.f2 = target; m.f3 = speed; m.f0 = camera;
    EgoChr_start_motion_move_thunk(&m);
}

static __inline__ void move_camera(void *camera, int motion, void *target, float speed)
{
    Word_09150 m[4];
    m[0].p = camera;
    m[1].i = motion;
    m[2].p = target;
    m[3].f = speed;
    EgoChr_start_motion_move_thunk(m);
}

static __inline__ void start_effect(void *effect, void *parent, void *emitter, void *a, void *b, int c)
{
    struct {
        void *effect;
        u8 *parent;
        void *emitter;
        void *source;
        u8 *resource;
        int mode;
    } m;
    m.effect = effect;
    m.parent = parent;
    m.emitter = emitter;
    m.source = a;
    m.resource = b;
    m.mode = c;
    EgoNdPart_init(&m);
}

static __inline__ void start_light(void *light, void *parent, void *a, void *b, void *c, int d)
{
    struct {
        void *light;
        u8 *parent;
        u8 *resource;
        u8 *target;
        void *source;
        int mode;
    } m;
    m.light = light;
    m.parent = parent;
    m.resource = a;
    m.target = b;
    m.source = c;
    m.mode = d;
    EgoSe_init(&m);
}

static __inline__ void flash(void *group, u8 alpha, float scale, u16 in, u16 hold, u16 out, u8 mode)
{
    struct {
        void *group;
        u8 alpha;
        float scale;
        u16 in, hold, out;
        u8 mode;
    } m;
    m.group = group;
    m.alpha = alpha;
    m.scale = scale;
    m.in = in;
    m.hold = hold;
    m.out = out;
    m.mode = mode;
    EgdBlur_start_fade(&m);
}

static __inline__ void set_motion(void *actor, int first, int second)
{
    struct {
        void *f0;
        int f1;
        int f2;
    } m;
    m.f1 = first;
    m.f0 = actor;
    m.f2 = second;
    EgoChr_play_motion_then_loop_thunk(&m);
}

static __inline__ void shake(void *actor, float a, float b, float c, u8 mode, float d)
{
    struct {
        void *actor;
        float a, b, c;
        u8 mode;
        float d;
    } m;
    m.actor = actor;
    m.a = a;
    m.b = b;
    m.c = c;
    m.mode = mode;
    m.d = d;
    EgoChr_start_bounce_thunk(&m);
}

static __inline__ void quake(void *camera, int a, float b, float c, float d, float e, int f)
{
    struct {
        void *f0;
        int f1;
        float f2;
        float f3;
        float f4;
        float f5;
        int f6;
    } m;
    m.f0 = camera;
    m.f1 = a;
    m.f2 = b;
    m.f3 = c;
    m.f4 = d;
    m.f5 = e;
    m.f6 = f;
    EgoShake_start(&m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;
    /* DEBT(REG): retail keeps the hit position address in s4 for the whole scan; without the pin the
       inlined array address and this pointer get separate registers joined by a copy. */
    register float *p __asm__("$20");

    /* i is mentioned first so that it is numbered, and allocated, ahead of n. */
    n = i = 0;
    sceVu0CopyVector(origin, g_root_pos_vec);
    p = pos;
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (; i < g_target_count; i++) {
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

void double_reaper_scene_task(EgoTaskCall *call)
{
    Collection *c = &g_battle_chrs;
    Scene_09317 *w = call->context;
    int i;
again:
    switch (w->state) {
    case 0: {
        int count;
        int i, j;
        u8 *list;
        void *cam, *data;
        Transform_09317 *pos;
        float *center;
        void *model = g_monster2_rot;
        int kind = 21;
        cam = g_monster2_ego_chr;
        data = g_monster2_rot_vec;
        pos = &g_scene_vecs[3];
        start_collection(c, g_scene_root, g_caster_id, 16);
        list = MsGetTargetList(g_caster_id, &count);
        w->count = 0;
        for (i = 0; i < c->count; i++, list++) {
            show_actor(&c->actors[i], 255);
            /* The scan compares every slot against the cursor's byte, and the cursor moves once per actor. */
            for (j = 0; j < count; j++) {
                if (c->actors[i].id == *list) {
                    w->selected[w->count] = &c->actors[i];
                    w->count++;
                    break;
                }
            }
        }
        center = pos->v;
        start_camera(cameraInit, g_scene_root, kind, 0);
        call_EgoShake_init(g_screen_shake, g_scene_root);
        start_group(g_chr_draw, g_effect_root, c, 255);
        call_EgdBlur_init(g_screen_blur, g_effect_root);
        init_transform(pos, g_scene_root);
        calc_center(center);
        pos->v[1] = g_caster_ground_y;
        call_EgoIVec_init(model, g_scene_root);
        call_EgoChr_get_yaw16_thunk(cam, data);
        ego_build_ground_omd_256(w->follow, pos, model);
        w->state = 10;
        break;
    }
    case 10: {
        Transform_09317 *pos = &g_scene_vecs[3];
        call_EgoChr_play_motion_thunk(g_monster2_ego_chr, 184);
        call_EgoChr_face_pos_thunk(g_monster2_ego_chr, pos->v);
        double_reaper_slash_start(g_slash_task, w->selected, w->count);
        w->state++;
        break;
    }
    case 11: {
        void *poll[2];
        Transform_09317 *pos, *color, *target;
        Emitter_09317 *e;
        void *model, *effect;
        poll[0] = g_monster2_ego_chr;
        EgoChr_check_motion_thunk(poll);
        if (!poll[1])
            break;
        pos = &g_scene_vecs[2];
        target = &g_scene_vecs[3];
        color = &g_scene_vecs[1];
        e = &g_scene_mats[1];
        effect = g_monster2_part;
        model = g_monster2_rot;
        aim_camera(g_monster2_ego_chr, 185, target->v, 20.f);
        init_transform(pos, g_scene_root);
        call_EgoChr_get_ground_pos_thunk(g_monster2_ego_chr, pos->v);
        pos->v[1] -= .1f;
        pos->v[3] = 1.f;
        init_transform(color, g_scene_root);
        color->v[0] = 1.f;
        color->v[1] = 1.f;
        color->v[2] = 1.f;
        color->v[3] = 1.f;
        attach_emitter(e, g_scene_root, g_root_mat, pos, model, color);
        e->active = 1;
        start_effect(effect, g_effect_root, e, g_particle_cfg, g_particle_heap_mgr, 0);
        start_light(g_targets_center_se, g_scene_root, g_root_mat, &g_scene_vecs[3], g_effect_oef2, 0);
        call_EgoSe_start_thunk(g_targets_center_se, 0);
        w->state++;
        break;
    }
    case 12: {
        void *poll[2];
        poll[0] = g_monster2_ego_chr;
        EgoChr_check_motion_thunk(poll);
        if (poll[1]) {
            w->state = 20;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case 20:
        call_EgoChr_play_motion_thunk(g_monster2_ego_chr, 186);
        flash(g_screen_blur, 64, 1.f, 10, 60, 10, 1);
        w->frame = 0;
        w->state++;
        break;
    case 21: {
        Transform_09317 *pos, *color;
        Emitter_09317 *e;
        void *model, *effect;
        if ((s32)w->frame < 5)
            break;
        pos = &g_scene_vecs[3];
        color = &g_scene_vecs[0];
        e = &g_scene_mats[0];
        effect = g_impact_part;
        model = g_monster2_rot;
        init_transform(color, g_scene_root);
        color->v[0] = 1.f;
        color->v[1] = 1.f;
        color->v[2] = 1.f;
        color->v[3] = .08f;
        attach_emitter(e, g_scene_root, g_root_mat, pos, model, color);
        e->active = 1;
        start_effect(effect, g_effect_root, e, g_particle_cfg, g_particle_heap_mgr, 1);
        for (i = 0; i < w->count; i++) {
            set_motion(w->selected[i], 72, 73);
            shake(w->selected[i], 20.f, .065f, .25f, 1, .4f);
            double_reaper_hit_burst_start(w->children[i], w->selected[i], w->count);
        }
        quake(g_screen_shake, 0, 1.f, .3f, 10.f, 20.f, 1);
        w->state++;
        break;
    }
    case 22:
        w->state = 30;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 30: {
        float pos[4];
        call_EgoChr_get_btl_pos_thunk(g_monster2_ego_chr, pos);
        move_camera(g_monster2_ego_chr, 187, pos, 0);
        w->state++;
        break;
    }
    case 31: {
        void *poll[2];
        poll[0] = g_monster2_ego_chr;
        EgoChr_check_motion_thunk(poll);
        if (!poll[1])
            break;
        call_EgoChr_play_motion_thunk(g_monster2_ego_chr, 188);
        w->state++;
        break;
    }
    case 32: {
        void *poll[2];
        poll[0] = g_monster2_ego_chr;
        EgoChr_check_motion_thunk(poll);
        if (!poll[1])
            break;
        w->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 10000:
        call_EgoChr_detach_thunk(g_monster2_ego_chr);
        call_EgoChr_restore_thunk(g_monster2_ego_chr);
        call_EgoListItm_unlink(&call->task->link);
        break;
    }
    w->frame++;
}
