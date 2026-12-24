struct Oef2Hdr;
#include "ego_init.h"
#include "p8_particle_setup.h"
#include "../../particle_tracker.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../blur_node.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_controller_state.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames; /* 0x28 */
    s32 stateFrames; /* 0x2C */
    float position[4]; /* 0x30 */
    float savedVector[4]; /* 0x40 */
} SceneController_09208;

typedef struct {
    EgoVec node;
    float translation[4];
    EgoStdMat *source;
    u8 pad44[0x0C];
} SceneTrans;

typedef struct {
    u8 pad00[0x16B0];
    float position[4];
} ScenePositionSource;

typedef union {
    EgoVec position;
    ParticleTracker tracker;
} ScenePositionEffect;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_part_bone_1;
extern s32 g_caster_part_bone_2;
extern u8 g_main_arc_path_params[];
extern u8 g_extra_arc_path_params[];
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
struct Pool;
extern struct Pool g_main_arc_pool;
extern struct Pool g_extra_arc_pool;
extern ParticleNode g_main_arc;
extern ParticleNode g_extra_arcs;
extern LinkedEffectNode g_arc_end_target;
extern LinkedEffectNode g_arc_waypoint_target;
extern ScenePositionEffect g_arc_trackers[2];
extern ScenePositionSource g_target_group;
extern EgoBoneMat g_caster_bone_mat;
extern ModelLight g_bg_light;
extern EgoVec g_target_center;
extern BlurNode g_screen_blur;
extern ColorTransition g_screen_flash;
extern EgoChr g_summoner_ego_chr;
extern EgoChr g_caster_ego_chr;
extern SceneTrans g_arc_points[2];
extern EgoVec g_scene_vecs[9];
extern EgoIVec g_scene_rots;
extern EgoStdMat g_scene_mats[6];
extern EgoNdPart g_scene_parts[6];
extern EgoSe g_scene_ses[5];
extern SceneControllerState g_caster_task;
extern SceneControllerState g_hits_task;
extern SceneControllerState g_arcs_task;
extern SceneControllerState g_camera_task;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern s32 MsGetSummonerNum(s32);
extern void sceVu0AddVector(void *, void *, void *);

