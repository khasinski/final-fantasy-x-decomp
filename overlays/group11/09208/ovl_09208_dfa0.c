/* Effect 09208 (Thor's Hammer): the director of the scene. It steps through the attack by frame count and switches
 * the states of four other tasks: caster motion, hits, bolts and camera. It starts the particles, a white flash, a
 * blur and the sounds itself. The bolts run from bone 114 of the caster to the center of the targets. All targets
 * take damage at the end, then the four tasks are told to stop. */
struct Oef2Hdr;
#define TARGET_GROUP_SPECIAL_CENTER
#include "ego_objects.h"
#include "p8_particle_setup.h"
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
} ThorsHammerMoveScene;

typedef union {
    EgoVec position;
    ParticleTracker tracker;
} ScenePositionEffect;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_part_bone_1;
extern s32 g_caster_part_bone_2;
extern ParticlePathTiming g_main_arc_path_params;
extern ParticlePathTiming g_extra_arc_path_params;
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
extern TargetGroup g_target_group;
extern EgoBoneMat g_caster_bone_mat;
extern ModelLight g_bg_light;
extern EgoVec g_target_center;
extern BlurNode g_screen_blur;
extern ColorTransition g_screen_flash;
extern EgoChr g_summoner_ego_chr;
extern EgoChr g_caster_ego_chr;
extern SceneTranslation g_arc_points[2];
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
extern void func_01B13830(void *);
extern void func_01B13DD8(void *);
extern void func_01B13EE0(void *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);

static __inline__ void call_bone_pos(EgoChr *obj, s32 bone, float *pos)
{
    struct { EgoChr *obj; s32 bone; float *pos; } m;
    m.obj = obj;
    m.bone = bone;
    m.pos = pos;
    func_01B13830(&m);
}

static __inline__ void call_190a8(EgoStdMat *p) { EgoStdMat *m = p; func_01B190A8(&m); }
static __inline__ void call_19000(EgoStdMat *p) { EgoStdMat *m = p; func_01B19000(&m); }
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
    SceneTranslation *translation0 = &g_arc_points[0];
    SceneTranslation *translation1 = &g_arc_points[1];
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
    TargetGroup *source7240 = &g_target_group;
    ParticlePathTiming *path0 = &g_main_arc_path_params;
    ParticlePathTiming *path1 = &g_extra_arc_path_params;
    ModelLight *lighting = &g_bg_light;
    EgoChr *sceneCharacter = &g_summoner_ego_chr;
    ColorTransition *color = &g_screen_flash;
    ThorsHammerMoveScene *object = arg->context;

dispatch:
    switch (object->state) {
    case 0: {
        float *position;
        EgoFloat4 *effectVector;
        if (MsGetSummonerNum(g_caster_id) == 0xFF) {
            ego_chr_init(sceneCharacter, &g_scene_root, 1, 0);
        } else {
            ego_chr_init(sceneCharacter, &g_scene_root, MsGetSummonerNum(g_caster_id), 0);
        }
        position = object->position;
        effectVector = &source7240->center.v;
        ego_bg_val_init(lighting, &g_effect_root);
        lighting->factors[3] = 0.3f;
        lighting->factors[2] = 0.3f;
        lighting->factors[1] = 0.3f;
        lighting->factors[0] = 0.3f;
        lighting->color[2] = 0.3f;
        lighting->color[1] = 0.3f;
        lighting->color[0] = 0.3f;
        ego_bg_val_start_fade(lighting, 0, 0.02f);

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

        ego_grp_pos_init(node8c00, &g_scene_root, source7240);
        ego_bone_mat_init(characterTransform, &g_scene_root, &g_root_pos, rotation, &g_ego_unit_scale);
        characterTransform->chr = chr8ea0->chr;
        characterTransform->bone = 114;

        ego_rt_pos2_init(translation0, &g_scene_root, &characterTransform->base);
        translation0->translation[0] = -0.05f;
        translation0->translation[1] = 3.8f;
        translation0->translation[2] = -0.1f;

        ego_rt_pos2_init(translation1, &g_scene_root, &characterTransform->base);
        translation1->translation[0] = -0.55f;
        translation1->translation[1] = 15.0f;
        translation1->translation[2] = -0.1f;

        ego_th_tgt_init(linked0, &g_scene_root, node8c00, 0);
        ego_th_tgt_init(linked1, &g_scene_root, &translation1->node, linked0);

        KeThResHd_Init(pool0, 1, 128);
        KeThResHd_Init(pool1, 4, 96);

        ego_th_cst_init(particle0, &g_effect_root, linked1, &translation0->node, pool0, path0, characterTransform);
        ego_th_cst_init(particle1, &g_effect_root, linked1, &translation0->node, pool1, path1, characterTransform);

        ego_th_line_init(&positionEffect0->tracker, &g_effect_root, particle0);
        ego_th_line_init(&positionEffect1->tracker, &g_effect_root, particle0);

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
            TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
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
            ego_flash_init(color, &g_effect_root);
            color->current.b = 255.0f;
            color->current.a = 128.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 0.0f;
            ego_flash_start_fade(color, 1.0f / 24.0f, 1);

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
        TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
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
            ego_blur_init(blur, &g_effect_root, vectorNode1, &g_root_mat);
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
            ego_blur_start_fade(blur, 0, 1.0f / 29.0f, 1.0f / 29.0f);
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
            ego_flash_start_fade_and_detach(color, 1.0f / 30.0f, 1);
            object->state++;
        }
        break;

    case 64:
        if (object->stateFrames >= 58) {
            MsSetChrPos(g_target_ids, object->position);
            sceVu0CopyVector(&source7240->center.v, object->savedVector);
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
            ego_blur_detach(blur);
            ego_blur_free(blur);
            ego_part_free(particleObject5);
            ego_part_stop(particleObject5);
            ego_part_free(particleObject3);
            ego_part_stop(particleObject3);
            ego_th_line_detach(&positionEffect0->tracker);
            ego_th_line_free(&positionEffect0->tracker);
            ego_th_line_detach(&positionEffect1->tracker);
            ego_th_line_free(&positionEffect1->tracker);
            ego_th_cst_detach(particle0);
            ego_th_cst_free(particle0);
            ego_th_cst_detach(particle1);
            ego_th_cst_free(particle1);
            ego_th_tgt_detach(linked0);
            ego_th_tgt_free(linked0);
            ego_th_tgt_detach(linked1);
            ego_th_tgt_free(linked1);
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
            ego_flash_start_fade_and_detach(color, 0.1f, 1);

            MsSetDamage(g_caster_id, -5, 0);

            lighting->factors[3] = 1.0f;
            lighting->factors[2] = 1.0f;
            lighting->factors[1] = 1.0f;
            lighting->factors[0] = 1.0f;
            lighting->color[2] = 1.0f;
            lighting->color[1] = 1.0f;
            lighting->color[0] = 1.0f;
            ego_bg_val_start_fade_with_threshold(lighting, 0, 0.02f, 1.0f);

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
