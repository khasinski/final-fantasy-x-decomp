/* Effect 09307 (Regurgitate): The caster plays motion 0xBA and spits out the character it has swallowed.
 * ego_regurgitate_scene_task drives the caster, three particle parts and two sounds. The task in ovl_09307_01b027f8.c
 * frees the character from attachment point 15 of the caster, throws it spinning at the centre of the targets, starts
 * a fourth particle part there and applies the damage of all targets. */
struct Oef2Hdr;
#include "ego_init.h"
#include "ego_ofs_ivec.h"
#include "ovl_resident.h"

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
extern u8 g_caster_bone_pos[];
extern u8 g_caster_bone_offset_pos[];
extern u8 g_caster_bone_neg_z_offset_pos[];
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

extern Chr *MsGetChrHandle(int arg);
extern float Ch_GetDataScale(Chr *);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);

extern void ego_regurgitate_spit_start(void *);
extern void effect_calc_target_group_center(void *);
extern void EgoBonePos_init(void *);
extern void EgoRtPos_init(void *);
extern void EgoRtPos_detach_thunk(void *);
extern void EgoChrAng_init(void *);
extern void EgoOfsIVec_init(void *);
extern void EgoChr_start_lerp_offset_thunk(void *);
extern void EgoChr_calc_arc_height_to_pos_thunk(void *);

static __inline__ void call_8de0(void *obj, EgoNode *parent, EgoVec *vec, EgoBoneMat *mat)
{
    struct { void *obj; EgoNode *parent; EgoVec *vec; EgoBoneMat *mat; } m;
    m.obj = obj;
    m.parent = parent;
    m.vec = vec;
    m.mat = mat;
    EgoRtPos_init(&m);
}

