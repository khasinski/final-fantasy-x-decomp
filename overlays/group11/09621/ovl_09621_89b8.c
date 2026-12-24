/* Effect 09621 (Ultimate Jecht Shot): the task that directs the scene, started by jecht_shot_init. It starts the
 * tasks for the motions of the caster, a burst, the meteor and the motions of each target; the camera has its own
 * task in ovl_09621_5808.c. The meteor falls towards the caster, stays at a bone of the caster, flies to the center
 * of the targets and breaks into 20 pieces. The damage comes at the end. */
#include "jecht_shot.h"
#include "vector_ops.h"
#include "ovl_resident.h"

extern JechtShotCamera g_camera_task;

extern void op_et_tex_load_triger(int);
extern int op_oef2_tex_clut_cue_check(int);
extern void EgoNdPart_set_active(void *);
extern void jecht_shot_impact_burst_start(ImpactBurst *, EgoStdMat *, EgoVec *);
extern void jecht_shot_target_hit_start(TargetHit *, EgoChr *);
extern void jecht_shot_caster_motion_start(CasterMotion *, EgoChr *, EgoStdMat *);
extern void jecht_shot_meteor_start(Meteor *, EgoStdMat *, EgoStdMat *, ScreenShake *);

static __inline__ void ego_part_set_active(EgoNdPart *part, int active)
{
    EgoPartControl m;
    m.obj = part;
    m.val = active;
    EgoNdPart_set_active(&m);
}

