struct Oef2Hdr;
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "target_center.h"
#include "shared/ego/api.h"
#include "shared/ego/character/tgts.h"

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
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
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

static __inline__ void call_chr_get_optpos(EgoChr *chr, int bone, EgoFloat4 *out)
{
    struct { EgoChr *chr; int bone; EgoFloat4 *out; } m;
    m.chr = chr;
    m.bone = bone;
    m.out = out;
    EgoChr_get_optpos_thunk(&m);
}

static __inline__ void call_chr_play_motion_loop(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_loop_thunk(&m);
}

static __inline__ void call_target_center(EgoTgts *tgts, EgoFloat4 *out, EgoVec *origin)
{
    struct { EgoTgts *tgts; EgoFloat4 *out; EgoVec *origin; } m;
    m.tgts = tgts;
    m.out = out;
    m.origin = origin;
    effect_calc_target_group_center(&m);
}

static __inline__ void call_tgts_free(EgoTgts *tgts)
{
    EgoTgts *m = tgts;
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
            EgoMoveVec *movePos = &g_target_move_pos;
            EgoVec *boneOffsetPos = &g_caster_bone_offset_pos;
            EgoStdMat *targetMat = &g_target_mat;
            EgoVec *targetScale = &g_target_scale;
            EgoIVec *casterAng = &g_caster_ang;
            EgoChr *casterChr = &g_caster_ego_chr;

            call_move_vec_init(movePos, &g_scene_root, boneOffsetPos);
            call_chr_get_optpos(casterChr, 0xF, &movePos->startPos);
            movePos->accel = 0.02f;
            ego_vec_init(targetScale, &g_scene_root);
            targetScale->v.x = 0.001f;
            targetScale->v.y = 0.001f;
            targetScale->v.z = 0.001f;
            targetScale->v.w = 1.0f;
            ego_std_mat_init(targetMat, &g_scene_root, &g_root_mat, &movePos->base, casterAng, targetScale);
            targetMat->order = 1;
            MsSetBindToElem(g_swallowed_ego_chr->id, -1, 0xF);
            ego_chr_set_org_mtx(g_swallowed_ego_chr, targetMat);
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
        EgoMoveVec *movePos = &g_target_move_pos;
        EgoVec *bonePos = &g_caster_bone_pos;
        EgoVec *boneNegZPos = &g_caster_bone_neg_z_offset_pos;
        EgoStdMat *targetMat = &g_target_mat;
        EgoSpinAng *spinAng = &g_target_spin_ang;
        EgoIVec *casterAng = &g_caster_ang;
        float zero;

        sceVu0CopyVector(&movePos->startPos, &bonePos->v);
        call_move_vec_rebind(movePos, boneNegZPos);
        zero = 0.0f;
        movePos->f50 = zero;
        movePos->speed = 0.4f;
        movePos->accel = zero;
        call_spin_ang_init(spinAng, &g_scene_root, 0.95f);
        spinAng->angle[0] = casterAng->v.x;
        spinAng->angle[1] = casterAng->v.y;
        spinAng->angle[2] = casterAng->v.z;
        spinAng->speed[0] = (1 - (MsRnd() & 2)) * 0x40000;
        spinAng->speed[1] = -((1 - (MsRnd() & 2)) * 0x20000);
        spinAng->speed[2] = (1 - (MsRnd() & 2)) * 0x10000;
        targetMat->rotationNode = &spinAng->base;
        call_chr_play_motion_loop(g_swallowed_ego_chr, 16);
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
        EgoVec *hitPos = &g_hit_part_pos_scale[0];
        EgoTgts *tgts = &g_target_group;
        EgoMoveVec *movePos = &g_target_move_pos;

        ego_vec_init(hitPos, &g_scene_root);
        call_target_center(tgts, &hitPos->v, &g_root_pos);
        sceVu0CopyVector(&movePos->startPos, &movePos->base.v);
        call_move_vec_rebind(movePos, hitPos);
        movePos->speed = 0.4f;
        movePos->accel = -0.001f;
        movePos->f50 = 0.0f;
        work->state = 50;
        work->ticks = 0;
        break;
    }

    case 50:
        if (work->ticks >= 6) {
            EgoVec *hitPos = &g_hit_part_pos_scale[0];
            EgoNode *sceneRoot = &g_scene_root;
            EgoVec *hitScale = &hitPos[1];
            EgoNdPart *hitPart = &g_hit_part;
            EgoStdMat *hitMat = &g_hit_part_mat;

            ego_vec_init(hitScale, sceneRoot);
            hitScale->v.x = 1.0f;
            hitScale->v.y = 1.0f;
            hitScale->v.z = 1.0f;
            hitScale->v.w = 0.28f;
            ego_std_mat_init(hitMat, sceneRoot, &g_root_mat, hitPos, &g_root_rot, hitScale);
            ego_part_init(hitPart, &g_effect_root, hitMat, g_particle_cfg, &g_particle_heap_mgr, 2);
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
        call_tgts_free(&g_target_group);
        ego_task_unlink(task->task);
        break;
    }

    work->ticks++;
}
