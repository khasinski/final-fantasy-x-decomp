/* Effect 09199 (Thor's Hammer): Main task of the scene. It steers the other tasks of the effect by setting their
 * states: caster motions, camera, lightning arcs and hits. Particles and arcs start at a bone of the caster; then the
 * targets are lifted, and a strike, a blur and a white flash follow. Last the targets fall back; group11/09199_thors_hammer/ixion_hammer_fall_update.c
 * deals the damage when each one hits the ground. */
struct Oef2Hdr;
#include "shared/ego/objects.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_node_init.h"
#include "shared/ego/camera/camera_scene.h"
#include "shared/battle/resident_api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_part_bone_1;
extern s32 g_caster_part_bone_2;
extern ParticlePathTiming g_main_arc_path_params;
extern ParticlePathTiming g_extra_arc_path_params;
extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
struct Pool;
extern struct Pool g_main_arc_pool;
extern struct Pool g_extra_arc_pool;
extern ParticleNode g_main_arc;
extern ParticleNode g_extra_arcs;
extern LinkedEffectNode g_arc_targets[2];
extern ParticleTracker g_arc_head_tracker;
extern ParticleTracker g_camera_arc_tracker;
extern EgoBoneMat g_caster_bone_mat;
extern ModelLight g_bg_light;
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
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern s32 MsGetSummonerNum(s32);

