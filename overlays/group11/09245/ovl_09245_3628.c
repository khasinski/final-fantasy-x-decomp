struct Oef2Hdr;
#include "ego_init.h"

typedef struct HeaveChrs {
    u8 pad00[0x20];
    EgoChr entries[8];
    s32 count;
} HeaveChrs;

typedef struct HeaveScene {
    EgoTask task;
    u32 state; /* 0x18 */
    EgoChr *target; /* 0x1C */
    u8 pad20[0x10];
    s32 timer; /* 0x30 */
    u8 pad34[0x0C];
    EgoIVec rot; /* 0x40 */
    u8 sub70[0x10]; /* 0x70 */
} HeaveScene;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern HeaveChrs g_battle_chrs;
extern u8 g_screen_shake[];
extern EgoIVec g_launch_part_rot;
extern EgoIVec g_hit_part_rot;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_launch_part_vecs[2];
extern EgoVec g_hit_part_vecs[2];
extern EgoVec g_approach_target_pos;
extern EgoVec g_landing_part_vecs[2];
extern EgoStdMat g_launch_part_mat;
extern EgoStdMat g_hit_part_mat;
extern EgoStdMat g_landing_part_mat;
extern EgoNdPart g_launch_part;
extern EgoNdPart g_hit_part;
extern EgoSe g_hit_se;
extern u8 g_launch_task[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

void MsSetChrShadow(u8, s32);
int MsCheckChrDisableJump(s32);
int MsSetDamage(int a, int v, int z);

void heave_build_ground_omd(void *, EgoVec *, EgoIVec *);
void heave_launch_start(void *, EgoChr *, HeaveChrs *, EgoChr *);
void EgoShake_start(void *);
void EgoShake_init(void *);
void effect_clear_screen_offset(void *);
void EgoNode_detach(void *);
void EgoChrs_init(void *);
void EgoChr_check_motion_thunk(void *);
void EgoChr_play_motion_thunk(void *);
void EgoChr_get_center_pos_thunk(void *);
void func_01B05D18(void *);
void func_01B05DC0(void *);
void EgoChr_start_motion_move_thunk(void *);
void EgoChr_start_motion_move_delayed_thunk(void *);
void EgoChr_face_pos_thunk(void *);
void func_01B05ED8(void *);
void func_01B05FE8(void *);
void func_01B060F0(void *);

static __inline__ void call_node_detach(void *p)
{
    void *m = p;
    EgoNode_detach(&m);
}

static __inline__ void call_clear_screen_offset(void *p)
{
    void *m = p;
    effect_clear_screen_offset(&m);
}

static __inline__ void call_60f0(EgoChr *p)
{
    EgoChr *m = p;
    func_01B060F0(&m);
}

static __inline__ void call_5fe8(EgoChr *p)
{
    EgoChr *m = p;
    func_01B05FE8(&m);
}

static __inline__ void call_chrs_init(HeaveChrs *chrs, EgoNode *parent, s32 id, s32 flags)
{
    struct { HeaveChrs *chrs; EgoNode *parent; s32 id; s32 flags; } m;
    m.parent = parent;
    m.id = id;
    m.flags = flags;
    m.chrs = chrs;
    EgoChrs_init(&m);
}

static __inline__ void call_shake_init(void *shake, EgoNode *parent)
{
    struct { void *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void call_shake_start(void *shake, float a, float b, float c, float d, float e, s32 f)
{
    struct { void *shake; float a; float b; float c; float d; float e; s32 f; } m;
    m.shake = shake;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    m.e = e;
    m.f = f;
    EgoShake_start(&m);
}

static __inline__ void call_5ae8(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_5c38(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos_thunk(&m);
}

static __inline__ void call_5d18(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05D18(&m);
}

static __inline__ void call_5dc0(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05DC0(&m);
}

static __inline__ void call_5df8(EgoChr *chr, s32 motion, EgoFloat4 *pos, s32 flags)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; s32 flags; } m;
    m.chr = chr;
    m.motion = motion;
    m.pos = pos;
    m.flags = flags;
    EgoChr_start_motion_move_thunk(&m);
}

static __inline__ void call_5e30(EgoChr *chr, s32 motion, EgoFloat4 *pos, float dist, s32 frames)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; float dist; s32 frames; } m;
    m.motion = motion;
    m.chr = chr;
    m.pos = pos;
    m.dist = dist;
    m.frames = frames;
    EgoChr_start_motion_move_delayed_thunk(&m);
}

static __inline__ void call_5e68(EgoChr *chr, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.pos = pos;
    EgoChr_face_pos_thunk(&m);
}