extern void thors_hammer_arcs_start(void *, void *, void *, void *, void *, void *);
extern void EgoThLine_init(void *);
extern void EgoThLine_free(void *);
extern void EgoThLine_detach(void *);
extern void EgoGrpPos_init(void *);
extern void EgoThCst_init(void *);
extern void EgoThCst_free(void *);
extern void EgoThCst_detach(void *);
extern void EgoThTgt_init(void *);
extern void EgoThTgt_free(void *);
extern void EgoThTgt_detach(void *);
extern void EgdBlur2_init(void *);
extern void EgdBlur2_free(void *);
extern void EgdBlur2_detach(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void func_01B13830(void *);
extern void func_01B13DD8(void *);
extern void func_01B13EE0(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoRtPos2_init(void *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);

static __inline__ void call_bgval_init(ModelLight *obj, EgoNode *parent)
{
    struct { ModelLight *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void call_bgval_start_fade(ModelLight *obj, s32 mode, float rate)
{
    struct { ModelLight *obj; s32 mode; float rate; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_bgval_start_fade_thresh(ModelLight *obj, s32 mode, float rate, float thresh)
{
    struct { ModelLight *obj; s32 mode; float rate; float thresh; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_grp_pos_init(EgoVec *obj, EgoNode *parent, void *src)
{
    struct { EgoVec *obj; EgoNode *parent; void *src; } m;
    m.obj = obj;
    m.parent = parent;
    m.src = src;
    EgoGrpPos_init(&m);
}

static __inline__ void call_scene_trans_init(SceneTrans *obj, EgoNode *parent, EgoStdMat *source)
{
    struct { SceneTrans *obj; EgoNode *parent; EgoStdMat *source; } m;
    m.obj = obj;
    m.parent = parent;
    m.source = source;
    EgoRtPos2_init(&m);
}

static __inline__ void call_thtgt_init(LinkedEffectNode *node, EgoNode *parent, void *source, LinkedEffectNode *link)
{
    struct { LinkedEffectNode *node; EgoNode *parent; void *source; LinkedEffectNode *link; } m;
    m.node = node;
    m.parent = parent;
    m.source = source;
    m.link = link;
    EgoThTgt_init(&m);
}

static __inline__ void call_thcst_init(ParticleNode *node, EgoNode *parent, LinkedEffectNode *p4C, SceneTrans *p44,
                                       struct Pool *pool, void *p40, EgoBoneMat *p48)
{
    struct {
        ParticleNode *node;
        EgoNode *parent;
        LinkedEffectNode *p4C;
        SceneTrans *p44;
        struct Pool *pool;
        void *p40;
        EgoBoneMat *p48;
    } m;
    m.node = node;
    m.parent = parent;
    m.p4C = p4C;
    m.p44 = p44;
    m.pool = pool;
    m.p40 = p40;
    m.p48 = p48;
    EgoThCst_init(&m);
}

static __inline__ void call_thline_init(ParticleTracker *node, EgoNode *parent, ParticleNode *particle)
{
    struct { ParticleTracker *node; EgoNode *parent; ParticleNode *particle; } m;
    m.node = node;
    m.parent = parent;
    m.particle = particle;
    EgoThLine_init(&m);
}

static __inline__ void call_bone_pos(EgoChr *obj, s32 bone, float *pos)
{
    struct { EgoChr *obj; s32 bone; float *pos; } m;
    m.obj = obj;
    m.bone = bone;
    m.pos = pos;
    func_01B13830(&m);
}

static __inline__ void call_flash_init(ColorTransition *obj, EgoNode *parent)
{
    struct { ColorTransition *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void call_flash_start_fade(ColorTransition *obj, float step, s32 reps)
{
    struct { ColorTransition *obj; float step; s32 reps; } m;
    m.obj = obj;
    m.step = step;
    m.reps = reps;
    EgoFlash_start_fade(&m);
}

static __inline__ void call_flash_start_fade_detach(ColorTransition *obj, float step, s32 reps)
{
    struct { ColorTransition *obj; float step; s32 reps; } m;
    m.obj = obj;
    m.step = step;
    m.reps = reps;
    EgoFlash_start_fade_and_detach(&m);
}

static __inline__ void call_blur_init(BlurNode *obj, EgoNode *parent, EgoVec *pos, EgoStdMat *transform)
{
    struct { BlurNode *obj; EgoNode *parent; EgoVec *pos; EgoStdMat *transform; } m;
    m.obj = obj;
    m.parent = parent;
    m.pos = pos;
    m.transform = transform;
    EgdBlur2_init(&m);
}

static __inline__ void call_blur_fade_start(BlurNode *obj, s32 mode, float colorRate, float scalarRate)
{
    struct { BlurNode *obj; s32 mode; float colorRate; float scalarRate; } m;
    m.obj = obj;
    m.mode = mode;
    m.colorRate = colorRate;
    m.scalarRate = scalarRate;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void call_190a8(EgoStdMat *p) { EgoStdMat *m = p; func_01B190A8(&m); }
static __inline__ void call_19000(EgoStdMat *p) { EgoStdMat *m = p; func_01B19000(&m); }
static __inline__ void call_125c0(BlurNode *p) { BlurNode *m = p; EgdBlur2_detach(&m); }
static __inline__ void call_11ff0(BlurNode *p) { BlurNode *m = p; EgdBlur2_free(&m); }
static __inline__ void call_thline_detach(ParticleTracker *p) { ParticleTracker *m = p; EgoThLine_detach(&m); }
static __inline__ void call_fd48(ParticleTracker *p) { ParticleTracker *m = p; EgoThLine_free(&m); }
static __inline__ void call_11cb8(ParticleNode *p) { ParticleNode *m = p; EgoThCst_detach(&m); }
static __inline__ void call_11ad0(ParticleNode *p) { ParticleNode *m = p; EgoThCst_free(&m); }
static __inline__ void call_thtgt_detach(LinkedEffectNode *p) { LinkedEffectNode *m = p; EgoThTgt_detach(&m); }
static __inline__ void call_11d90(LinkedEffectNode *p) { LinkedEffectNode *m = p; EgoThTgt_free(&m); }
static __inline__ void call_13ee0(EgoChr *p) { EgoChr *m = p; func_01B13EE0(&m); }
static __inline__ void call_13dd8(EgoChr *p) { EgoChr *m = p; func_01B13DD8(&m); }

void thors_hammer_scene_task(EgoTaskCall *arg)
{
    u8 pad00[0x50];
    EgoVec *center = &g_scene_vecs[4];
    EgoVec *particleScale = center + 3;
    EgoStdMat *particleTransform2 = &g_scene_mats[2];
    EgoStdMat *particleTransform3 = &g_scene_mats[3];
    EgoStdMat *particleTransform4 = &g_scene_mats[4];
    EgoNdPart *particleObject0 = &g_scene_parts[0];
    EgoNdPart *particleObject1 = &g_scene_parts[1];
    EgoNdPart *particleObject2 = &g_scene_parts[2];
    EgoNdPart *particleObject4 = &g_scene_parts[4];
    EgoVec *scaleNode0 = &g_scene_vecs[0];
    EgoVec *scaleNode1 = &g_scene_vecs[1];
    EgoVec *copiedPosition = &g_scene_vecs[2];
    EgoVec *scaleNode3 = &g_scene_vecs[3];
    EgoVec *vectorNode1 = &g_scene_vecs[5];
    EgoVec *node91a0 = &g_scene_vecs[6];
    EgoVec *node9200 = &g_scene_vecs[8];
    SceneTrans *translation0 = &g_arc_points[0];
    SceneTrans *translation1 = &g_arc_points[1];
    ScenePositionEffect *positionEffect0 = &g_arc_trackers[0];
    ScenePositionEffect *positionEffect1 = &g_arc_trackers[1];
    EgoVec *node8c00 = &g_target_center;
    EgoBoneMat *characterTransform = &g_caster_bone_mat;
    LinkedEffectNode *linked0 = &g_arc_end_target;
    LinkedEffectNode *linked1 = &g_arc_waypoint_target;
    ParticleNode *particle0 = &g_main_arc;
    ParticleNode *particle1 = &g_extra_arcs;
    struct Pool *pool0 = &g_main_arc_pool;
    struct Pool *pool1 = &g_extra_arc_pool;
    EgoNdPart *particleObject3 = &g_scene_parts[3];
    EgoNdPart *particleObject5 = &g_scene_parts[5];
    EgoStdMat *particleTransform0 = &g_scene_mats[0];
    EgoStdMat *particleTransform1 = &g_scene_mats[1];
    EgoStdMat *particleTransform5 = &g_scene_mats[5];
    EgoChr *chr8ea0 = &g_caster_ego_chr;
    BlurNode *blur = &g_screen_blur;
    EgoIVec *rotation = &g_scene_rots;
    ScenePositionSource *source7240 = &g_target_group;
    u8 *path0 = g_main_arc_path_params;
    u8 *path1 = g_extra_arc_path_params;
    ModelLight *lighting = &g_bg_light;
    EgoChr *sceneCharacter = &g_summoner_ego_chr;
    ColorTransition *color = &g_screen_flash;
    SceneController_09208 *object = arg->context;

dispatch:
    switch (object->state) {
    case 0: {
        float *position;
        float *effectVector;
        if (MsGetSummonerNum(g_caster_id) == 0xFF) {
            ego_chr_init(sceneCharacter, &g_scene_root, 1, 0);
        } else {
            ego_chr_init(sceneCharacter, &g_scene_root, MsGetSummonerNum(g_caster_id), 0);
        }
        position = object->position;
        effectVector = source7240->position;
        call_bgval_init(lighting, &g_effect_root);
        lighting->factors[3] = 0.3f;
        lighting->factors[2] = 0.3f;
        lighting->factors[1] = 0.3f;
        lighting->factors[0] = 0.3f;
        lighting->color[2] = 0.3f;
        lighting->color[1] = 0.3f;
        lighting->color[0] = 0.3f;
        call_bgval_start_fade(lighting, 0, 0.02f);

        {
            float adjusted[4];
            float offset[4];
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            offset[3] = 0.0f;
            MsGetChrPos(g_target_ids, position);
            sceVu0CopyVector(object->savedVector, effectVector);
            if (MsGetBattleScene() == 0x01590000) {
                offset[2] += 80.0f;
                sceVu0AddVector(adjusted, position, offset);
                MsSetChrPos(g_target_ids, adjusted);
                sceVu0AddVector(effectVector, effectVector, offset);
            }
        }

        call_grp_pos_init(node8c00, &g_scene_root, source7240);
        ego_bone_mat_init(characterTransform, &g_scene_root, &g_root_pos, rotation, &g_ego_unit_scale);
        characterTransform->chr = chr8ea0->chr;
        characterTransform->bone = 114;

        call_scene_trans_init(translation0, &g_scene_root, &characterTransform->base);
        translation0->translation[0] = -0.05f;
        translation0->translation[1] = 3.8f;
        translation0->translation[2] = -0.1f;

        call_scene_trans_init(translation1, &g_scene_root, &characterTransform->base);
        translation1->translation[0] = -0.55f;
        translation1->translation[1] = 15.0f;
        translation1->translation[2] = -0.1f;

        call_thtgt_init(linked0, &g_scene_root, node8c00, 0);
        call_thtgt_init(linked1, &g_scene_root, translation1, linked0);

        KeThResHd_Init(pool0, 1, 128);
        KeThResHd_Init(pool1, 4, 96);

        call_thcst_init(particle0, &g_effect_root, linked1, translation0, pool0, path0, characterTransform);
        call_thcst_init(particle1, &g_effect_root, linked1, translation0, pool1, path1, characterTransform);

        call_thline_init(&positionEffect0->tracker, &g_effect_root, particle0);
        call_thline_init(&positionEffect1->tracker, &g_effect_root, particle0);

        thors_hammer_arcs_start(&g_arcs_task, particle0, particle1, linked0, linked1, positionEffect0);

        ego_se_init(&g_scene_ses[0], &g_scene_root, &g_root_mat, center, g_effect_oef2, 0);
        ego_se_start(&g_scene_ses[0], 0);

        g_caster_task.state = 10;
        object->state = 10;
        object->stateFrames = 0;
        goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10:
        if (object->stateFrames >= 15) {
            TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, 5, 0));
            object->state++;
        }
        break;

    case 11:
        if (object->stateFrames >= 25) {
            ego_vec_init(scaleNode0, &g_scene_root);
            scaleNode0->v.x = 1.0f;
            scaleNode0->v.y = 1.0f;
            scaleNode0->v.z = 1.0f;
            scaleNode0->v.w = 0.08000000566244125f;
            ego_std_mat_init(particleTransform0, &g_scene_root, &g_root_mat, &translation0->node, rotation, scaleNode0);
            ego_part_init(particleObject0, &g_effect_root, particleTransform0, g_particle_cfg, &g_particle_heap_mgr, 5);
            object->state++;
        }
        break;

    case 12:
        if (object->stateFrames >= 53) {
            ego_vec_init(particleScale, &g_scene_root);
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.05f;
            ego_vec_init(node91a0, &g_scene_root);
            call_bone_pos(chr8ea0, g_caster_part_bone_2, &node91a0->v.x);
            node91a0->v.w = 1.0f;
            ego_std_mat_init(particleTransform4, &g_scene_root, &g_root_mat, node91a0, rotation, particleScale);
            ego_part_init(particleObject4, &g_effect_root, particleTransform4, g_particle_cfg, &g_particle_heap_mgr, 8);
            object->state++;
        }
        break;

    case 13:
        if (object->stateFrames >= 54) {
            ego_vec_init(vectorNode1, &g_scene_root);
            call_bone_pos(chr8ea0, g_caster_part_bone_1, &vectorNode1->v.x);
            vectorNode1->v.w = 1.0f;
            ego_std_mat_init(particleTransform3, &g_scene_root, &g_root_mat, vectorNode1, rotation, particleScale);
            ego_part_init(particleObject3, &g_effect_root, particleTransform3, g_particle_cfg, &g_particle_heap_mgr, 8);
            object->state = 20;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        object->stateFrames = 0;
        object->state = 21;
        /* fallthrough */
    case 21:
        if (object->stateFrames >= 15) {
            g_camera_task.state = 150;
            object->state++;
        }
        break;

    case 22:
        if (object->stateFrames >= 20) {
            ego_vec_init(scaleNode1, &g_scene_root);
            scaleNode1->v.x = 1.0f;
            scaleNode1->v.y = 1.0f;
            scaleNode1->v.z = 1.0f;
            scaleNode1->v.w = 0.03f;
            ego_std_mat_init(particleTransform1, &g_scene_root, &g_root_mat, &translation0->node, rotation, scaleNode1);
            ego_part_init(particleObject1, &g_effect_root, particleTransform1, g_particle_cfg, &g_particle_heap_mgr, 7);
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 23:
        if (object->stateFrames >= 30) {
            object->state++;
        }
        break;

    case 24:
        if (object->stateFrames >= 73) {
            object->state = 30;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        object->state = 31;
        object->stateFrames = 0;
        /* fallthrough */
    case 31:
        if (object->stateFrames >= 5) {
            g_caster_task.state = 30;
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 32:
        if (object->stateFrames >= 9) {
            call_flash_init(color, &g_effect_root);
            color->current.b = 255.0f;
            color->current.a = 128.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 0.0f;
            call_flash_start_fade(color, 1.0f / 24.0f, 1);

            ego_vec_init(copiedPosition, &g_scene_root);
            sceVu0CopyVector(&copiedPosition->v, &translation0->node.v);

            ego_vec_init(scaleNode3, &g_scene_root);
            scaleNode3->v.x = 1.0f;
            scaleNode3->v.y = 1.0f;
            scaleNode3->v.z = 1.0f;
            scaleNode3->v.w = 0.048f;
            ego_std_mat_init(particleTransform2, &g_scene_root, &g_root_mat, &translation0->node, rotation, scaleNode3);
            ego_part_init(particleObject2, &g_effect_root, particleTransform2, g_particle_cfg, &g_particle_heap_mgr, 2);

            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.4f;
            particleTransform3->n0 = &translation0->node;
            ego_part_stop(particleObject3);
            ego_part_init(particleObject3, &g_effect_root, particleTransform3, g_particle_cfg, &g_particle_heap_mgr, 9);

            ego_se_init(&g_scene_ses[1], &g_scene_root, &g_root_mat, &translation0->node, g_effect_oef2, 1);
            ego_se_start(&g_scene_ses[1], 0);

            g_arcs_task.state = 10;
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 33:
        if (object->stateFrames >= 15) {
            object->state = 40;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 40:
        ego_vec_init(node9200, &g_scene_root);
        node9200->v.x = 1.0f;
        node9200->v.y = 1.0f;
        node9200->v.z = 1.0f;
        node9200->v.w = 0.12f;
        ego_std_mat_init(particleTransform5, &g_scene_root, &g_root_mat, node8c00, rotation, node9200);
        ego_part_init(particleObject5, &g_effect_root, particleTransform5, g_particle_cfg, &g_particle_heap_mgr, 3);
        g_hits_task.state = 30;
        object->stateFrames = 0;
        object->state++;
        break;

    case 41:
        if (object->stateFrames >= 30) {
            g_camera_task.state = 200;
            object->state++;
        }
        break;

    case 42:
        if (object->stateFrames >= 50) {
            g_caster_task.state = 50;
            object->state++;
        }
        break;

    case 43:
        if (object->stateFrames >= 70) {
            g_hits_task.state = 10;
            g_camera_task.state = 180;
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 44:
        if (object->stateFrames >= 120) {
            object->state = 50;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 50:
        object->state = 51;
        /* fallthrough */
    case 51:
        TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, 5, 0));
        g_camera_task.state = 410;
        scaleNode0->v.x = 1.0f;
        scaleNode0->v.y = 1.0f;
        scaleNode0->v.z = 1.0f;
        scaleNode0->v.w = 0.0385f;
        ego_part_stop(particleObject0);
        ego_part_init(particleObject0, &g_effect_root, particleTransform0, g_particle_cfg, &g_particle_heap_mgr, 4);
        ego_se_init(&g_scene_ses[2], &g_scene_root, &g_root_mat, &translation0->node, g_effect_oef2, 2);
        ego_se_start(&g_scene_ses[2], 0);
        object->stateFrames = 0;
        object->state++;
        break;

    case 52:
        if (scaleNode3->v.w > 0.03f) {
            scaleNode3->v.w -= 0.001f;
        }
        if (object->stateFrames >= 67) {
            g_caster_task.state = 60;
            g_arcs_task.state = 30;
            g_camera_task.state = 400;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.044999998062849045f;
            particleTransform4->n0 = &positionEffect0->position;
            ego_part_stop(particleObject4);
            ego_part_init(particleObject4, &g_effect_root, particleTransform4, g_particle_cfg, &g_particle_heap_mgr, 6);
            ego_se_init(&g_scene_ses[4], &g_scene_root, &g_root_mat, &positionEffect0->position, g_effect_oef2, 5);
            ego_se_start(&g_scene_ses[4], 0);
            object->state++;
        }
        break;

    case 53:
        if (positionEffect0->tracker.flags & 1) {
            ego_part_free(particleObject4);
            ego_part_stop(particleObject4);
            call_190a8(particleTransform4);
            call_19000(particleTransform4);
            object->state = 60;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 60:
        object->state = 61;
        /* fallthrough */
    case 61:
        particleScale->v.x = 1.0f;
        particleScale->v.y = 1.0f;
        particleScale->v.z = 1.0f;
        particleScale->v.w = 0.28f;
        sceVu0CopyVector(&vectorNode1->v, &positionEffect0->position.v);
        particleTransform3->n0 = vectorNode1;
        ego_part_stop(particleObject3);
        ego_part_init(particleObject3, &g_effect_root, particleTransform3, g_particle_cfg, &g_particle_heap_mgr, 0);
        ego_se_init(&g_scene_ses[3], &g_scene_root, particleTransform3, &g_root_pos, g_effect_oef2, 3);
        ego_se_start(&g_scene_ses[3], 0);
        object->stateFrames = 0;
        object->state++;
        break;

    case 62:
        if (object->stateFrames >= 8) {
            call_blur_init(blur, &g_effect_root, vectorNode1, &g_root_mat);
            blur->fade.currentColor[2] = 64.0f;
            blur->fade.currentColor[1] = 64.0f;
            blur->fade.currentColor[0] = 64.0f;
            blur->fade.currentColor[3] = 0.0f;
            blur->fade.targetColor[2] = 128.0f;
            blur->fade.targetColor[1] = 128.0f;
            blur->fade.targetColor[0] = 128.0f;
            blur->fade.targetColor[3] = 64.0f;
            blur->fade.currentScalar = 1.0f;
            blur->fade.targetScalar = 0.9f;
            call_blur_fade_start(blur, 0, 1.0f / 29.0f, 1.0f / 29.0f);
            object->stateFrames = 0;
            object->state++;
        }
        /* fallthrough */
    case 63:
        if (object->stateFrames >= 30) {
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->current.a = 0.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 128.0f;
            call_flash_start_fade_detach(color, 1.0f / 30.0f, 1);
            object->state++;
        }
        break;

    case 64:
        if (object->stateFrames >= 58) {
            MsSetChrPos(g_target_ids, object->position);
            sceVu0CopyVector(source7240->position, object->savedVector);
            object->state = 70;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 70:
        MsEffectEndMotion(chr8ea0->id, 0);
        g_hits_task.state = 20;
        g_camera_task.state = 700;
        object->stateFrames = 0;
        object->state++;
        break;

    case 71:
        if (object->stateFrames > 0) {
            call_125c0(blur);
            call_11ff0(blur);
            ego_part_free(particleObject5);
            ego_part_stop(particleObject5);
            ego_part_free(particleObject3);
            ego_part_stop(particleObject3);
            call_thline_detach(&positionEffect0->tracker);
            call_fd48(&positionEffect0->tracker);
            call_thline_detach(&positionEffect1->tracker);
            call_fd48(&positionEffect1->tracker);
            call_11cb8(particle0);
            call_11ad0(particle0);
            call_11cb8(particle1);
            call_11ad0(particle1);
            call_thtgt_detach(linked0);
            call_11d90(linked0);
            call_thtgt_detach(linked1);
            call_11d90(linked1);
            object->state++;
        }
        break;

    case 72:
        if (object->stateFrames >= 2) {
            color->current.b = 255.0f;
            color->current.a = 128.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 0.0f;
            call_flash_start_fade_detach(color, 0.1f, 1);

            MsSetDamage(g_caster_id, -5, 0);

            lighting->factors[3] = 1.0f;
            lighting->factors[2] = 1.0f;
            lighting->factors[1] = 1.0f;
            lighting->factors[0] = 1.0f;
            lighting->color[2] = 1.0f;
            lighting->color[1] = 1.0f;
            lighting->color[0] = 1.0f;
            call_bgval_start_fade_thresh(lighting, 0, 0.02f, 1.0f);

            object->state++;
        }
        break;

    case 73:
        if (object->stateFrames >= 50) {
            object->state = 10000;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        g_caster_task.state = 10000;
        g_hits_task.state = 10000;
        g_arcs_task.state = 10000;
        g_camera_task.state = 10000;
        call_13ee0(sceneCharacter);
        call_13dd8(sceneCharacter);
        ego_task_unlink(arg->task);
        break;
    }

    object->stateFrames++;
    object->totalFrames++;
}
