#include "ffx/oef2.h"
#include "shared/ego/character/character_group.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"
#include "shared/ego/math/move_vector.h"
#include "shared/ego/math/spin_angle.h"
#include "shared/ego/paired_beams.h"
/* PAL 0x01B01F48: effect state machine (particle setup, fades, target messages). */

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} SwallowPullWork;

extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoTgts g_target_group;
extern void *g_caster_chr;
extern EgoIVec g_caster_ofs_ang;
extern EgoSpinAng g_target_spin_ang;
extern EgoIVec g_caster_ang;
extern EgoVec g_caster_bone_pos;
extern EgoVec g_caster_optpos;
extern EgoVec g_caster_bone_offset_pos;
extern EgoVec g_target_scale;
extern EgoMoveVec g_target_move_pos;
extern EgoStdMat g_target_mat;

extern void MsSetBindToElem(s32 id, s32 target_id, s32 elem);
extern void MsEffectSetSpeed(s32 id, s32 speed);

extern void EgoTgts_cleanup_simple(void *msg);
extern void EgoTgts_detach_all(void *msg);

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

static __inline__ void call_optpos_init(EgoVec *obj, EgoNode *parent, void *chr, int bone)
{
    struct { EgoVec *obj; EgoNode *parent; void *chr; int bone; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoOptpos_init(&m);
}

static __inline__ void call_chr_play_motion_loop(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_loop_thunk(&m);
}

static __inline__ void call_tgts_detach_all(EgoTgts *tgts)
{
    EgoTgts *m = tgts;
    EgoTgts_detach_all(&m);
}

static __inline__ void call_tgts_cleanup_simple(EgoTgts *tgts)
{
    EgoTgts *m = tgts;
    EgoTgts_cleanup_simple(&m);
}

void ego_swallow_pull_task(EgoTaskCall *call)
{
    SwallowPullWork *work = call->context;
    EgoChr *tgt = &g_target_group.slots[0].character;

    switch (work->state) {
    case 0:
        work->timer = 0;
        work->state++;
        break;

    case 1:
        if (work->timer >= 30) {
            work->state = 10;
        }
        break;

    case 10:
        work->state = 11;
    /* fallthrough */

    case 11:
        if (work->timer >= 45) {
            EgoMoveVec *movePos = &g_target_move_pos;
            EgoVec *bonePos = &g_caster_bone_pos;
            EgoStdMat *targetMat = &g_target_mat;
            EgoVec *targetScale = &g_target_scale;
            EgoIVec *ofsAng = &g_caster_ofs_ang;

            call_move_vec_init(movePos, &g_scene_root, bonePos);
            ego_chr_get_pos(tgt, &movePos->from);
            movePos->speed = 0.0005f;
            ego_vec_init(targetScale, &g_scene_root);
            targetScale->v.x = 0.001f;
            targetScale->v.y = 0.001f;
            targetScale->v.z = 0.001f;
            targetScale->v.w = 1.0f;
            ego_std_mat_init(targetMat, &g_scene_root, &g_root_mat, &movePos->base, ofsAng, targetScale);
            targetMat->order = 1;
            ego_chr_set_org_mtx(tgt, targetMat);
            call_chr_play_motion_loop(tgt, 0x51);
            MsEffectSetMotion(tgt->id, 0x51);
            MsEffectSetSpeed(tgt->id, 0x200);
            movePos->acceleration = 0.000005f;
            work->state++;
            work->timer = 0;
        }
        break;

    case 12:
        if (work->timer >= 90) {
            MsEffectSetSpeed(tgt->id, 0x300);
            g_target_move_pos.acceleration = 0.00008f;
            work->state++;
            work->timer = 0;
        }
        break;

    case 13:
        g_target_scale.v.w -= 1.0f / 60.0f;
        if (work->timer >= 30) {
            work->state = 20;
        }
        break;

    case 20: {
        EgoVec *optpos = &g_caster_optpos;
        EgoNode *sceneRoot = &g_scene_root;
        EgoMoveVec *movePos = &g_target_move_pos;
        EgoVec *boneOffsetPos = &g_caster_bone_offset_pos;
        EgoStdMat *targetMat = &g_target_mat;
        EgoSpinAng *spinAng = &g_target_spin_ang;
        EgoIVec *casterAng = &g_caster_ang;
        float z;
        s32 r;

        call_optpos_init(optpos, sceneRoot, g_caster_chr, 0xF);
        sceVu0CopyVector(&movePos->from, &boneOffsetPos->v);
        call_move_vec_rebind(movePos, optpos);
        z = 0.0f;
        movePos->acceleration = z;
        movePos->progress = 0.4f;
        movePos->speed = z;
        call_spin_ang_init(spinAng, sceneRoot, 0.95f);
        spinAng->angle[0] = casterAng->v.x;
        spinAng->angle[1] = casterAng->v.y;
        spinAng->angle[2] = casterAng->v.z;
        spinAng->offset[0] = (1 - (MsRnd() & 2)) << 16;
        spinAng->offset[1] = -((1 - (MsRnd() & 2)) << 15);
        r = MsRnd() & 2;
        targetMat->rotationNode = &spinAng->base;
        spinAng->offset[2] = (1 - r) << 14;
        call_chr_play_motion_loop(tgt, 0x10);
        work->state++;
        work->timer = 0;
        break;
    }

    case 21:
        g_target_scale.v.w += 0.1f;
        if (g_target_scale.v.w >= 1.0f) {
            g_target_scale.v.w = 1.0f;
        }
        if (work->timer >= 10) {
            work->timer = 0;
            work->state = 22;
        }
        break;

    case 22:
        if (work->timer >= 50) {
            ego_chr_clear_org_mtx(tgt);
            work->timer = 0;
            work->state = 10000;
        }
        break;

    case 10000:
        MsSetBindToElem(g_target_ids, g_caster_id, 15);
        call_tgts_detach_all(&g_target_group);
        call_tgts_cleanup_simple(&g_target_group);
        ego_task_unlink(call->task);
        break;
    }

    work->timer++;
}
