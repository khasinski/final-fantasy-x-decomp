/* Effect 09306 (Swallow): The caster plays motion 0xB2 and swallows its target. ego_swallow_scene_task drives the
 * caster, the particles and the sounds. It also starts a second task (ovl_09306_1f48.c) that pulls the target to the
 * caster and shrinks it to half size, then lets it grow back while it spins, and at the end binds it to attachment
 * point 15 of the caster. 09307 (Regurgitate) is the counterpart. */
struct Oef2Hdr;
#include "ego_init.h"
#include "ego_ofs_ivec.h"
#include "ovl_resident.h"
#include "ego_api.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} SwallowScene;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat D_01B00760;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern void *g_target_id;
extern EgoChr g_caster_ego_chr;
extern EgoOfsIVec g_caster_ofs_ang;
extern EgoChrAng g_caster_ang;
extern EgoBoneMat g_caster_bone_mat;
extern EgoVec g_caster_bone_pos;
extern EgoVec g_caster_bone_offset_pos;
extern EgoVec g_start_part_scale;
extern EgoVec g_caster_bone_offset;
extern EgoStdMat D_01B013A0;
extern EgoNdPart D_01B01640;
extern EgoSe g_scene_ses[2];
extern u8 g_pull_task[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void ego_swallow_pull_start(void *);
extern void EgoChr_start_return_lerp_thunk(void *);
extern void EgoChr_calc_arc_height_to_chr_thunk(void *);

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

static __inline__ void call_chr_start_lerp_offset(EgoChr *chr, EgoFloat4 *vec, float speed)
{
    struct { EgoChr *chr; EgoFloat4 *vec; float speed; } m;
    m.chr = chr;
    m.vec = vec;
    m.speed = speed;
    EgoChr_start_lerp_offset_thunk(&m);
}

static __inline__ void call_chr_start_return_lerp(EgoChr *chr, float speed)
{
    struct { EgoChr *chr; float speed; } m;
    m.chr = chr;
    m.speed = speed;
    EgoChr_start_return_lerp_thunk(&m);
}

void ego_swallow_scene_task(EgoTaskCall *task)
{
    SwallowScene *work = task->context;

    switch (work->state) {
    case 0: {
        EgoBoneMat *boneMat = &g_caster_bone_mat;
        EgoChrAng *casterAng = &g_caster_ang;
        EgoVec *bonePos = &g_caster_bone_pos;
        EgoOfsIVec *ofsAng = &g_caster_ofs_ang;
        EgoVec *boneOffsetPos = &g_caster_bone_offset_pos;
        EgoVec *boneOffset = &g_caster_bone_offset;

        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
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
        ego_swallow_pull_start(g_pull_task);
        work->state = 10;
    }
        /* fallthrough */

    case 10: {
        struct { EgoChr *chr; float out; void *pos; s32 w0C; } m0;
        EgoFloat4 v;
        float z;
        MsEffectSetMotion(g_caster_id, 0xB2);
        m0.chr = &g_caster_ego_chr;
        m0.pos = g_target_id;
        m0.w0C = -0x71C;
        EgoChr_calc_arc_height_to_chr_thunk(&m0);
        z = 0.0f;
        v.w = z;
        v.z = z;
        v.x = z;
        v.y = m0.out;
        call_chr_start_lerp_offset(m0.chr, &v, 0.02f);
        work->timer = 0;
        work->state++;
    }
        /* fallthrough */

    case 11:
        if (work->timer >= 0x19) {
            EgoVec *startScale = &g_start_part_scale;
            EgoStdMat *startMat = &D_01B013A0;
            EgoNdPart *startPart = &D_01B01640;
            EgoVec *bonePos = &g_caster_bone_pos;
            EgoOfsIVec *ofsAng = &g_caster_ofs_ang;

            ego_vec_init(startScale, &g_scene_root);
            startScale->v.x = 1.0f;
            startScale->v.y = 1.0f;
            startScale->v.z = 1.0f;
            startScale->v.w = 0.15f;
            ego_std_mat_init(startMat, &g_scene_root, &D_01B00760, bonePos, &ofsAng->rotation, startScale);
            startMat->order = 1;
            ego_part_init(startPart, &g_effect_root, startMat, g_particle_cfg, &g_particle_heap_mgr, 0);
            ego_se_init(&g_scene_ses[0], &g_scene_root, startMat, &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_scene_ses[0], 0);
            ego_se_init(&g_scene_ses[1], &g_scene_root, startMat, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_scene_ses[1], 0);
            work->timer = 0;
            work->state++;
        }
        break;

    case 12:
        if (work->timer >= 5) {
            work->timer = 0;
            work->state = 60;
        }
        break;

    case 60:
        if (work->timer >= 0x87) {
            call_chr_start_return_lerp(&g_caster_ego_chr, 0.01f);
            work->state++;
        }
        break;

    case 61:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            work->state = 10000;
        }
        break;

    case 10000:
        ego_task_unlink(task->task);
        break;
    }

    work->timer++;
}