void ixion_thors_hammer_scene_task(EgoTaskCall *arg)
{
    u8 pad00[0x50];
    EgoVec *center = &g_scene_vecs[4];
    EgoVec *particleScale = center + 3;
    ModelLight *lighting = &g_bg_light;
    BlurNode *blur = &g_screen_blur;
    ColorTransition *flash = &g_screen_flash;
    EgoIVec *rotation = &g_scene_rots;
    EgoBoneMat *casterBoneMat = &g_caster_bone_mat;
    EgoChr *casterChr = &g_caster_ego_chr;
    SceneTranslation *arcPoint0 = &g_arc_points[0];
    SceneTranslation *arcPoint1 = &g_arc_points[1];
    ParticleTracker *headTracker = &g_arc_head_tracker;
    EgoVec *scaleNode0 = center - 4;
    EgoVec *scaleNode1 = &g_scene_vecs[1];
    EgoVec *copiedPos = &g_scene_vecs[2];
    EgoVec *scaleNode3 = &g_scene_vecs[3];
    EgoVec *bonePos1 = &g_scene_vecs[5];
    EgoVec *bonePos2 = &g_scene_vecs[6];
    EgoVec *targetScale = &g_scene_vecs[8];
    EgoStdMat *partMat0 = &g_scene_mats[0];
    EgoStdMat *partMat1 = &g_scene_mats[1];
    EgoNdPart *part0 = &g_scene_parts[0];
    EgoNdPart *part1 = &g_scene_parts[1];
    EgoStdMat *partMat3 = &g_scene_mats[3];
    EgoStdMat *partMat4 = &g_scene_mats[4];
    ParticleNode *mainArc = &g_main_arc;
    ParticleNode *extraArcs = &g_extra_arcs;
    LinkedEffectNode *arcEndTarget = &g_arc_targets[0];
    LinkedEffectNode *arcWaypointTarget = &g_arc_targets[1];
    ParticleTracker *cameraTracker = &g_camera_arc_tracker;
    EgoChr *summonerChr = &g_summoner_ego_chr;
    EgoStdMat *partMat2 = &g_scene_mats[2];
    EgoStdMat *partMat5 = &g_scene_mats[5];
    EgoNdPart *part2 = &g_scene_parts[2];
    EgoNdPart *part3 = &g_scene_parts[3];
    EgoNdPart *part4 = &g_scene_parts[4];
    EgoNdPart *part5 = &g_scene_parts[5];
    TargetGroup *targetGroup = &g_target_group;
    ParticlePathTiming *mainArcPath = &g_main_arc_path_params;
    ParticlePathTiming *extraArcPath = &g_extra_arc_path_params;
    struct Pool *mainPool = &g_main_arc_pool;
    struct Pool *extraPool = &g_extra_arc_pool;
    EgoGrpPos *targetCenter = &g_target_center;
    IxionScene *scene = arg->context;

retry:
    switch (scene->state) {
    case 0:
        if (MsGetSummonerNum(g_caster_id) == 0xFF) {
            ego_chr_init(summonerChr, &g_scene_root, 1, 0);
        } else {
            ego_chr_init(summonerChr, &g_scene_root, MsGetSummonerNum(g_caster_id), 0);
        }
        ego_bg_val_init(lighting, &g_effect_root);
        lighting->factors[3] = 0.3f;
        lighting->factors[2] = 0.3f;
        lighting->factors[1] = 0.3f;
        lighting->factors[0] = 0.3f;
        lighting->color[2] = 0.3f;
        lighting->color[1] = 0.3f;
        lighting->color[0] = 0.3f;
        ego_bg_val_start_fade(lighting, 0, 0.02f);

        ego_grp_pos_init(&targetCenter->position, &g_scene_root, targetGroup);
        ego_bone_mat_init(casterBoneMat, &g_scene_root, &g_root_pos, rotation, &g_ego_unit_scale);
        casterBoneMat->chr = casterChr->chr;
        casterBoneMat->bone = 114;

        ego_rt_pos2_init(arcPoint0, &g_scene_root, &casterBoneMat->base);
        arcPoint0->translation[0] = -0.05f;
        arcPoint0->translation[1] = 3.8f;
        arcPoint0->translation[2] = -0.1f;

        ego_rt_pos2_init(arcPoint1, &g_scene_root, &casterBoneMat->base);
        arcPoint1->translation[0] = -0.55f;
        arcPoint1->translation[1] = 15.0f;
        arcPoint1->translation[2] = -0.1f;

        ego_th_tgt_init(arcEndTarget, &g_scene_root, &targetCenter->position, 0);
        ego_th_tgt_init(arcWaypointTarget, &g_scene_root, &arcPoint1->node, arcEndTarget);

        KeThResHd_Init(mainPool, 1, 96);
        KeThResHd_Init(extraPool, 4, 64);

        ego_th_cst_init(mainArc, &g_effect_root, arcWaypointTarget, &arcPoint0->node, mainPool, mainArcPath, casterBoneMat);
        ego_th_cst_init(extraArcs, &g_effect_root, arcWaypointTarget, &arcPoint0->node, extraPool, extraArcPath, casterBoneMat);

        ego_th_line_init(headTracker, &g_effect_root, mainArc);
        ego_th_line_init(cameraTracker, &g_effect_root, mainArc);

        thors_hammer_arcs_start(&g_arcs_task, mainArc, extraArcs, arcEndTarget, arcWaypointTarget, headTracker);

        ego_se_init(&g_scene_ses[0], &g_scene_root, &g_root_mat.transform, center, g_effect_oef2, 0);
        ego_se_start(&g_scene_ses[0], 0);

        g_caster_task.state = 10;
        scene->state = 10;
        scene->timer = 0;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        if (scene->timer >= 15) {
            TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
            scene->state++;
        }
        break;

    case 11:
        if (scene->timer >= 25) {
            ego_vec_init(scaleNode0, &g_scene_root);
            scaleNode0->v.x = 1.0f;
            scaleNode0->v.y = 1.0f;
            scaleNode0->v.z = 1.0f;
            scaleNode0->v.w = 0.08000000566244125f;
            ego_std_mat_init(partMat0, &g_scene_root, &g_root_mat.transform, &arcPoint0->node, rotation, scaleNode0);
            ego_part_init(part0, &g_effect_root, partMat0, g_particle_cfg, &g_particle_heap_mgr, 5);
            scene->state++;
        }
        break;

    case 12:
        if (scene->timer >= 53) {
            ego_vec_init(particleScale, &g_scene_root);
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.05f;
            ego_vec_init(bonePos2, &g_scene_root);
            ego_chr_get_bone_pos(casterChr, g_caster_part_bone_2, &bonePos2->v);
            bonePos2->v.w = 1.0f;
            ego_std_mat_init(partMat4, &g_scene_root, &g_root_mat.transform, bonePos2, rotation, particleScale);
            ego_part_init(part4, &g_effect_root, partMat4, g_particle_cfg, &g_particle_heap_mgr, 8);
            scene->state++;
        }
        break;

    case 13:
        if (scene->timer >= 54) {
            ego_vec_init(bonePos1, &g_scene_root);
            ego_chr_get_bone_pos(casterChr, g_caster_part_bone_1, &bonePos1->v);
            bonePos1->v.w = 1.0f;
            ego_std_mat_init(partMat3, &g_scene_root, &g_root_mat.transform, bonePos1, rotation, particleScale);
            ego_part_init(part3, &g_effect_root, partMat3, g_particle_cfg, &g_particle_heap_mgr, 8);
            scene->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        scene->timer = 0;
        scene->state = 21;
        /* fallthrough */
    case 21:
        if (scene->timer >= 15) {
            g_camera_task.state = 150;
            scene->state++;
        }
        break;

    case 22:
        if (scene->timer >= 20) {
            ego_vec_init(scaleNode1, &g_scene_root);
            scaleNode1->v.x = 1.0f;
            scaleNode1->v.y = 1.0f;
            scaleNode1->v.z = 1.0f;
            scaleNode1->v.w = 0.03f;
            ego_std_mat_init(partMat1, &g_scene_root, &g_root_mat.transform, &arcPoint0->node, rotation, scaleNode1);
            ego_part_init(part1, &g_effect_root, partMat1, g_particle_cfg, &g_particle_heap_mgr, 7);
            scene->timer = 0;
            scene->state++;
        }
        break;

    case 23:
        if (scene->timer >= 30) {
            scene->state++;
        }
        break;

    case 24:
        if (scene->timer >= 73) {
            scene->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        scene->state = 31;
        scene->timer = 0;
        /* fallthrough */
    case 31:
        if (scene->timer >= 5) {
            g_caster_task.state = 30;
            scene->timer = 0;
            scene->state++;
        }
        break;

    case 32:
        if (scene->timer >= 9) {
            ego_flash_init(flash, &g_effect_root);
            flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->current.g = 255.0f;
            flash->current.r = 255.0f;
            flash->target.b = 255.0f;
            flash->target.g = 255.0f;
            flash->target.r = 255.0f;
            flash->target.a = 0.0f;
            ego_flash_start_fade(flash, 1.0f / 24.0f, 1);

            ego_vec_init(copiedPos, &g_scene_root);
            sceVu0CopyVector(&copiedPos->v, &arcPoint0->node.v);

            ego_vec_init(scaleNode3, &g_scene_root);
            scaleNode3->v.x = 1.0f;
            scaleNode3->v.y = 1.0f;
            scaleNode3->v.z = 1.0f;
            scaleNode3->v.w = 0.048f;
            ego_std_mat_init(partMat2, &g_scene_root, &g_root_mat.transform, &arcPoint0->node, rotation, scaleNode3);
            ego_part_init(part2, &g_effect_root, partMat2, g_particle_cfg, &g_particle_heap_mgr, 2);

            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.4f;
            partMat3->positionNode = &arcPoint0->node;
            ego_part_stop(part3);
            ego_part_init(part3, &g_effect_root, partMat3, g_particle_cfg, &g_particle_heap_mgr, 9);

            ego_se_init(&g_scene_ses[1], &g_scene_root, &g_root_mat.transform, &arcPoint0->node, g_effect_oef2, 1);
            ego_se_start(&g_scene_ses[1], 0);
            g_arcs_task.state = 10;
            scene->timer = 0;
            scene->state++;
        }
        break;

    case 33:
        if (scene->timer >= 15) {
            scene->state = 40;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 40:
        ego_vec_init(targetScale, &g_scene_root);
        targetScale->v.x = 1.0f;
        targetScale->v.y = 1.0f;
        targetScale->v.z = 1.0f;
        targetScale->v.w = 0.12f;
        ego_std_mat_init(partMat5, &g_scene_root, &g_root_mat.transform, &targetCenter->position, rotation, targetScale);
        ego_part_init(part5, &g_effect_root, partMat5, g_particle_cfg, &g_particle_heap_mgr, 3);
        g_hits_task.actor.state = 30;
        scene->timer = 0;
        scene->state++;
        break;

    case 41:
        if (scene->timer >= 30) {
            g_camera_task.state = 200;
            g_hits_task.actor.state = 10;
            scene->state++;
        }
        break;

    case 42:
        if (scene->timer >= 50) {
            g_caster_task.state = 50;
            scene->state++;
        }
        break;

    case 43:
        if (scene->timer >= 70) {
            g_camera_task.state = 180;
            scene->timer = 0;
            scene->state++;
        }
        break;

    case 44:
        if (scene->timer >= 120) {
            scene->state = 50;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 50:
        scene->state = 51;
        /* fallthrough */
    case 51:
        TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
        g_camera_task.state = 410;
        scaleNode0->v.x = 1.0f;
        scaleNode0->v.y = 1.0f;
        scaleNode0->v.z = 1.0f;
        scaleNode0->v.w = 0.0385f;
        ego_part_stop(part0);
        ego_part_init(part0, &g_effect_root, partMat0, g_particle_cfg, &g_particle_heap_mgr, 4);
        ego_se_init(&g_scene_ses[2], &g_scene_root, &g_root_mat.transform, &arcPoint0->node, g_effect_oef2, 2);
        ego_se_start(&g_scene_ses[2], 0);
        scene->timer = 0;
        scene->state++;
        break;

    case 52:
        if (scaleNode3->v.w > 0.03f) {
            scaleNode3->v.w -= 0.001f;
        }
        if (scene->timer >= 67) {
            g_caster_task.state = 60;
            g_arcs_task.state = 30;
            g_camera_task.state = 400;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.044999998062849045f;
            partMat4->positionNode = (EgoVec *)headTracker;
            ego_part_stop(part4);
            ego_part_init(part4, &g_effect_root, partMat4, g_particle_cfg, &g_particle_heap_mgr, 6);
            ego_se_init(&g_scene_ses[4], &g_scene_root, &g_root_mat.transform, (EgoVec *)headTracker, g_effect_oef2, 5);
            ego_se_start(&g_scene_ses[4], 0);
            scene->state++;
        }
        break;

    case 53:
        if (headTracker->flags & 1) {
            ego_part_free(part4);
            ego_part_stop(part4);
            ego_std_mat_detach(partMat4);
            ego_std_mat_free(partMat4);
            scene->state = 60;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 60:
        scene->state = 61;
        /* fallthrough */
    case 61:
        particleScale->v.x = 1.0f;
        particleScale->v.y = 1.0f;
        particleScale->v.z = 1.0f;
        particleScale->v.w = 0.28f;
        sceVu0CopyVector(&bonePos1->v, headTracker->position);
        partMat3->positionNode = bonePos1;
        ego_part_stop(part3);
        ego_part_init(part3, &g_effect_root, partMat3, g_particle_cfg, &g_particle_heap_mgr, 0);
        ego_se_init(&g_scene_ses[3], &g_scene_root, partMat3, &g_root_pos, g_effect_oef2, 3);
        ego_se_start(&g_scene_ses[3], 0);
        scene->timer = 0;
        scene->state++;
        break;

    case 62:
        if (scene->timer >= 8) {
            ego_blur_init(blur, &g_effect_root, bonePos1, &g_root_mat.transform);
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
            scene->timer = 0;
            scene->state++;
        }
        /* fallthrough */
    case 63:
        if (scene->timer >= 30) {
            flash->current.b = 255.0f;
            flash->target.a = 128.0f;
            flash->current.g = 255.0f;
            flash->current.r = 255.0f;
            flash->current.a = 0.0f;
            flash->target.b = 255.0f;
            flash->target.g = 255.0f;
            flash->target.r = 255.0f;
            ego_flash_start_fade_and_detach(flash, 1.0f / 30.0f, 1);
            scene->state++;
        }
        break;

    case 64:
        if (scene->timer >= 58) {
            scene->state = 70;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 70:
        g_hits_task.actor.state = 20;
        g_camera_task.state = 700;
        scene->timer = 0;
        scene->state++;
        break;

    case 71:
        if (scene->timer > 0) {
            ego_blur_detach(blur);
            ego_blur_free(blur);
            ego_part_free(part5);
            ego_part_stop(part5);
            ego_part_free(part3);
            ego_part_stop(part3);
            ego_th_line_detach(headTracker);
            ego_th_line_free(headTracker);
            ego_th_line_detach(cameraTracker);
            ego_th_line_free(cameraTracker);
            ego_th_cst_detach(mainArc);
            ego_th_cst_free(mainArc);
            ego_th_cst_detach(extraArcs);
            ego_th_cst_free(extraArcs);
            ego_th_tgt_detach(arcEndTarget);
            ego_th_tgt_free(arcEndTarget);
            ego_th_tgt_detach(arcWaypointTarget);
            ego_th_tgt_free(arcWaypointTarget);
            scene->state++;
        }
        break;

    case 72:
        if (scene->timer >= 2) {
            flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->current.g = 255.0f;
            flash->current.r = 255.0f;
            flash->target.b = 255.0f;
            flash->target.g = 255.0f;
            flash->target.r = 255.0f;
            flash->target.a = 0.0f;
            ego_flash_start_fade_and_detach(flash, 0.1f, 1);
            scene->state++;
        }
        break;

    case 73:
        if (scene->timer >= 90) {
            scene->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        g_caster_task.state = 10000;
        g_hits_task.actor.state = 10000;
        g_arcs_task.state = 10000;
        g_camera_task.state = 10000;
        lighting->factors[3] = 1.0f;
        lighting->factors[2] = 1.0f;
        lighting->factors[1] = 1.0f;
        lighting->factors[0] = 1.0f;
        lighting->color[2] = 1.0f;
        lighting->color[1] = 1.0f;
        lighting->color[0] = 1.0f;
        ego_bg_val_start_fade_with_threshold(lighting, 0, 0.1f, 1.0f);
        ego_chr_detach(summonerChr);
        ego_chr_restore(summonerChr);
        ego_task_unlink(arg->task);
        break;
    }

    scene->timer++;
    scene->frames++;
}
