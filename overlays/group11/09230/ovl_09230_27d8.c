/* Effect 09230 (Blast Punch): Task that runs the scene, started by the container's init. 24 frames after the start it
 * takes over one bone of the caster (0x63), and that part of the model flies spinning to the target. On arrival it
 * starts the hit particle and applies the damage. When the caster's motion is over, the part spins back into its
 * place on the caster. The flight and the bone override are the Ego nodes in the other files. */
#include "ffx/oef2.h"
#include "ego_init.h"
#include "ego_objects.h"
#include "ego_tgts.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x10];
    s32 timer;
} BlastPunchScene;

typedef struct {
    EgoVec base;
    u8 pad30[0x14];
    u8 mode;
    u8 pad45[0xB];
} ChrPos1050;

typedef struct {
    EgoVec base;
    EgoFloat4 targetPos;
    u8 pad40[0x21];
    u8 arrived;
    u8 pad62[0xE];
} GoTgt11C0;

typedef struct {
    EgoIVec base;
    s32 w30;
    s32 pad34;
    s32 w38;
    s32 w3C;
    u8 pad40[0x10];
} SpinVec1290;

typedef struct {
    EgoNode node;
    u8 pad1C[0x1C];
    s32 w38;
    u8 pad3C[8];
    float f44;
    float f48;
    float f4C;
} LookAng1330;

typedef struct {
    EgoStdMat base;
    u8 pad150[0xA4];
    s32 w1F4;
    u8 pad1F8[0x18];
} OvrMat1A30;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_effect_id;
extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoSe g_fist_launch_se[3];
extern EgoTgts g_target_group;
extern EgoBonePos D_01B01000;
extern ChrPos1050 D_01B01050;
extern EgoVec g_fist_bone_vecs[6];
extern GoTgt11C0 g_fist_flight;
extern EgoIVec g_fist_bone_rot[2];
extern SpinVec1290 g_fist_spins[2];
extern LookAng1330 D_01B01330;
extern EgoStdMat g_fist_flight_part_mat[3];
extern EgoBoneMat g_fist_bone_mat;
extern EgoStdMat g_fist_bone_mat_copy;
extern OvrMat1A30 g_fist_override_mat;
extern EgoNdPart g_arm_parts[2];
extern EgoNdPart g_fist_flight_part;
extern EgoNdPart g_hit_part;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void Ch_CalcElement(Chr *);
extern void MsEffectEndMotion(s32, s32);
extern void EgoSpinVec_init(void *);
extern void EgoFixMat_init(void *);
extern void EgoFixMat_copy_from(void *);
extern void EgoOvrMat_init(void *);
extern void EgoOvrMat_cleanup(void *);
extern void EgoLookAng_init(void *);
extern void EgoGoTgt_init(void *);
extern void EgoChrPos2_init(void *);

static __inline__ void call_fix_mat_init(EgoStdMat *mat, EgoNode *parent, EgoStdMat *src)
{
    struct { EgoStdMat *mat; EgoNode *parent; EgoStdMat *src; } m;
    m.mat = mat;
    m.parent = parent;
    m.src = src;
    EgoFixMat_init(&m);
}

static __inline__ void call_fix_mat_copy_from(EgoStdMat *mat, EgoStdMat *src)
{
    struct { EgoStdMat *mat; EgoStdMat *src; } m;
    m.src = src;
    m.mat = mat;
    EgoFixMat_copy_from(&m);
}

static __inline__ void call_go_tgt_init(GoTgt11C0 *obj, EgoNode *parent, EgoChr *target, float speed, float accel)
{
    struct { GoTgt11C0 *obj; EgoNode *parent; EgoChr *target; float speed; float accel; } m;
    m.obj = obj;
    m.parent = parent;
    m.target = target;
    m.speed = speed;
    m.accel = accel;
    EgoGoTgt_init(&m);
}

