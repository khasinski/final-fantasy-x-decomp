/* Effect 09217 (Breath): the task that runs the scene. The caster plays its motion and gets a particle effect and a
 * sound at bone 0x16. After 20 frames a strand shoots out to every target; when a strand reaches its target, hit
 * particles start there and the damage is applied. Then the strands fade out and the task waits for the end of the
 * caster's motion. */
#include "ffx/oef2.h"
#include "shared/ego/character/character_group.h"
#include "shared/ego/math/chr_pos2.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/particle/th.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"

typedef struct {
    EgoTask task;
    u32 state;
    float centerAlpha;          /* of the strands when they start to fade */
    float edgeAlpha;
    float fade;                 /* 1 to 0 */
    u32 pad28;
    s32 timer;
} BreathSceneWork;

typedef struct {
    EgoVec base;
    EgoFloat4 offset;
    struct Chr *chr;
    int bone;
    u8 pad48[8];
} BreathOriginPos;

/* KeThCfg of the resident program, the look and the speed of a strand */
typedef struct {
    u8 centerColor[4];
    u8 edgeColor[4];
    u8 pad08[4];
    float width;
    u8 colorSteps[8];
    u8 pad18[4];
    float widthStep;
    float stepLength;           /* 0x20 */
    float lerp;
} BreathStrandParam;

