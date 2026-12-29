#include "scene.h"

#include "shared/battle/resident_api.h"
#include "effect_runtime.h"
#include "vu0.h"
extern u8 g_target_impact_sound_cmds[];
extern s32 g_limit_mode;

extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_shake_start(TargetTrack *, s32);

void tornado_targets_drop_start(void) {
    float v[4];
    SceneWork_09441 *base = g_scene;
    TargetTrack *track = base->tracks;
    TargetMotion_09441 *motion = base->motion;
    s32 count;
    s32 i;
    P8Task *t;

    effect_task_free(base->motionTask);
    count = g_target_count;

    for (i = 0; i < count; i++, motion++) {
        s32 rnd;
        P8PObj *object;
        effect_target_get_pos(i, v, 3);
        motion->position[0] = v[0];
        motion->position[1] -= 200.0f;
        motion->position[2] = v[2];
        motion->rotation[0] = op_random(3.1415927f);
        motion->rotation[1] = op_random(3.1415927f);
        motion->rotation[2] = 0;
        motion->scale[0] = 1.0f;
        motion->scale[1] = 1.0f;
        motion->scale[2] = 1.0f;
        effect_target_make_scale_rot_mtx(i, motion->matrix, motion->rotation);

        motion->matrix[3][0] = motion->position[0];
        motion->matrix[3][1] = motion->position[1];
        motion->matrix[3][2] = motion->position[2];
        motion->startRadius = 0.0f;
        motion->endRadius = 0.0f;
        motion->velocity[0] = 0.0f;
        motion->velocity[1] = -((motion->position[1] - v[1]) / 30.0f);
        motion->velocity[2] = 0.0f;
        motion->velocity[3] = 0.0f;
        motion->acceleration[0] = 0.0f;
        motion->acceleration[1] = 0.0f;
        motion->acceleration[2] = 0.0f;
        motion->acceleration[3] = 0.0f;

        rnd = rand() % 11;
        motion->frames = 30;
        motion->delay = rnd + 20;

        if (effect_target_can_jump(i) == 1) {
            u8 *attachment;
            s32 flag;
            object = &base->impacts[i];

            particle_mgr_start(&g_particle_mgr, object, 2, 0.3f, rnd + 48, 0, tornado_target_hit_cb);
            {
                float *d = object->trans.f;
                MMI_COPY_VEC_A3(d, v);
            }
            object->trans.v.y -= 1.0f;
            object->rot.v.y = base->targetYaw;
            object->param.chr = effect_target_get_chr_id(i);

            attachment = base->attachments[i];
            effect_sound_seq_init(attachment, g_effect_oef2_data, g_target_impact_sound_cmds);
            flag = g_limit_mode;
            object->attachment = attachment;

            if (flag != 0) {
                float yaw;
                object = &base->followers[i];
                particle_mgr_start(&g_particle_mgr, object, 4, 0.3f, 20, 0, 0);
                yaw = base->targetYaw;
                object->param.chr = i;
                object->on_tick = tornado_target_track_pos;
                object->rot.v.y = yaw;
            }

            effect_screen_shake_start(track, 15);
            track->start[0] = 2.0f;
            track->start[1] = 1.0f;
            track->start[2] = 0;
            track->end[0] = 2.0f;
            track->end[1] = 1.0f;
            track->end[2] = 0;
            track->delay = rnd + 50;
            track->flags |= 3;
            track++;
            effect_target_set_shadow(i, -1);
        } else {
            object = &base->followers[i];
            if (g_limit_mode != 0) {
                particle_mgr_start(&g_particle_mgr, object, 4, 0.3f, 0, 20, tornado_target_hit_cb);
            } else {
                particle_mgr_start(&g_particle_mgr, object, 4, 0.0f, 0, 20, tornado_target_hit_cb);
            }
            effect_target_get_pos(i, object->trans.f, 4);
            object->rot.v.y = base->targetYaw;
            object->param.chr = effect_target_get_chr_id(i);
        }
    }

    t = effect_task_alloc(tornado_targets_drop_task);
    t->group = 1;
    effect_task_enqueue(t);
    base->motionTask = t;
    effect_screen_fade_gray_start(&base->effects[1], 0.5f, 1.0f, 20, 30);
}