static __inline__ void call_spin_vec_init(SpinVec1290 *obj, EgoNode *parent)
{
    struct { SpinVec1290 *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoSpinVec_init(&m);
}

static __inline__ void call_ovr_mat_init(OvrMat1A30 *mat, EgoNode *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scale,
                                         Chr *chr, int bone, int mode)
{
    struct {
        OvrMat1A30 *mat;
        EgoNode *parent;
        EgoVec *pos;
        EgoIVec *rot;
        EgoVec *scale;
        Chr *chr;
        int bone;
        int mode;
    } m;
    m.mat = mat;
    m.parent = parent;
    m.pos = pos;
    m.rot = rot;
    m.scale = scale;
    m.chr = chr;
    m.bone = bone;
    m.mode = mode;
    EgoOvrMat_init(&m);
}

static __inline__ void call_ovr_mat_cleanup(OvrMat1A30 *mat)
{
    OvrMat1A30 *m = mat;
    EgoOvrMat_cleanup(&m);
}

static __inline__ void call_bone_pos_init(EgoBonePos *pos, EgoNode *parent, Chr *chr, int bone)
{
    struct { EgoBonePos *pos; EgoNode *parent; Chr *chr; int bone; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void call_chr_pos_init(ChrPos1050 *pos, EgoNode *parent, EgoChr *chr)
{
    struct { ChrPos1050 *pos; EgoNode *parent; EgoChr *chr; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void call_look_ang_init(LookAng1330 *ang, EgoIVec *rot, ChrPos1050 *from, EgoBonePos *to)
{
    struct { LookAng1330 *ang; EgoIVec *rot; ChrPos1050 *from; EgoBonePos *to; } m;
    m.ang = ang;
    m.rot = rot;
    m.from = from;
    m.to = to;
    EgoLookAng_init(&m);
}

void blast_punch_scene_task(EgoTaskCall *ctx)
{
    BlastPunchScene *st = ctx->context;

again:
    switch (st->state) {
    case 0:
        ego_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        st->state = 10;
        /* fallthrough */

    case 10: {
        EgoVec *scale = &g_fist_bone_vecs[0];
        EgoVec *pos = &g_fist_bone_vecs[1];
        EgoBoneMat *boneMat = &g_fist_bone_mat;
        EgoIVec *rot = &g_fist_bone_rot[0];
        EgoNdPart *part = &g_arm_parts[0];

        ego_vec_init(pos, &g_scene_root);
        pos->v.z = 0.0f;
        pos->v.x = 1500.0f;
        pos->v.y = 0.0f;
        pos->v.w = 1.0f;
        ego_vec_init(scale, &g_scene_root);
        scale->v.x = 1.0f;
        scale->v.y = 1.0f;
        scale->v.z = 1.0f;
        scale->v.w = 0.03f;
        ego_ivec_init(rot, &g_scene_root);
        rot->v.x = 0;
        rot->v.y = -0x4000;
        rot->v.z = 0;
        ego_bone_mat_init(boneMat, &g_scene_root, pos, rot, scale);
        boneMat->base.order = 1;
        boneMat->chr = MsGetChrHandle(g_caster_id);
        boneMat->bone = 0x63;
        ego_part_init(part, &g_effect_root, &boneMat->base, g_particle_cfg, &g_particle_heap_mgr, 0);
        ego_se_init(&g_fist_launch_se[1], &g_scene_root, &boneMat->base, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_fist_launch_se[1], 0);
        st->timer = 0;
        st->state++;
        break;
    }

    case 11:
        if (st->timer >= 24) {
            GoTgt11C0 *goTgt = &g_fist_flight;
            EgoBoneMat *boneMat = &g_fist_bone_mat;
            EgoStdMat *fixMat = &g_fist_bone_mat_copy;
            EgoNdPart *part1;
            EgoNdPart *part0;

            MsEffectSetMotion(g_caster_id, 0xBA);
            part1 = &g_arm_parts[1];
            call_fix_mat_init(fixMat, &g_scene_root, &boneMat->base);
            part0 = &g_arm_parts[0];
            ego_part_init(part1, &g_effect_root, fixMat, g_particle_cfg, &g_particle_heap_mgr, 3);
            part0->transform = fixMat;
            {
                EgoTgts *tgts = &g_target_group;
                EgoVec *scale = &g_fist_bone_vecs[2];
                SpinVec1290 *spin1 = &g_fist_spins[1];
                SpinVec1290 *spin0 = &g_fist_spins[0];
                EgoStdMat *mat = &g_fist_flight_part_mat[0];
                OvrMat1A30 *ovrMat = &g_fist_override_mat;
                EgoNdPart *part2 = &g_fist_flight_part;

                call_go_tgt_init(goTgt, &g_scene_root, &tgts->chrs[0], 10.0f, 0.5f);
                sceVu0CopyVector(&goTgt->targetPos, &boneMat->base.mA0[3]);
                call_spin_vec_init(spin0, &g_scene_root);
                spin0->w30 = 0x1555;
                call_ovr_mat_init(ovrMat, &g_scene_root, &goTgt->base, &spin0->base, &g_ego_unit_scale,
                                  MsGetChrHandle(g_caster_id), 0x63, 0);
                ovrMat->base.order = 1;
                ego_vec_init(scale, &g_scene_root);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = 0.05f;
                call_spin_vec_init(spin1, &g_scene_root);
                spin1->base.v.y = -0x4000;
                spin1->w38 = spin0->w30;
                ego_std_mat_init(mat, &g_scene_root, &ovrMat->base, &g_root_pos, &spin1->base, scale);
                ego_part_init(part2, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 2);
                ego_se_init(&g_fist_launch_se[0], &g_scene_root, fixMat, &g_root_pos, g_effect_oef2, 2);
                ego_se_start(&g_fist_launch_se[0], 0);
            }
            st->state = 20;
        }
        break;

    case 20:
        if (g_fist_flight.arrived) {
            EgoTgts *tgts = &g_target_group;
            LookAng1330 *lookAng = &D_01B01330;
            EgoIVec *rot = &g_fist_bone_rot[1];
            EgoStdMat *mat = &g_fist_flight_part_mat[1];
            EgoVec *scale = &g_fist_bone_vecs[3];
            ChrPos1050 *chrPos = &D_01B01050;
            EgoBonePos *bonePos = &D_01B01000;
            EgoNdPart *part = &g_hit_part;

            call_bone_pos_init(bonePos, &g_scene_root, MsGetChrHandle(g_caster_id), 0x63);
            call_chr_pos_init(chrPos, &g_scene_root, &tgts->chrs[0]);
            chrPos->mode = 3;
            ego_ivec_init(rot, &g_scene_root);
            call_look_ang_init(lookAng, rot, chrPos, bonePos);
            lookAng->w38 = -0x4000;
            lookAng->f48 = 1.0f;
            lookAng->f4C = 1.0f;
            lookAng->f44 = 1.0f;
            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            ego_std_mat_init(mat, &g_scene_root, &g_root_mat, &chrPos->base, rot, scale);
            mat->order = 1;
            ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 1);
            MsSetDamage(g_caster_id, -5, 0);
            st->timer = 0;
            st->state++;
        }
        break;

    case 21:
        if (MsEffectCheckMotion(g_caster_id)) {
            st->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30: {
        EgoStdMat *mat = &g_fist_flight_part_mat[0];
        EgoNdPart *part = &g_fist_flight_part;
        OvrMat1A30 *ovrMat = &g_fist_override_mat;

        ego_std_mat_detach(mat);
        ego_std_mat_free(mat);
        if (!(part->flags & 4)) {
            ego_part_free(part);
        }
        ego_part_stop(part);
        ego_node_detach(&ovrMat->base.node);
        call_ovr_mat_cleanup(ovrMat);
        MsEffectEndMotion(g_caster_id, 0);
        st->timer = 0;
        st->state++;
        /* fallthrough */
    }

    case 31: {
        EgoVec *pos = &g_fist_bone_vecs[4];
        SpinVec1290 *spin = &g_fist_spins[0];
        OvrMat1A30 *ovrMat = &g_fist_override_mat;

        ego_vec_init(pos, &g_scene_root);
        pos->v.x = 0.05f;
        pos->v.y = 0.0f;
        pos->v.z = 0.012f;
        pos->v.w = 1.0f;
        Ch_CalcElement(MsGetChrHandle(g_caster_id));
        call_ovr_mat_init(ovrMat, &g_scene_root, pos, &spin->base, &g_ego_unit_scale,
                          MsGetChrHandle(g_caster_id), 0x63, 0);
        ovrMat->base.order = 1;
        ovrMat->w1F4 = 1;
        spin->base.v.x = 0xAAAB;
        spin->w30 = 0xCCC;
        spin->w3C = -0xB6;
        st->timer = 0;
        st->state++;
        break;
    }

    case 32: {
        EgoVec *pos = &g_fist_bone_vecs[4];
        if (pos->v.x <= 0.0f) {
            EgoVec *scale = &g_fist_bone_vecs[5];
            OvrMat1A30 *ovrMat = &g_fist_override_mat;
            EgoNdPart *part = &g_arm_parts[1];
            EgoStdMat *mat = &g_fist_flight_part_mat[2];
            EgoStdMat *srcMat = &g_fist_bone_mat.base;
            EgoStdMat *fixMat = &g_fist_bone_mat_copy;

            call_fix_mat_copy_from(fixMat, srcMat);
            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 5.0f;
            ego_std_mat_init(mat, &g_scene_root, fixMat, &g_root_pos, &g_root_rot, scale);
            ego_part_stop(part);
            ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 4);
            ego_node_detach(&ovrMat->base.node);
            call_ovr_mat_cleanup(ovrMat);
            ego_se_init(&g_fist_launch_se[2], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_fist_launch_se[2], 0);
            st->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        pos->v.x -= 0.005f;
        break;
    }

    case 10000:
        if (st->timer < 60) {
            break;
        }
        ego_task_unlink(ctx->task);
        break;
    }

    st->timer++;
}
