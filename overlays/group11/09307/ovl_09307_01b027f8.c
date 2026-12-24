struct Oef2Hdr;
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 ticks; /* 0x2C */
} SpitTaskWork;

typedef struct {
    EgoVec base;
    EgoFloat4 startPos; /* 0x30 */
    u8 pad40[8];
    float speed;        /* 0x48 */
    float accel;        /* 0x4C */
    float f50;          /* 0x50 */
} EgoMoveVec;

typedef struct {
    EgoIVec base;
    s32 angle[3];       /* 0x30 */
    s32 speed[3];       /* 0x3C */
} EgoSpinAng;

extern EgoChr *g_swallowed_ego_chr;
extern s32 g_caster_id;
extern u8 g_root_pos[];
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_target_group[];
extern EgoChr g_caster_ego_chr;
extern EgoSpinAng g_target_spin_ang;
extern EgoIVec g_caster_ang;
extern EgoVec g_caster_bone_pos;
extern EgoVec g_caster_bone_offset_pos;
extern EgoVec g_caster_bone_neg_z_offset_pos;
extern EgoVec g_target_part_scale;
extern EgoVec g_target_scale;
extern EgoVec g_hit_part_pos_scale[2];
extern EgoMoveVec g_target_move_pos;
extern EgoStdMat g_target_mat;
extern EgoStdMat g_hit_part_mat;
extern EgoNdPart g_hit_part;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void MsSetBindToElem(s32, s32, s32);
extern void EgoSpinAng_init(void *);
extern void EgoMoveVec_rebind(void *);
extern void EgoMoveVec_init(void *);
extern void effect_calc_target_group_center(void *);
extern void EgoTgts_free(void *);
extern void EgoChr_play_motion_loop_thunk(void *);
extern void EgoChr_get_optpos_thunk(void *);

static __inline__ void call_move_vec_init(EgoMoveVec *obj, EgoNode *parent, EgoVec *target)
{
    struct { EgoMoveVec *obj; EgoNode *parent; EgoVec *target; } m;
    m.obj = obj;
    m.parent = parent;
    m.target = target;
    EgoMoveVec_init(&m);
}

static __inline__ void call_move_vec_rebind(EgoMoveVec *obj, EgoVec *target)
{
    struct { EgoMoveVec *obj; EgoVec *target; } m;
    m.obj = obj;
    m.target = target;
    EgoMoveVec_rebind(&m);
}

static __inline__ void call_spin_ang_init(EgoSpinAng *obj, EgoNode *parent, float damping)
{
    struct { EgoSpinAng *obj; EgoNode *parent; float damping; } m;
    m.obj = obj;
    m.parent = parent;
    m.damping = damping;
    EgoSpinAng_init(&m);
}

static __inline__ void call_5278(EgoChr *chr, int bone, EgoFloat4 *out)
{
    struct { EgoChr *chr; int bone; EgoFloat4 *out; } m;
    m.chr = chr;
    m.bone = bone;
    m.out = out;
    EgoChr_get_optpos_thunk(&m);
}

static __inline__ void call_5198(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_loop_thunk(&m);
}

static __inline__ void call_target_center(void *tgts, EgoFloat4 *out, void *p7c0)
{
    struct { void *tgts; EgoFloat4 *out; void *p7c0; } m;
    m.tgts = tgts;
    m.out = out;
    m.p7c0 = p7c0;
    effect_calc_target_group_center(&m);
}

static __inline__ void call_4120(void *tgts)
{
    void *m = tgts;
    EgoTgts_free(&m);
}

