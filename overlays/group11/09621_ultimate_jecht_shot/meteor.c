#include "shot_work.h"
#include "shared/math/vector_ops.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern void jecht_shot_debris_piece_start(DebrisPiece *, EgoChr *, int, EgoFloat4 *, EgoFloat4 *);

void jecht_shot_meteor_task(EgoTaskCall *call)
{
    EgoFloat4 v;
    Meteor *w = call->context;
    int i;

again:
    switch (w->state) {
    case 0:
        w->timer = 67;
        w->state++;
        /* fallthrough */
    case 1:
        if (w->timer > 0) {
            break;
        }
        ego_rt_pos2_init(&w->center, &g_scene_root, &w->tracking.base);
        w->center.translation[0] = 0.0f;
        w->center.translation[1] = 0.0f;
        w->center.translation[2] = 0.0f;
        ego_ivec_init(&w->rotation, &g_scene_root);
        w->rotation.v.x = w->sourceRotation.v.x;
        w->rotation.v.y = w->sourceRotation.v.y + 0x4000;
        w->rotation.v.z = w->sourceRotation.v.z;
        ego_std_mat_init(&w->transforms[0], &g_scene_root, &g_root_mat, &w->center.node, &w->rotation, &g_ego_unit_scale);
        w->transforms[0].order = w->tracking.base.order;
        ego_vec_init(&w->initialScale, &g_scene_root);
        w->initialScale.v.x = 1.0f;
        w->initialScale.v.y = 1.0f;
        w->initialScale.v.z = 1.0f;
        w->initialScale.v.w = 0.1f;
        ego_std_mat_init(&w->transforms[3], &g_scene_root, &g_root_mat, &w->center.node, &g_root_rot, &w->initialScale);
        ego_part_init(&w->parts[2], &g_effect_root, &w->transforms[3], g_particle_cfg, &g_particle_heap_mgr, 2);
        ego_se_init(&w->sound, &g_scene_root, &g_root_mat, &w->center.node, g_tex_se_oef2, 1);
        ego_se_start(&w->sound, 0);
        w->timer = 30;
        w->state++;
        break;
    case 2:
        if (w->timer <= 0) {
            w->state = 20;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        ego_vec_init(&w->offset, &g_scene_root);
        w->offset.v.x = 0.0f;
        w->offset.v.y = 0.0f;
        w->offset.v.z = 0.0f;
        w->offset.v.w = 1.0f;
        ego_vec_init(&w->scale, &g_scene_root);
        w->scale.v.x = 1.0f;
        w->scale.v.y = 1.0f;
        w->scale.v.z = 1.0f;
        w->scale.v.w = 0.5f;
        ego_std_mat_init(&w->transforms[1], &g_scene_root, &w->transforms[0], &w->offset, &g_root_rot, &w->scale);
        w->transforms[1].order = w->transforms[0].order;
        ego_part_init(&w->parts[0], &g_effect_root, &w->transforms[1], g_particle_cfg, &g_particle_heap_mgr, 1);
        ego_chr_set_transparent(&w->model, 1.0f, 10);
        w->modelSize = w->modelScale.v.w;
        w->glowSize = w->scale.v.w;
        w->modelScale.v.w = 0.0f;
        w->scale.v.w = 0.0f;
        w->progress = 0.0f;
        w->speed = 0.0f;
        w->accel = 0.0f;
        w->size = 0.0f;
        w->sizeSpeed = 0.0f;
        w->sizeAccel = 0.0f;
        w->state++;
        /* fallthrough */
    case 21:
        w->accel += 0.00001f;
        w->speed += w->accel;
        w->progress += w->speed;
        sceVu0SubVector(&v, &w->target, &w->start);
        sceVu0ScaleVector(&v, &v, w->progress);
        v.w = 0.0f;
        sceVu0AddVector(&w->tracking.position, &w->start, &v);
        sceVu0CopyVector(&g_meteor_pos, &w->tracking.position);
        w->sizeAccel += 0.00004f;
        w->sizeSpeed += w->sizeAccel;
        w->size += w->sizeSpeed;
        if (w->size >= 1.0f) {
            w->state++;
            w->size = 1.0f;
        }
        w->modelScale.v.w = w->modelSize * w->size;
        w->scale.v.w = w->glowSize * w->size;
        break;
    case 22:
        w->progress += w->speed;
        sceVu0SubVector(&v, &w->target, &w->start);
        sceVu0ScaleVector(&v, &v, w->progress);
        v.w = 0.0f;
        sceVu0AddVector(&w->tracking.position, &w->start, &v);
        sceVu0CopyVector(&g_meteor_pos, &w->tracking.position);
        if (w->progress >= 1.0f) {
            v.x = 1.0f;
            v.y = 1.0f;
            v.z = 1.0f;
            v.w = 0.0f;
            ego_part_start_color_fade(&w->parts[0], &v, 10);
            sceVu0CopyVector(&w->tracking.position, &w->target);
            w->state = 50;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 50:
        ego_mov_mat_set_parent(&w->tracking, w->hand, 0.25f);
        ego_vec_init(&w->endOffset, &g_scene_root);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -100.0f;
        v.w = 0.0f;
        sceVu0ApplyMatrix(&v, w->transforms[1].worldMatrix, &v);
        sceVu0AddVector(&w->endOffset.v, &w->center.node.v, &v);
        ego_vec_init(&w->endScale, &g_scene_root);
        w->endScale.v.x = 1.0f;
        w->endScale.v.y = 1.0f;
        w->endScale.v.z = 1.0f;
        w->endScale.v.w = 0.1f;
        ego_std_mat_init(&w->transforms[2], &g_scene_root, &g_root_mat, &w->endOffset, &w->rotation, &w->endScale);
        ego_part_init(&w->parts[1], &g_effect_root, &w->transforms[2], g_particle_cfg, &g_particle_heap_mgr, 10);
        screen_shake_start(w->shake, 3.0f, 8.0f, 3.0f, 8.0f, 1.0f, 1.0f, 15.0f, 0);
        w->timer = 30;
        w->state++;
        /* fallthrough */
    case 51:
        if (w->timer < 11) {
            ego_part_free(&w->parts[0]);
            ego_part_stop(&w->parts[0]);
            w->initialScale.v.x = 1.0f;
            w->initialScale.v.y = 1.0f;
            w->initialScale.v.z = 1.0f;
            w->initialScale.v.w = 0.1f;
            if (!(w->parts[2].flags & 4)) {
                ego_part_free(&w->parts[2]);
            }
            ego_part_stop(&w->parts[2]);
            ego_part_init(&w->parts[2], &g_effect_root, &w->transforms[3], g_particle_cfg, &g_particle_heap_mgr, 11);
            w->state++;
        }
        /* fallthrough */
    case 52:
        w->spin.v.z = (int)((float)w->spin.v.z * 0.93f);
        if (w->spin.v.z >= -32) {
            w->spin.v.z = 0;
            w->state++;
        }
        break;
    case 53:
        if (w->timer <= 0) {
            w->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        w->timer = 31;
        w->state = 31;
        /* fallthrough */
    case 31:
        if (w->timer < 11) {
            v.x = 1.0f;
            v.y = 1.0f;
            v.z = 1.0f;
            v.w = 0.0f;
            ego_part_start_color_fade(&w->parts[2], &v, 10);
            w->state++;
        }
        break;
    case 32:
        if (w->timer <= 0) {
            ego_part_free(&w->parts[2]);
            ego_part_stop(&w->parts[2]);
            w->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10:
        ego_mov_mat_set_parent(&w->tracking, &g_root_mat, 1.0f);
        ego_mov_mat_visit(&w->tracking, g_ego_visit_mark);
        sceVu0CopyVector(&w->endOffset.v, &w->center.node.v);
        w->endScale.v.x = 1.0f;
        w->endScale.v.y = 1.0f;
        w->endScale.v.z = 1.0f;
        w->endScale.v.w = 0.1f;
        w->rotation.v.x = 0x3000;
        w->rotation.v.y = 0x1000;
        w->rotation.v.z = 0;
        w->transforms[2].order = 1;
        if (!(w->parts[1].flags & 4)) {
            ego_part_free(&w->parts[1]);
        }
        ego_part_stop(&w->parts[1]);
        {
            int index = 0;

            ego_part_init(&w->parts[1], &g_effect_root, &w->transforms[2], g_particle_cfg, &g_particle_heap_mgr, 9);
            sceVu0CopyVector(&w->start, &w->tracking.position);
            {
                /* Center of all characters that are hit, relative to `base`. */
                struct { EgoFloat4 position, sum, base; } c, *p = &c;
                EgoFloat4 *center = &v, *sum;
                float inverse;
                int count, bits;

                vec_copy(&c.base, &g_root_pos_v);
                p->sum.w = 1.0f;
                c.sum.x = 0.0f;
                c.sum.y = 0.0f;
                c.sum.z = 0.0f;
                count = 0;
                for (; index < g_target_count; index++) {
                    if (MsEffectGetTargetFlag(g_target_ids[index])) {
                        chr_get_btl_pos(g_target_ids[index], &c.position);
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
        sceVu0SubVector(&w->target, &v, &w->start);
        w->progress = 0.0f;
        w->state++;
        break;
    case 11:
        w->progress += 0.1f;
        sceVu0ScaleVector(&v, &w->target, w->progress);
        sceVu0AddVector(&w->tracking.position, &w->start, &v);
        w->tracking.position.w = 1.0f;
        if (w->progress >= 0.9f) {
            sceVu0AddVector(&w->tracking.position, &w->start, &w->target);
            w->tracking.position.w = 1.0f;
            w->state = 60;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 60:
        if (!(w->parts[1].flags & 4)) {
            ego_part_free(&w->parts[1]);
        }
        ego_part_stop(&w->parts[1]);
        sceVu0CopyMatrix(w->matrix, Ch_GetRootGlobalMatrix(w->model.chr, 0));
        sceVu0ScaleVector(&w->matrix[0], &w->matrix[0], 62500.0f);
        sceVu0ScaleVector(&w->matrix[1], &w->matrix[1], 62500.0f);
        sceVu0ScaleVector(&w->matrix[2], &w->matrix[2], 62500.0f);
        sceVu0InversMatrix(w->matrix, w->matrix);
        for (i = 0; i < 20; i++) {
            jecht_shot_debris_piece_start(&w->pieces[i], &w->model, i, &w->tracking.position, w->matrix);
        }
        screen_shake_start(w->shake, 2.0f, 5.0f, 6.0f, 14.0f, 1.0f, 0.0f, 20.0f, 0);
        w->state++;
        /* fallthrough */
    case 61: {
        int finished = 20000;

        for (i = 0; i < 20; i++) {
            DebrisPiece *piece = &w->pieces[i];
            finished &= piece->state;
        }
        if (finished) {
            w->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 10000:
        ego_std_mat_detach(&w->transforms[3]);
        ego_std_mat_free(&w->transforms[3]);
        ego_std_mat_detach(&w->transforms[1]);
        ego_std_mat_free(&w->transforms[1]);
        ego_std_mat_detach(&w->transforms[0]);
        ego_std_mat_free(&w->transforms[0]);
        ego_rt_pos2_detach(&w->center);
        ego_rt_pos2_free(&w->center);
        ego_node_detach(&w->tracking.base.node);
        ego_mov_mat_free(&w->tracking);
        ego_chr_detach(&w->model);
        ego_chr_restore(&w->model);
        Ch_Dispose(w->model.chr);
        ego_task_unlink(call->task);
        w->state = 20000;
        break;
    }
    w->timer--;
}