/* Scene of Jecht Shot. */
void jecht_shot_scene_task(EgoTaskCall *call)
{
    EgoFloat4 v;
    JechtShot *w = call->context;
    int i;

again:
    switch (w->state) {
    case 0:
        ego_tgts_init(&w->targets, &g_scene_root, D_01B007BC, 0, 0);
        ego_vec_init(&w->bodyPosition, &g_scene_root);
        ego_chr_get_pos(w->actor, &w->bodyPosition.v);
        w->bodyPosition.v.w = 1.0f;
        ego_ivec_init(&w->bodyRotation, &g_scene_root);
        w->bodyRotation.v.x = 0;
        w->bodyRotation.v.y = 0x10000;
        w->bodyRotation.v.z = 0;
        ego_vec_init(&w->bodyScale, &g_scene_root);
        ego_chr_get_scale(w->actor, &w->bodyScale.v);
        ego_std_mat_init(&w->bodyFrame, &g_scene_root, &g_root_mat, &w->bodyPosition, &w->bodyRotation, &w->bodyScale);
        ego_chr_set_org_mtx(w->actor, &w->bodyFrame);
        ego_bone_mat_init(&w->footBone, &g_scene_root, &g_root_pos, &D_01B00940, &D_01B00910);
        w->footBone.chr = (struct Chr *)*(sptr *)&w->actor->chr; /* DEBT(CAST): the original copies the handle as an int, like `bone` */
        w->footBone.bone = 70;
        ego_flash_init(&w->flash, &g_effect_root);
        jecht_shot_caster_motion_start(&w->motion, w->actor, &w->bodyFrame);
        w->state = 10;
        ego_se_init(&w->sound, &g_scene_root, &g_root_mat, &g_root_pos, g_tex_se_oef2, 0);
        w->sound.flags |= 6;
        ego_se_start(&w->sound, 0);
        break;
    case 10:
        ego_bone_mat_init(&w->handBone, &g_scene_root, &g_root_pos, &D_01B00940, &D_01B00910);
        w->handBone.chr = (struct Chr *)*(sptr *)&w->actor->chr; /* DEBT(CAST): the original copies the handle as an int, like `bone` */
        w->handBone.bone = 12;
        ego_rt_pos2_init(&w->left, &g_scene_root, &w->handBone.base);
        w->left.translation[0] = 1.65f;
        w->left.translation[1] = -0.14f;
        w->left.translation[2] = -0.4f;
        ego_rt_pos2_init(&w->right, &g_scene_root, &w->handBone.base);
        w->right.translation[0] = 1.65f;
        w->right.translation[1] = -0.14f;
        w->right.translation[2] = 0.4f;
        ego_vec_init(&w->handScale, &g_scene_root);
        w->handScale.v.x = 1.0f;
        w->handScale.v.y = 1.0f;
        w->handScale.v.z = 1.0f;
        w->handScale.v.w = 0.05f;
        ego_std_mat_init(&w->leftFrame, &g_scene_root, &g_root_mat, &w->left.node, &D_01B00940, &w->handScale);
        ego_part_init(&w->leftGlow, &g_effect_root, &w->leftFrame, g_particle_cfg, &g_particle_heap_mgr, 6);
        ego_std_mat_init(&w->rightFrame, &g_scene_root, &g_root_mat, &w->right.node, &D_01B00940, &w->handScale);
        ego_part_init(&w->rightGlow, &g_effect_root, &w->rightFrame, g_particle_cfg, &g_particle_heap_mgr, 6);
        w->state = 20;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 20:
        w->timer = 110;
        w->state++;
        /* fallthrough */
    case 21:
        if (w->timer <= 0) {
            ego_vec_init(&w->position, &g_scene_root);
            w->position.v.x = -15.0f;
            w->position.v.y = 19.7f;
            w->position.v.z = -57.0f;
            w->position.v.w = 1.0f;
            ego_vec_init(&w->scale, &g_scene_root);
            w->scale.v.x = 1.0f;
            w->scale.v.y = 1.0f;
            w->scale.v.z = 1.0f;
            w->scale.v.w = 6.0f;
            ego_std_mat_init(&w->effectFrame, &g_scene_root, &w->bodyFrame, &w->position, &D_01B00940, &w->scale);
            ego_part_init(&w->effect, &g_effect_root, &w->effectFrame, g_particle_cfg, &g_particle_heap_mgr, 7);
            ego_bg_val_l_init(&w->light, &g_effect_root);
            screen_shake_start(w->shake, 1.0f, 2.0f, 4.0f, 8.0f, 1.0f, 0.0f, 15.0f, 0);
            w->state = 40;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 40:
        w->timer = 60;
        w->state++;
        /* fallthrough */
    case 41:
        w->state++;
        break;
    case 42:
        if (w->timer <= 0) {
            w->position.v.x = 5.0f;
            w->position.v.y = -30.0f;
            w->position.v.z = -3.0f;
            w->position.v.w = 1.0f;
            jecht_shot_impact_burst_start(&w->burst, &w->bodyFrame, &w->position);
            w->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 30:
        w->timer = 177;
        w->state++;
        /* fallthrough */
    case 31:
        if (w->timer <= 0) {
            w->flash.current.r = w->flash.current.g = w->flash.current.b = w->flash.current.a = 0.0f;
            w->flash.target.r = w->flash.target.g = w->flash.target.b = w->flash.target.a = 255.0f;
            ego_flash_start_fade(&w->flash, 0.2f, 1);
            w->timer = 4;
            w->state++;
        }
        break;
    case 32:
        if (w->timer <= 0) {
            MsSetChrVisible(21, 0);
            MsSetChrVisible(22, 0);
            w->flash.target.r = w->flash.target.g = w->flash.target.b = w->flash.target.a = 0.0f;
            ego_flash_start_fade_and_detach(&w->flash, 1.0f / 15.0f, 1);
            w->light.targetScale.x = w->light.targetScale.y = w->light.targetScale.z =
                w->light.targetFogScale.x = w->light.targetFogScale.y = w->light.targetFogScale.z =
                    w->light.targetFogScale.w = 0.0f;
            ego_bg_val_l_start_fade(&w->light, 0, 1.0f);
            w->scale.v.x = 1.0f;
            w->scale.v.y = 1.0f;
            w->scale.v.z = 1.0f;
            w->scale.v.w = 0.36f;
            w->effectFrame.parent = &g_root_mat;
            w->effectFrame.n0 = &g_root_pos;
            if (!(w->effect.flags & 4)) {
                ego_part_free(&w->effect);
            }
            ego_part_stop(&w->effect);
            ego_part_init(&w->effect, &g_effect_root, &w->effectFrame, g_particle_cfg, &g_particle_heap_mgr, 3);
            jecht_shot_meteor_start(&w->meteor, &w->footBone.base, &w->bodyFrame, w->shake);
            w->state = 50;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 50:
        if (g_camera_task.state >= 170) {
            ego_part_set_active(&w->effect, 0);
            w->state++;
        }
        break;
    case 51:
        if (g_camera_task.state >= 410) {
            ego_part_set_active(&w->effect, 1);
            w->state = 60;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 60:
        w->timer = 125;
        w->state++;
        /* fallthrough */
    case 61:
        if (w->timer < 11) {
            w->state++;
        }
        break;
    case 62:
        if (w->timer <= 0) {
            {
                int index;

                {
                    /* Center of all characters that are hit, relative to `base`. */
                    struct { EgoFloat4 position, sum, base; } c, *p = &c;
                    EgoFloat4 *center = &w->position.v, *sum;
                    float inverse;
                    int count, bits;

                    count = 0;
                    index = 0;
                    vec_copy(&c.base, &D_01B00900);
                    c.sum.x = 0.0f;
                    c.sum.y = 0.0f;
                    c.sum.z = 0.0f;
                    p->sum.w = 1.0f;
                    for (; index < D_01B007C0; index++) {
                        if (MsEffectGetTargetFlag(D_01B007C8[index])) {
                            chr_get_btl_pos(D_01B007C8[index], &c.position);
                            OVL_VEC3_SUB(&c.position, &c.position, &c.base);
                            sum = &c.sum;
                            OVL_VEC3_ADD(sum, sum, &c.position);
                            count++;
                        }
                    }
                    sum = &c.sum;
                    inverse = 1.0f / count;
                    OVL_VEC3_SCALE_KEEP_F(&c.position, sum, inverse, bits);
                    OVL_VEC3_ADD(center, &c.base, &c.position);
                    center->w = 1.0f;
                }
            }
            w->scale.v.x = 1.0f;
            w->scale.v.y = 1.0f;
            w->scale.v.z = 1.0f;
            w->scale.v.w = 0.7f / 25.0f;
            w->effectFrame.n0 = &w->position;
            if (!(w->effect.flags & 4)) {
                ego_part_free(&w->effect);
            }
            ego_part_stop(&w->effect);
            ego_part_init(&w->effect, &g_effect_root, &w->effectFrame, g_particle_cfg, &g_particle_heap_mgr, 8);
            op_oef2_tex_clut_cue_multi(g_tex_se_oef2, 21, 25, 2);
            v.x = 200.0f;
            v.y = 200.0f;
            v.z = 200.0f;
            v.w = 128.0f;
            ego_bg_val_l_start_color_fade(&w->light, &v, 0.02f, 0);
            for (i = 0; i < w->targets.count; i++) {
                jecht_shot_target_hit_start(&w->hits[i], &w->targets.chrs[i]);
            }
            w->timer = 90;
            w->state++;
        }
        break;
    case 63:
        if (w->timer <= 0) {
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                ego_bg_val_l_start_color_fade(&w->light, &v, 1.0f, 1);
                w->leftFrame.n0 = &w->position;
                w->handScale.v.x = 1.0f;
                w->handScale.v.y = 1.0f;
                w->handScale.v.z = 1.0f;
                w->handScale.v.w = 0.07f;
                w->leftFrame.n2->v.w *= 0.9f * 0.8f;
                if (!(w->leftGlow.flags & 4)) {
                    ego_part_free(&w->leftGlow);
                }
                ego_part_stop(&w->leftGlow);
                ego_part_init(&w->leftGlow, &g_effect_root, &w->leftFrame, g_particle_cfg, &g_particle_heap_mgr, 12);
                ego_se_init(&w->finish, &g_scene_root, &g_root_mat, &g_root_pos, g_tex_se_oef2, 3);
                w->finish.flags |= 6;
                ego_se_start(&w->finish, 0);
                for (i = 0; i < w->targets.count; i++) {
                    w->hits[i].state = 50;
                }
                w->timer = 62;
                w->state++;
            }
        }
        break;
    case 64:
        if (w->timer <= 0) {
            if (!(w->leftGlow.flags & 4)) {
                ego_part_free(&w->leftGlow);
            }
            ego_part_stop(&w->leftGlow);
            op_oef2_tex_clut_cue_multi(D_01B00708, 0, 1, 2);
            w->state++;
        }
        break;
    case 65:
        if (op_oef2_tex_clut_cue_check(2) == 0) {
            w->handScale.v.w = 0.05f;
            ego_part_init(&w->leftGlow, &g_effect_root, &w->leftFrame, g_particle_cfg, &g_particle_heap_mgr, 0);
            for (i = 0; i < w->targets.count; i++) {
                w->hits[i].state = 10000;
            }
            w->timer = 90;
            w->state++;
        }
        break;
    case 66:
        if (w->timer <= 0) {
            w->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        w->light.targetScale.x = w->light.targetScale.y = w->light.targetScale.z =
            w->light.targetFogScale.x = w->light.targetFogScale.y = w->light.targetFogScale.z = 1.0f;
        w->light.targetScale.w = w->light.targetFogScale.w = 1.0f;
        ego_bg_val_l_start_fade_with_threshold(&w->light, 0, 0.05f, 1.0f);
        w->state++;
        break;
    case 10001:
        if (w->motion.state == 20000 && w->meteor.state == 20000 && (w->leftGlow.flags & 4)) {
            ego_tgts_detach(&w->targets);
            ego_tgts_free(&w->targets);
            ego_task_unlink(call->task);
            op_et_tex_load_triger(1);
            ego_blur_detach(&g_screen_blur);
            ego_blur_free(&g_screen_blur);
        }
        break;
    }
    if (w->state >= 60 && w->state < 10000) {
        sceVu0CopyVector(&w->position.v, &D_01B00D10);
    }
    w->time++;
    w->timer--;
}