extern struct Oef2Hdr *g_effect_oef2;
extern BreathStrandParam g_breath_strand_params;
extern u8 g_breath_hit_done[4];
extern u32 g_effect_id;
extern u32 g_caster_id;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_breath_path_pool[];
extern EgoThCst g_breath_paths[8];
extern EgoThTgt g_breath_path_targets[8];
extern EgoTgts g_target_group;
extern EgoChrAng g_caster_ang;
extern EgoChrPos2 g_target_positions[8];
extern BreathOriginPos g_breath_origin_pos;
extern EgoVec g_origin_part_scale;
extern EgoVec g_hit_part_scales[8];
extern EgoStdMat g_origin_part_mat;
extern EgoStdMat g_hit_part_mats[8];
extern EgoNdPart g_origin_part;
extern EgoNdPart g_hit_parts[8];
extern EgoSe g_breath_ses[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoThTgt_init_with_aux(void *);
extern void EgoThCst_get_flag_800(void *);

static __inline__ void ego_tgts_init(EgoTgts *group, EgoNode *parent, u32 sourceId, u32 context, u8 flags)
{
    struct { EgoTgts *group; EgoNode *parent; u32 sourceId; u32 context; u8 flags; } m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void breath_origin_pos_init(BreathOriginPos *pos, EgoNode *parent, Chr *chr, int bone)
{
    struct { BreathOriginPos *pos; EgoNode *parent; Chr *chr; int bone; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void ego_chr_pos2_init(EgoChrPos2 *pos, EgoNode *parent, EgoChr *chr)
{
    EgoChrPos2Init m;
    m.obj = pos;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void ego_th_tgt_init_mode3(EgoThTgt *tgt, EgoNode *parent, EgoChrPos2 *pos, int aux)
{
    struct { EgoThTgt *tgt; EgoNode *parent; EgoChrPos2 *pos; int aux; } m;
    m.tgt = tgt;
    pos->mode = 3;
    m.pos = pos;
    m.parent = parent;
    m.aux = aux;
    EgoThTgt_init_with_aux(&m);
}

static __inline__ void ego_th_cst_init(EgoThCst *cst, EgoNode *parent, EgoThTgt *tgt,
                                       BreathOriginPos *src, void *resHd, BreathStrandParam *param, EgoChrAng *ang)
{
    struct {
        EgoThCst *cst;
        EgoNode *parent;
        EgoThTgt *tgt;
        BreathOriginPos *src;
        void *resHd;
        BreathStrandParam *param;
        EgoChrAng *ang;
    } m;
    m.cst = cst;
    m.parent = parent;
    m.tgt = tgt;
    m.src = src;
    m.resHd = resHd;
    m.param = param;
    m.ang = ang;
    EgoThCst_init(&m);
}

void ego_breath_scene_task(EgoTaskCall *call)
{
    BreathSceneWork *work = call->context;

    switch (work->state) {
    case 0:
        ego_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        work->state = 10;
        /* fall through */

    case 10:
        MsEffectSetMotion(g_caster_id, 0xC2);
        work->timer = 0;
        work->state++;
        /* fall through */

    case 11: {
        EgoStdMat *originMat;
        EgoVec *originScale;
        EgoNdPart *originPart;
        BreathOriginPos *originPos;
        EgoChrAng *casterAng;
        if (work->timer < 5) {
            break;
        }
        originMat = &g_origin_part_mat;
        originScale = &g_origin_part_scale;
        originPart = &g_origin_part;
        originPos = &g_breath_origin_pos;
        casterAng = &g_caster_ang;
        breath_origin_pos_init(originPos, &g_scene_root, MsGetChrHandle(g_caster_id), 0x16);

        originPos->offset.z = -1.0f;
        ego_chr_ang_init(casterAng, &g_scene_root);

        casterAng->chrId = (u8)g_caster_id;
        ego_vec_init(originScale, &g_scene_root);

        originScale->v.x = 1.0f;
        originScale->v.y = 1.0f;
        originScale->v.z = 1.0f;
        originScale->v.w = 0.3f;

        ego_std_mat_init(originMat, &g_scene_root, &g_root_mat, &originPos->base, &casterAng->base, originScale);

        originMat->order = 1;
        ego_part_init(originPart, &g_effect_root, originMat, g_particle_cfg, &g_particle_heap_mgr, 0);

        ego_se_init(&g_breath_ses[0], &g_scene_root, &g_root_mat, &originPos->base, g_effect_oef2, 0);
        ego_se_start(&g_breath_ses[0], 0);

        work->timer = 0;
        work->state = 20;
        break;
    }

    case 20:
        if (work->timer >= 20) {
            void *strandRes = g_breath_path_pool;
            EgoThCst *cst = g_breath_paths;
            EgoThTgt *tgt = g_breath_path_targets;
            EgoTgts *list = &g_target_group;
            EgoChrPos2 *pos = g_target_positions;
            BreathOriginPos *originPos = &g_breath_origin_pos;
            BreathStrandParam *strandParam = &g_breath_strand_params;
            EgoChrAng *casterAng = &g_caster_ang;
            s32 i;

            KeThResHd_Init(strandRes, 6, 0x60);
            for (i = 0; i < list->count; i++) {
                ego_chr_pos2_init(pos, &g_scene_root, &list->slots[i].character);
                ego_th_tgt_init_mode3(tgt, &g_scene_root, pos, 0);
                pos++;
                tgt->homingRadius = 15.0f;
                tgt->homingGain = 1.0f;
                tgt->arrivalRadius = 6.0f;
                ego_th_cst_init(cst, &g_scene_root, tgt, originPos, strandRes, strandParam, casterAng);
                tgt++;
                cst->paths.flags |= 0x10;
                cst->flags |= 0x01;
                cst++;
            }
            ego_se_init(&g_breath_ses[1], &g_scene_root, &g_root_mat, &originPos->base, g_effect_oef2, 1);
            ego_se_start(&g_breath_ses[1], 0);
            work->timer = 0;
            work->state++;
        }
        break;

    case 21: {
        s32 j;
        EgoTgts *list;
        u8 *flag;
        BreathStrandParam *strandParam;

        if (work->timer >= 15) {
            work->state = 30;
            break;
        }
        list = &g_target_group;
        strandParam = &g_breath_strand_params;
        flag = g_breath_hit_done;
        for (j = 0; j < list->count; flag++, j++) {
            if (*flag == 0) {
                struct { EgoThCst *cst; u32 out; } query;
                query.cst = &g_breath_paths[j];
                EgoThCst_get_flag_800(&query);
                if (query.out != 0) {
                    EgoVec *hitScale = &g_hit_part_scales[j];
                    EgoStdMat *hitMat = &g_hit_part_mats[j];
                    EgoNdPart *part = &g_hit_parts[j];
                    EgoChrPos2 *targetPos = &g_target_positions[j];
                    ego_vec_init(hitScale, &g_scene_root);
                    hitScale->v.x = 1.0f;
                    hitScale->v.y = 1.0f;
                    hitScale->v.z = 1.0f;
                    hitScale->v.w = 1.3f;
                    ego_std_mat_init(hitMat, &g_scene_root, &g_root_mat, &targetPos->base, &g_root_rot, hitScale);
                    hitMat->order = 1;
                    ego_part_init(part, &g_effect_root, hitMat, g_particle_cfg, &g_particle_heap_mgr, 1);
                    MsSetDamage(g_effect_id, targetPos->chr->id, 0);
                    *flag = 1;
                }
            }
        }
        if (strandParam->lerp < 0.8f) {
            strandParam->lerp *= 1.2f;
            if (strandParam->lerp > 0.8f) {
                strandParam->lerp = 0.8f;
            }
        }
        break;
    }

    case 30:
        work->centerAlpha = (float)g_breath_strand_params.centerColor[3];
        work->edgeAlpha = (float)g_breath_strand_params.edgeColor[3];
        work->fade = 1.0f;
        work->state = 31;
        /* fall through */

    case 31: {
        BreathStrandParam *strandParam = &g_breath_strand_params;
        if (work->fade != 0.0f) {
            work->fade -= 0.15f;
            if (work->fade < 0.0f) {
                work->fade = 0.0f;
            }
            strandParam->centerColor[3] = (s32)(work->centerAlpha * work->fade);
            strandParam->edgeColor[3] = (s32)(work->edgeAlpha * work->fade);
        } else {
            work->state = 10000;
        }
        break;
    }

    case 10000:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(call->task);
        }
        break;
    }

    work->timer++;
}