static __inline__ void call_bone_pos_init(void *obj, EgoNode *parent, Chr *chr, int bone)
{
    struct { void *obj; EgoNode *parent; Chr *chr; int bone; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void call_chr_ang_init(EgoChrAng *obj, EgoNode *parent)
{
    struct { EgoChrAng *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoChrAng_init(&m);
}

static __inline__ void call_a2c8(EgoOfsIVec *obj, EgoNode *parent, EgoChrAng *ang)
{
    struct { EgoOfsIVec *obj; EgoNode *parent; EgoChrAng *ang; } m;
    m.obj = obj;
    m.parent = parent;
    m.ang = ang;
    EgoOfsIVec_init(&m);
}

static __inline__ void call_target_center(void *tgts, EgoFloat4 *out, void *p7e0)
{
    struct { void *tgts; EgoFloat4 *out; void *p7e0; } m;
    m.tgts = tgts;
    m.out = out;
    m.p7e0 = p7e0;
    effect_calc_target_group_center(&m);
}

static __inline__ void call_4f68(EgoChr *chr, EgoFloat4 *vec, float speed)
{
    struct { EgoChr *chr; EgoFloat4 *vec; float speed; } m;
    m.chr = chr;
    m.vec = vec;
    m.speed = speed;
    EgoChr_start_lerp_offset_thunk(&m);
}

static __inline__ void call_8ed8(void *obj)
{
    void *m = obj;
    EgoRtPos_detach_thunk(&m);
}

void ego_regurgitate_scene_task(EgoTaskCall *task)
{
    RegurgitateScene *work = task->context;

    switch (work->state) {
    case 0: {
        EgoBoneMat *p1170 = &g_caster_bone_mat;
        EgoChrAng *p1130 = &g_caster_ang;
        u8 *p12d0 = g_caster_bone_pos;
        EgoOfsIVec *p10a0 = &g_caster_ofs_ang;
        u8 *p1320 = g_caster_bone_offset_pos;
        EgoVec *p1490 = &g_scene_vecs[5];
        u8 *p1360 = g_caster_bone_neg_z_offset_pos;
        EgoVec *p1400;
        float scale;

        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        p1400 = &g_scene_vecs[2];
        ego_bone_mat_init(p1170, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
        p1170->bone = 0xC;
        p1170->chr = g_caster_ego_chr.chr;
        ego_vec_init(p1490, &g_scene_root);
        p1490->v.x = 0.0f;
        p1490->v.y = 0.0f;
        p1490->v.z = 15.0f;
        p1490->v.w = 1.0f;
        call_8de0(p1320, &g_scene_root, p1490, p1170);
        call_bone_pos_init(p12d0, &g_scene_root, MsGetChrHandle(g_caster_id), 0xC);
        call_chr_ang_init(p1130, &g_scene_root);
        p1130->chrId = (u8)g_caster_id;
        call_a2c8(p10a0, &g_scene_root, p1130);
        p10a0->offset[0] = 0x1555;
        p10a0->offset[1] = 0;
        p10a0->offset[2] = 0;
        ego_vec_init(p1400, &g_scene_root);
        p1400->v.x = 0.0f;
        p1400->v.y = 0.0f;
        scale = Ch_GetDataScale(g_caster_ego_chr.chr);
        p1400->v.z = -15.0f / scale;
        p1400->v.w = 1.0f;
        call_8de0(p1360, &g_scene_root, p1400, p1170);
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
        call_4f68(m0.chr, &v, 0.02f);
        work->ticks = 0;
        work->state++;
    }
        /* fallthrough */

    case 11:
        if (work->ticks >= 5) {
            EgoVec *p13A0 = &g_scene_vecs[0];
            EgoStdMat *p1580 = &g_start_part_mat;
            EgoNdPart *p1C10 = &g_start_part;
            u8 *p12D0 = g_caster_bone_pos;
            EgoOfsIVec *p10A0 = &g_caster_ofs_ang;

            ego_vec_init(p13A0, &g_scene_root);
            p13A0->v.x = 1.0f;
            p13A0->v.y = 1.0f;
            p13A0->v.z = 1.0f;
            p13A0->v.w = 0.05f;
            ego_std_mat_init(p1580, &g_scene_root, &g_root_mat, (EgoVec *)p12D0, &p10A0->rotation, p13A0);
            p1580->order = 1;
            ego_part_init(p1C10, &g_effect_root, p1580, g_particle_cfg, &g_particle_heap_mgr, 3);
            ego_se_init(&g_scene_ses[0], &g_scene_root, p1580, &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_scene_ses[0], 0);
            ego_se_init(&g_scene_ses[1], &g_scene_root, p1580, &g_root_pos, g_effect_oef2, 1);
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
            EgoVec *p13D0 = &g_scene_vecs[1];
            EgoStdMat *p1820 = &g_target_and_spit_part_mats[0];
            EgoNdPart *p1D10 = &g_target_part;
            u8 *p1360 = g_caster_bone_neg_z_offset_pos;

            ego_vec_init(p13D0, &g_scene_root);
            p13D0->v.x = 1.0f;
            p13D0->v.y = 1.0f;
            p13D0->v.z = 1.0f;
            p13D0->v.w = 1.0f;
            ego_std_mat_init(p1820, &g_scene_root, &g_root_mat, (EgoVec *)p1360, &g_root_rot, p13D0);
            p1820->order = 1;
            ego_part_init(p1D10, &g_effect_root, p1820, g_particle_cfg, &g_particle_heap_mgr, 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 61:
        if (work->ticks >= 45) {
            EgoVec *p1430 = &g_scene_vecs[3];
            EgoStdMat *p1970 = &g_target_and_spit_part_mats[1];
            EgoNdPart *p1E10 = &g_spit_part;
            u8 *p12D0 = g_caster_bone_pos;
            EgoOfsIVec *p10A0 = &g_caster_ofs_ang;

            ego_vec_init(p1430, &g_scene_root);
            p1430->v.x = 1.0f;
            p1430->v.y = 1.0f;
            p1430->v.z = 1.0f;
            p1430->v.w = 0.12f;
            ego_std_mat_init(p1970, &g_scene_root, &g_root_mat, (EgoVec *)p12D0, &p10A0->rotation, p1430);
            p1970->order = 1;
            ego_part_init(p1E10, &g_effect_root, p1970, g_particle_cfg, &g_particle_heap_mgr, 1);
            g_target_and_spit_part_mats[0].n0 = &g_target_move_pos;
            call_8ed8(g_caster_bone_neg_z_offset_pos);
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