void ego_regurgitate_spit_task(EgoTaskCall *task)
{
    SpitTaskWork *work = task->context;

    switch (work->state) {
    case 0:
        work->ticks = 0;
        work->state = 1;
        break;

    case 1:
        if (work->ticks >= 30) {
            work->state = 10;
        }
        break;

    case 10:
        if (work->ticks >= 45) {
            EgoMoveVec *obj1520 = &g_target_move_pos;
            EgoVec *first = &g_caster_bone_offset_pos;
            EgoStdMat *obj16D0 = &g_target_mat;
            EgoVec *obj1460 = &g_target_scale;
            EgoIVec *obj1130 = &g_caster_ang;
            EgoChr *obj1000 = &g_caster_ego_chr;

            call_move_vec_init(obj1520, &g_scene_root, first);
            call_5278(obj1000, 0xF, &obj1520->startPos);
            obj1520->accel = 0.02f;
            ego_vec_init(obj1460, &g_scene_root);
            obj1460->v.x = 0.001f;
            obj1460->v.y = 0.001f;
            obj1460->v.z = 0.001f;
            obj1460->v.w = 1.0f;
            ego_std_mat_init(obj16D0, &g_scene_root, &g_root_mat, &obj1520->base, obj1130, obj1460);
            obj16D0->order = 1;
            MsSetBindToElem(g_swallowed_ego_chr->id, -1, 0xF);
            ego_chr_set_org_mtx(g_swallowed_ego_chr, obj16D0);
            work->state++;
            work->ticks = 0;
        }
        break;

    case 11:
        g_target_scale.v.w -= 1.0f / 15.0f;
        if (work->ticks >= 15) {
            work->state = 20;
        }
        break;

    case 20: {
        EgoMoveVec *obj1520 = &g_target_move_pos;
        EgoVec *source = &g_caster_bone_pos;
        EgoVec *obj1360 = &g_caster_bone_neg_z_offset_pos;
        EgoStdMat *obj16D0 = &g_target_mat;
        EgoSpinAng *obj10E0 = &g_target_spin_ang;
        EgoIVec *obj1130 = &g_caster_ang;
        float zero;

        sceVu0CopyVector(&obj1520->startPos, &source->v);
        call_move_vec_rebind(obj1520, obj1360);
        zero = 0.0f;
        obj1520->f50 = zero;
        obj1520->speed = 0.4f;
        obj1520->accel = zero;
        call_spin_ang_init(obj10E0, &g_scene_root, 0.95f);
        obj10E0->angle[0] = obj1130->v.x;
        obj10E0->angle[1] = obj1130->v.y;
        obj10E0->angle[2] = obj1130->v.z;
        obj10E0->speed[0] = (1 - (MsRnd() & 2)) * 0x40000;
        obj10E0->speed[1] = -((1 - (MsRnd() & 2)) * 0x20000);
        obj10E0->speed[2] = (1 - (MsRnd() & 2)) * 0x10000;
        obj16D0->n1 = &obj10E0->base;
        call_5198(g_swallowed_ego_chr, 16);
        work->state++;
        work->ticks = 0;
        break;
    }

    case 21:
        g_target_scale.v.w += 0.1f;
        if (g_target_scale.v.w >= 1.0f) {
            g_target_scale.v.w = 1.0f;
        }
        if (work->ticks >= 10) {
            work->ticks = 0;
            work->state = 22;
        }
        break;

    case 22:
        if (work->ticks >= 25) {
            work->ticks = 0;
            work->state = 30;
        }
        break;

    case 30: {
        EgoVec *obj14C0 = &g_hit_part_pos_scale[0];
        void *obj0AC0 = g_target_group;
        EgoMoveVec *obj1520 = &g_target_move_pos;

        ego_vec_init(obj14C0, &g_scene_root);
        call_target_center(obj0AC0, &obj14C0->v, g_root_pos);
        sceVu0CopyVector(&obj1520->startPos, &obj1520->base.v);
        call_move_vec_rebind(obj1520, obj14C0);
        obj1520->speed = 0.4f;
        obj1520->accel = -0.001f;
        obj1520->f50 = 0.0f;
        work->state = 50;
        work->ticks = 0;
        break;
    }

    case 50:
        if (work->ticks >= 6) {
            EgoVec *obj14C0 = &g_hit_part_pos_scale[0];
            EgoNode *obj0A78 = &g_scene_root;
            EgoVec *obj14F0 = &obj14C0[1];
            EgoNdPart *obj1F10 = &g_hit_part;
            EgoStdMat *obj1AC0 = &g_hit_part_mat;

            ego_vec_init(obj14F0, obj0A78);
            obj14F0->v.x = 1.0f;
            obj14F0->v.y = 1.0f;
            obj14F0->v.z = 1.0f;
            obj14F0->v.w = 0.28f;
            ego_std_mat_init(obj1AC0, obj0A78, &g_root_mat, obj14C0, &g_root_rot, obj14F0);
            ego_part_init(obj1F10, &g_effect_root, obj1AC0, g_particle_cfg, &g_particle_heap_mgr, 2);
            ego_chr_clear_org_mtx(g_swallowed_ego_chr);
            work->state++;
            work->ticks = 0;
        }
        break;

    case 51:
        if (work->ticks >= 5) {
            MsSetDamage(g_caster_id, -5, 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 52:
        g_target_part_scale.v.w *= 0.5f;
        if (work->ticks >= 30) {
            work->state = 10000;
        }
        break;

    case 10000:
        ego_chr_restore(g_swallowed_ego_chr);
        ego_chr_detach(g_swallowed_ego_chr);
        call_4120(g_target_group);
        ego_task_unlink(task->task);
        break;
    }

    work->ticks++;
}