static __inline__ void call_5ed8(EgoChr *chr, EgoInt4 *out)
{
    struct { EgoChr *chr; EgoInt4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05ED8(&m);
}

void heave_scene_task(EgoTaskCall *arg)
{
    HeaveScene *ctx = arg->context;
    HeaveChrs *pA90 = &g_battle_chrs;
    s32 i;

retry:
    switch (ctx->state) {
    case 0: {
        s32 count;

        call_chrs_init(pA90, &g_scene_root, g_caster_id, 0x10);
        count = pA90->count;
        for (i = 0; i < count; i++) {
            if (pA90->entries[i].id == g_target_ids) {
                ctx->target = &pA90->entries[i];
                break;
            }
        }
        {
            EgoStdMat *p1B00;
            EgoVec *p1410a;
            EgoVec *p1410b;

            ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
            p1B00 = &g_landing_part_mat;
            p1410a = &g_landing_part_vecs[0];
            p1410b = &g_landing_part_vecs[1];

            ego_vec_init(p1410a, &g_scene_root);
            call_5dc0(ctx->target, &p1410a->v);
            p1410a->v.w = 1.0f;

            ego_ivec_init(&ctx->rot, &g_scene_root);
            call_5ed8(&g_caster_ego_chr, &ctx->rot.v);

            ego_vec_init(p1410b, &g_scene_root);
            p1410b->v.x = 1.0f;
            p1410b->v.y = 1.0f;
            p1410b->v.z = 1.0f;
            p1410b->v.w = 1.4f;

            ego_std_mat_init(p1B00, &g_scene_root, &g_root_mat, p1410a, &ctx->rot, p1410b);
            p1B00->order = 1;
            heave_build_ground_omd(ctx->sub70, p1410a, &ctx->rot);

            call_shake_init(g_screen_shake, &g_effect_root);
            ctx->state = 10;
        }
        break;
    }

    case 10: {
        EgoChr *p1120 = &g_caster_ego_chr;
        EgoVec *p13E0 = &g_approach_target_pos;
        ego_vec_init(p13E0, &g_scene_root);
        call_5d18(ctx->target, &p13E0->v);
        p13E0->v.y -= 0.1f;
        call_5e68(p1120, &p13E0->v);
        ctx->state++;
        break;
    }

    case 11: {
        EgoVec *p13E0 = &g_approach_target_pos;
        call_5e30(&g_caster_ego_chr, 186, &p13E0->v, 44.0f, 11);
        ctx->state = 50;
        break;
    }

    case 50: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret == 0) {
            break;
        }
        call_5ae8(&g_caster_ego_chr, 187);
        ctx->timer = 0;
        ctx->state++;
    }
        /* fallthrough */

    case 51:
        if (ctx->timer < 2) {
            break;
        }
        {
            EgoIVec *p10F0 = &g_hit_part_rot;
            EgoStdMat *p19B0 = &g_hit_part_mat;
            EgoVec *p13B0 = &g_hit_part_vecs[1];
            EgoNdPart *p1D50 = &g_hit_part;
            EgoChr *p1120 = &g_caster_ego_chr;
            EgoVec *p1380;
            EgoSe *p2078;

            ego_ivec_init(p10F0, &g_scene_root);
            call_5ed8(p1120, &p10F0->v);

            p1380 = &g_hit_part_vecs[0];
            ego_vec_init(p13B0, &g_scene_root);
            call_5c38(ctx->target, &p13B0->v);
            p13B0->v.w = 1.0f;

            ego_vec_init(p1380, &g_scene_root);
            p1380->v.x = 1.0f;
            p1380->v.y = 1.0f;
            p1380->v.z = 1.0f;
            p1380->v.w = 2.2f;

            ego_std_mat_init(p19B0, &g_scene_root, &g_root_mat, p13B0, p10F0, p1380);
            p19B0->order = 1;
            ego_part_init(p1D50, &g_effect_root, p19B0, g_particle_cfg, &g_particle_heap_mgr, 1);

            p2078 = &g_hit_se;
            ego_se_init(p2078, &g_scene_root, &g_root_mat, p13B0, g_effect_oef2, 0);
            ego_se_start(p2078, 0);

            call_5ae8(ctx->target, 56);
            ctx->state = 20;
        }
        break;

    case 20:
        ctx->state = 21;
        break;

    case 21:
        if (ctx->timer < 17) {
            break;
        }
        {
            EgoVec *p1320 = &g_launch_part_vecs[0];
            EgoVec *p1350 = &g_launch_part_vecs[1];
            EgoStdMat *p1860 = &g_launch_part_mat;
            EgoNdPart *p1C50 = &g_launch_part;
            EgoIVec *p1090 = &g_launch_part_rot;
            EgoChr *p1120 = &g_caster_ego_chr;

            if (MsCheckChrDisableJump(ctx->target->id) == 0) {
                ego_vec_init(p1320, &g_scene_root);
                call_5dc0(ctx->target, &p1320->v);
                p1320->v.w = 1.0f;
                p1320->v.y -= 0.1f;

                ego_ivec_init(p1090, &g_scene_root);
                call_5ed8(p1120, &p1090->v);

                ego_vec_init(p1350, &g_scene_root);
                p1350->v.x = 1.0f;
                p1350->v.y = 1.0f;
                p1350->v.z = 1.0f;
                p1350->v.w = 3.0f;

                ego_std_mat_init(p1860, &g_scene_root, &g_root_mat, p1320, p1090, p1350);
                p1860->order = 1;
                ego_part_init(p1C50, &g_effect_root, p1860, g_particle_cfg, &g_particle_heap_mgr, 2);
                call_shake_start(g_screen_shake, 0.0f, 1.0f, 0.3f, 10.0f, 10.0f, 0);
                heave_launch_start(g_launch_task, ctx->target, pA90, p1120);
                MsSetChrShadow(g_target_ids, 0);
            } else {
                MsSetDamage(g_caster_id, -5, 0);
                call_node_detach(g_screen_shake);
                call_clear_screen_offset(g_screen_shake);
            }
            ctx->state++;
        }
        break;

    case 22: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            ctx->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 30: {
        EgoFloat4 vec;
        call_5d18(&g_caster_ego_chr, &vec);
        call_5df8(&g_caster_ego_chr, 188, &vec, 0);
        ctx->state++;
        break;
    }

    case 31: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            call_5ae8(&g_caster_ego_chr, 189);
            ctx->state++;
        }
        break;
    }

    case 32: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            ctx->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 10000:
        call_60f0(&g_caster_ego_chr);
        call_5fe8(&g_caster_ego_chr);
        ego_task_unlink(arg->task);
        break;
    }

    ctx->timer++;
}
