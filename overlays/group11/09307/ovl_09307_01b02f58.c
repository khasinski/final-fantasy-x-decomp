/* Effect 09307 (Regurgitate): The caster plays motion 0xBA and spits out the character it has swallowed.
 * ego_regurgitate_scene_task drives the caster, three particle parts and two sounds. The task in ovl_09307_01b027f8.c
 * frees the character from attachment point 15 of the caster, throws it spinning at the centre of the targets, starts
 * a fourth particle part there and applies the damage of all targets. */
struct Oef2Hdr;
#include "ego_init.h"
#include "ego_ofs_ivec.h"
#include "ovl_resident.h"
#include "externs.h"
#include "ego_api.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 frames; /* 0x28 */
    s32 ticks;  /* 0x2C */
} RegurgitateScene;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern void *g_root_pos_vec;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_target_group[];
extern EgoChr g_caster_ego_chr;
extern EgoOfsIVec g_caster_ofs_ang;
extern EgoChrAng g_caster_ang;
extern EgoBoneMat g_caster_bone_mat;
extern EgoVec g_caster_bone_pos;
extern EgoVec g_caster_bone_offset_pos;
extern EgoVec g_caster_bone_neg_z_offset_pos;
extern EgoVec g_scene_vecs[6];
extern EgoVec g_target_move_pos;
extern EgoStdMat g_start_part_mat;
extern EgoStdMat g_target_and_spit_part_mats[2];
extern EgoNdPart g_start_part;
extern EgoNdPart g_target_part;
extern EgoNdPart g_spit_part;
extern EgoSe g_scene_ses[2];
extern u8 g_spit_task[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float Ch_GetDataScale(Chr *);

extern void ego_regurgitate_spit_start(void *);
extern void EgoRtPos_detach_thunk(void *);
extern void EgoChr_calc_arc_height_to_pos_thunk(void *);

static __inline__ void call_rt_pos_init(EgoVec *obj, EgoNode *parent, EgoVec *vec, EgoBoneMat *mat)
{
    struct { EgoVec *obj; EgoNode *parent; EgoVec *vec; EgoBoneMat *mat; } m;
    m.obj = obj;
    m.parent = parent;
    m.vec = vec;
    m.mat = mat;
    EgoRtPos_init(&m);
}

static __inline__ void call_bone_pos_init(EgoVec *obj, EgoNode *parent, Chr *chr, int bone)
{
    struct { EgoVec *obj; EgoNode *parent; Chr *chr; int bone; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void call_ofs_ivec_init(EgoOfsIVec *obj, EgoNode *parent, EgoChrAng *ang)
{
    struct { EgoOfsIVec *obj; EgoNode *parent; EgoChrAng *ang; } m;
    m.obj = obj;
    m.parent = parent;
    m.ang = ang;
    EgoOfsIVec_init(&m);
}

static __inline__ void call_target_center(void *tgts, EgoFloat4 *out, void *origin)
{
    struct { void *tgts; EgoFloat4 *out; void *origin; } m;
    m.tgts = tgts;
    m.out = out;
    m.origin = origin;
    effect_calc_target_group_center(&m);
}

static __inline__ void call_chr_start_lerp_offset(EgoChr *chr, EgoFloat4 *vec, float speed)
{
    struct { EgoChr *chr; EgoFloat4 *vec; float speed; } m;
    m.chr = chr;
    m.vec = vec;
    m.speed = speed;
    EgoChr_start_lerp_offset_thunk(&m);
}

static __inline__ void call_rt_pos_detach(EgoVec *obj)
{
    EgoVec *m = obj;
    EgoRtPos_detach_thunk(&m);
}

void ego_regurgitate_scene_task(EgoTaskCall *task)
{
    RegurgitateScene *work = task->context;

    switch (work->state) {
    case 0: {
        EgoBoneMat *boneMat = &g_caster_bone_mat;
        EgoChrAng *casterAng = &g_caster_ang;
        EgoVec *bonePos = &g_caster_bone_pos;
        EgoOfsIVec *ofsAng = &g_caster_ofs_ang;
        EgoVec *boneOffsetPos = &g_caster_bone_offset_pos;
        EgoVec *boneOffset = &g_scene_vecs[5];
        EgoVec *boneNegZPos = &g_caster_bone_neg_z_offset_pos;
        EgoVec *boneNegZOffset;
        float scale;

        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        boneNegZOffset = &g_scene_vecs[2];
        ego_bone_mat_init(boneMat, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
        boneMat->bone = 0xC;
        boneMat->chr = g_caster_ego_chr.chr;
        ego_vec_init(boneOffset, &g_scene_root);
        boneOffset->v.x = 0.0f;
        boneOffset->v.y = 0.0f;
        boneOffset->v.z = 15.0f;
        boneOffset->v.w = 1.0f;
        call_rt_pos_init(boneOffsetPos, &g_scene_root, boneOffset, boneMat);
        call_bone_pos_init(bonePos, &g_scene_root, MsGetChrHandle(g_caster_id), 0xC);
        ego_chr_ang_init(casterAng, &g_scene_root);
        casterAng->chrId = (u8)g_caster_id;
        call_ofs_ivec_init(ofsAng, &g_scene_root, casterAng);
        ofsAng->offset[0] = 0x1555;
        ofsAng->offset[1] = 0;
        ofsAng->offset[2] = 0;
        ego_vec_init(boneNegZOffset, &g_scene_root);
        boneNegZOffset->v.x = 0.0f;
        boneNegZOffset->v.y = 0.0f;
        scale = Ch_GetDataScale((Chr *)g_caster_ego_chr.chr);
        boneNegZOffset->v.z = -15.0f / scale;
        boneNegZOffset->v.w = 1.0f;
        call_rt_pos_init(boneNegZPos, &g_scene_root, boneNegZOffset, boneMat);
        ego_regurgitate_spit_start(g_spit_task);
        work->state = 10;
    }
        /* fallthrough */

    case 10: {
        struct { EgoChr *chr; float out; EgoFloat4 *pos; s32 w0C; } m0;
        EgoFloat4 v;
        float z;
        MsEffectSetMotion(g_caster_id, 0xBA);
        call_target_center(g_target_group, &v, &g_root_pos_vec);
        m0.chr = &g_caster_ego_chr;
        m0.pos = &v;
        m0.w0C = -0x71C;
        EgoChr_calc_arc_height_to_pos_thunk(&m0);
        z = 0.0f;
        v.w = z;
        v.z = z;
        v.x = z;
        v.y = m0.out;
        call_chr_start_lerp_offset(m0.chr, &v, 0.02f);
        work->ticks = 0;
        work->state++;
    }
        /* fallthrough */

    case 11:
        if (work->ticks >= 5) {
            EgoVec *startScale = &g_scene_vecs[0];
            EgoStdMat *startMat = &g_start_part_mat;
            EgoNdPart *startPart = &g_start_part;
            EgoVec *bonePos = &g_caster_bone_pos;
            EgoOfsIVec *ofsAng = &g_caster_ofs_ang;

            ego_vec_init(startScale, &g_scene_root);
            startScale->v.x = 1.0f;
            startScale->v.y = 1.0f;
            startScale->v.z = 1.0f;
            startScale->v.w = 0.05f;
            ego_std_mat_init(startMat, &g_scene_root, &g_root_mat, bonePos, &ofsAng->rotation, startScale);
            startMat->order = 1;
            ego_part_init(startPart, &g_effect_root, startMat, g_particle_cfg, &g_particle_heap_mgr, 3);
            ego_se_init(&g_scene_ses[0], &g_scene_root, startMat, &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_scene_ses[0], 0);
            ego_se_init(&g_scene_ses[1], &g_scene_root, startMat, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_scene_ses[1], 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 12:
        if (work->ticks >= 25) {
            work->state = 60;
            work->ticks = 0;
        }
        break;

    case 60:
        if (work->ticks >= 20) {
            EgoVec *targetScale = &g_scene_vecs[1];
            EgoStdMat *targetMat = &g_target_and_spit_part_mats[0];
            EgoNdPart *targetPart = &g_target_part;
            EgoVec *boneNegZPos = &g_caster_bone_neg_z_offset_pos;

            ego_vec_init(targetScale, &g_scene_root);
            targetScale->v.x = 1.0f;
            targetScale->v.y = 1.0f;
            targetScale->v.z = 1.0f;
            targetScale->v.w = 1.0f;
            ego_std_mat_init(targetMat, &g_scene_root, &g_root_mat, boneNegZPos, &g_root_rot, targetScale);
            targetMat->order = 1;
            ego_part_init(targetPart, &g_effect_root, targetMat, g_particle_cfg, &g_particle_heap_mgr, 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 61:
        if (work->ticks >= 45) {
            EgoVec *spitScale = &g_scene_vecs[3];
            EgoStdMat *spitMat = &g_target_and_spit_part_mats[1];
            EgoNdPart *spitPart = &g_spit_part;
            EgoVec *bonePos = &g_caster_bone_pos;
            EgoOfsIVec *ofsAng = &g_caster_ofs_ang;

            ego_vec_init(spitScale, &g_scene_root);
            spitScale->v.x = 1.0f;
            spitScale->v.y = 1.0f;
            spitScale->v.z = 1.0f;
            spitScale->v.w = 0.12f;
            ego_std_mat_init(spitMat, &g_scene_root, &g_root_mat, bonePos, &ofsAng->rotation, spitScale);
            spitMat->order = 1;
            ego_part_init(spitPart, &g_effect_root, spitMat, g_particle_cfg, &g_particle_heap_mgr, 1);
            g_target_and_spit_part_mats[0].n0 = &g_target_move_pos;
            call_rt_pos_detach(&g_caster_bone_neg_z_offset_pos);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 62:
        if (work->ticks >= 12) {
            work->state = 63;
        }
        break;

    case 63:
        if (MsEffectCheckMotion(g_caster_id)) {
            MsEffectEndMotion(g_caster_id, 0);
            work->state = 10000;
        }
        break;

    case 10000:
        ego_task_unlink(task->task);
        break;
    }

    work->ticks++;
}
