#include "ffx/oef2.h"
#include "p6_character_group.h"
#include "ego_init.h"
#include "ovl_resident.h"
/* PAL 0x01B01F48: effect state machine (particle setup, fades, target messages). */

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} SwallowPullWork;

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

extern void MsSetBindToElem(s32 a0, s32 a1, s32 a2);
extern void MsEffectSetSpeed(s32 a0, s32 a1);

extern void EgoMoveVec_rebind(void *msg);
extern void EgoMoveVec_init(void *msg);
extern void EgoSpinAng_init(void *msg);
extern void EgoTgts_cleanup_simple(void *msg);
extern void EgoTgts_detach_all(void *msg);
extern void EgoChr_play_motion_loop_thunk(void *msg);
extern void func_01B044F0(void *msg);
extern void EgoOptpos_init(void *msg);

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

static __inline__ void call_44f0(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B044F0(&m);
}

static __inline__ void call_4480(EgoChr *chr, int motion)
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

void ego_swallow_pull_task(EgoTaskCall *a0)
{
    SwallowPullWork *fp = a0->context;
    EgoChr *tgt = &g_target_group.slots[0].character;

    switch (fp->state) {
    case 0:
        fp->timer = 0;
        fp->state++;
        break;

    case 1:
        if (fp->timer >= 30) {
            fp->state = 10;
        }
        break;

    case 10:
        fp->state = 11;
    /* fallthrough */

    case 11:
        if (fp->timer >= 45) {
            EgoMoveVec *s1340 = &g_target_move_pos;
            EgoVec *s11e0 = &g_caster_bone_pos;
            EgoStdMat *s14f0 = &g_target_mat;
            EgoVec *s12e0 = &g_target_scale;
            EgoIVec *s0fb0 = &g_caster_ofs_ang;

            call_move_vec_init(s1340, &g_scene_root, s11e0);
            call_44f0(tgt, &s1340->startPos);
            s1340->accel = 0.0005f;
            ego_vec_init(s12e0, &g_scene_root);
            s12e0->v.x = 0.001f;
            s12e0->v.y = 0.001f;
            s12e0->v.z = 0.001f;
            s12e0->v.w = 1.0f;
            ego_std_mat_init(s14f0, &g_scene_root, &g_root_mat, &s1340->base, s0fb0, s12e0);
            s14f0->order = 1;
            ego_chr_set_org_mtx(tgt, s14f0);
            call_4480(tgt, 0x51);
            MsEffectSetMotion(tgt->id, 0x51);
            MsEffectSetSpeed(tgt->id, 0x200);
            s1340->f50 = 0.000005f;
            fp->state++;
            fp->timer = 0;
        }
        break;

    case 12:
        if (fp->timer >= 90) {
            MsEffectSetSpeed(tgt->id, 0x300);
            g_target_move_pos.f50 = 0.00008f;
            fp->state++;
            fp->timer = 0;
        }
        break;

    case 13:
        g_target_scale.v.w -= 1.0f / 60.0f;
        if (fp->timer >= 30) {
            fp->state = 20;
        }
        break;

    case 20: {
        EgoVec *s1230 = &g_caster_optpos;
        EgoNode *s988 = &g_scene_root;
        EgoMoveVec *s1340 = &g_target_move_pos;
        EgoVec *s1270 = &g_caster_bone_offset_pos;
        EgoStdMat *s14f0 = &g_target_mat;
        EgoSpinAng *s0ff0 = &g_target_spin_ang;
        EgoIVec *s1040 = &g_caster_ang;
        float z;
        s32 r;

        call_optpos_init(s1230, s988, g_caster_chr, 0xF);
        sceVu0CopyVector(&s1340->startPos, &s1270->v);
        call_move_vec_rebind(s1340, s1230);
        z = 0.0f;
        s1340->f50 = z;
        s1340->speed = 0.4f;
        s1340->accel = z;
        call_spin_ang_init(s0ff0, s988, 0.95f);
        s0ff0->angle[0] = s1040->v.x;
        s0ff0->angle[1] = s1040->v.y;
        s0ff0->angle[2] = s1040->v.z;
        s0ff0->speed[0] = (1 - (MsRnd() & 2)) << 16;
        s0ff0->speed[1] = -((1 - (MsRnd() & 2)) << 15);
        r = MsRnd() & 2;
        s14f0->n1 = &s0ff0->base;
        s0ff0->speed[2] = (1 - r) << 14;
        call_4480(tgt, 0x10);
        fp->state++;
        fp->timer = 0;
        break;
    }

    case 21:
        g_target_scale.v.w += 0.1f;
        if (g_target_scale.v.w >= 1.0f) {
            g_target_scale.v.w = 1.0f;
        }
        if (fp->timer >= 10) {
            fp->timer = 0;
            fp->state = 22;
        }
        break;

    case 22:
        if (fp->timer >= 50) {
            ego_chr_clear_org_mtx(tgt);
            fp->timer = 0;
            fp->state = 10000;
        }
        break;

    case 10000:
        MsSetBindToElem(g_target_ids, g_caster_id, 15);
        call_tgts_detach_all(&g_target_group);
        call_tgts_cleanup_simple(&g_target_group);
        ego_task_unlink(a0->task);
        break;
    }

    fp->timer++;
}
