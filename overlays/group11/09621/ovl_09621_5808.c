#include "jecht_shot.h"
#include "vector_ops.h"
#include "vu0.h"

extern float D_01B17E80;
extern EgoCam *D_01B17EB8;

extern void op_et_tex_load_triger(int);
extern void MsCameraSetScrDpt(int, float);
extern signed char MsEffectGetTargetFlag(unsigned char);
extern int Sg_EnFocus(int);
extern int Sg_SetFocus(int, int); /* DEBT(TYPE): the function is void; with that type $2 and $3 are swapped after the calls */

/* Camera of Jecht Shot. */
void jecht_shot_camera_task(EgoTaskCall *call)
{
    EgoFloat4 v;
    JechtShotCamera *w = call->context;

again:
    switch (w->state) {
    case 0:
        op_et_tex_load_triger(0);
        ego_vec_init(&w->body, &D_01B00BD0);
        ego_chr_get_pos(w->actor, &w->body.v);
        w->body.v.w = 1.0f;
        ego_ivec_init(&w->bodyRotation, &D_01B00BD0);
        w->bodyRotation.v.x = 0;
        w->bodyRotation.v.y = 0x10000;
        w->bodyRotation.v.z = 0;
        ego_std_mat_init(&w->bodyFrame, &D_01B00BD0, &D_01B00970, &w->body, &w->bodyRotation, &D_01B00910);
        ego_vec_init(&w->focus, &D_01B00BD0);
        w->focus.v.w = 1.0f;
        ego_ivec_init(&w->rotation, &D_01B00BD0);
        ego_std_mat_init(&w->frame, &D_01B00BD0, &w->bodyFrame, &w->focus, &w->rotation, &D_01B00910);
        w->frame.order = 4;
        ego_rt_pos2_init(&w->eye, &D_01B00BD0, &w->bodyFrame);
        ego_rt_pos2_init(&w->target, &D_01B00BD0, &w->frame);
        ego_cam_init_no_pause(&w->camera, &D_01B00BD0, 600.0f);
        D_01B17EB8 = &w->camera;
        ego_cam_set_target_damp(&w->camera, 0.0f);
        ego_cam_set_eye_damp(&w->camera, 0.0f);
        ego_cam_set_eye_src(&w->camera, &w->eye.node);
        ego_cam_set_target_src(&w->camera, &w->target.node);
        w->state = 100;
        goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    case 100:
        w->focus.v.x = D_01B17E80;
        w->focus.v.y = -25.0f;
        w->focus.v.z = -12.0f;
        w->eye.translation[0] = w->focus.v.x;
        w->eye.translation[1] = w->focus.v.y;
        w->eye.translation[2] = w->focus.v.z;
        w->rotation.v.x = 0x3400;
        w->rotation.v.y = -0x1000;
        w->rotation.v.z = 0;
        w->base = -40.0f;
        w->speed = -30.0f;
        w->turn = 2048.0f;
        w->target.translation[0] = 0.0f;
        w->target.translation[1] = 0.0f;
        w->target.translation[2] = w->base;
        D_01B00C60.fade.currentColor[3] = 0.0f;
        D_01B00C60.fade.targetColor[3] = 70.0f;
        D_01B00C60.fade.currentScalar = 0.8f;
        D_01B00C60.fade.targetScalar = 0.9f;
        D_01B00C60.position = &w->eye.node;
        ego_blur_start_fade(&D_01B00C60, 0, 0.1f, 1.0f);
        w->timer = 29;
        w->state++;
        /* fallthrough */
    case 101:
        w->target.translation[2] = w->base + w->speed;
        w->rotation.v.y = -(int)(4096.0f - (2048.0f - w->turn));
        w->speed *= 0.9f;
        w->turn *= 0.9f;
        if (w->timer <= 0) {
            w->state = 150;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 150:
        D_01B00C60.fade.currentColor[3] = 0.0f;
        D_01B00C60.fade.targetColor[3] = 0.0f;
        ego_blur_start_fade(&D_01B00C60, 0, 1.0f, 1.0f);
        w->focus.v.x = -15.0f;
        w->focus.v.y = 25.7f;
        w->focus.v.z = -57.0f;
        w->rotation.v.x = -0x400;
        w->rotation.v.y = -0x3000;
        w->rotation.v.z = 0;
        w->target.translation[0] = 0.0f;
        w->target.translation[1] = 0.0f;
        w->target.translation[2] = -124.0f;
        Sg_EnFocus(1);
        Sg_SetFocus(0, 0x5000);
        Sg_SetFocus(1, 0x1D000);
        ego_cam_set_roll(&w->camera, 0x600);
        w->timer = 140;
        w->state++;
        /* fallthrough */
    case 151:
        w->rotation.v.y += 0x10;
        if (w->timer <= 0) {
            w->state = 160;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 160:
        ego_cam_set_roll(&w->camera, 0);
        Sg_EnFocus(0);
        w->focus.v.x = 5.0f;
        w->focus.v.y = -30.0f;
        w->focus.v.z = -3.0f;
        w->eye.translation[0] = w->focus.v.x;
        w->eye.translation[1] = w->focus.v.y;
        w->eye.translation[2] = w->focus.v.z;
        w->rotation.v.x = -0x400;
        w->rotation.v.y = 0;
        w->rotation.v.z = 0;
        w->base = -20.0f;
        w->target.translation[0] = 0.0f;
        w->target.translation[1] = 0.0f;
        w->target.translation[2] = w->base;
        w->speed = -80.0f;
        w->timer = 180;
        w->state++;
        /* fallthrough */
    case 161:
        w->target.translation[2] = w->base + (-80.0f - w->speed);
        w->rotation.v.y -= 8;
        w->speed *= 0.97f;
        if (w->timer <= 0) {
            w->timer = 70;
            w->base = w->target.translation[2];
            w->speed = 250.0f;
            w->state++;
        }
        break;
    case 162:
        w->speed *= 0.95f;
        w->rotation.v.y -= 0x40;
        w->target.translation[2] = w->base - (250.0f - w->speed);
        if (w->timer <= 0) {
            w->state = 170;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 170:
        MsCameraSetScrDpt(w->camera.id, 300.0f);
        ego_cam_start_depth_ramp_apply(&w->camera, 300.0f, 0.0f, 0);
        D_01B00C60.fade.currentColor[3] = 60.0f;
        D_01B00C60.fade.targetColor[3] = 0.0f;
        D_01B00C60.fade.currentScalar = 1.0f;
        D_01B00C60.fade.targetScalar = 1.0f;
        ego_blur_start_fade(&D_01B00C60, 0, 1.0f, 1.0f);
        sceVu0CopyVector(&w->focus.v, &D_01B00CF0);
        w->rotation.v.x = -0x2400;
        w->rotation.v.y = 0;
        w->rotation.v.z = 0;
        w->target.translation[0] = 50.0f;
        w->target.translation[1] = -50.0f;
        w->target.translation[2] = 500.0f;
        ego_vec_init(&w->flarePosition, &D_01B00BD0);
        ego_rt_pos2_visit(&w->target, D_01B00CE0 + 1);
        sceVu0CopyVector(&w->flarePosition.v, &w->target.node.v);
        w->flareScale.v.x = 1.0f;
        w->flareScale.v.y = 1.0f;
        w->flareScale.v.z = 1.0f;
        w->flareScale.v.w = 0.28f;
        ego_vec_init(&w->flareScale, &D_01B00BD0);
        w->flareScale.v.x = 1.0f;
        w->flareScale.v.y = 1.0f;
        w->flareScale.v.z = 1.0f;
        w->flareScale.v.w = 0.28f;
        ego_std_mat_init(&w->flareFrame, &D_01B00BD0, &D_01B00970, &w->flarePosition, &D_01B00940, &w->flareScale);
        ego_part_init(&w->flare, &D_01B00BF0, &w->flareFrame, D_01B17EB4, &D_01B17E88, 3);
        w->timer = 50;
        w->state++;
        /* fallthrough */
    case 171:
        if (w->timer <= 0) {
            screen_shake_start(w->shake, 4.0f, 8.0f, 4.0f, 8.0f, 0.0f, 1.0f, 35.0f, 0);
            w->timer = 70;
            w->state++;
        }
        v.x = 0.0f;
        v.y = 100.0f;
        v.z = -20.0f;
        v.w = 0.0f;
        sceVu0ApplyMatrix(&v, w->frame.mA0, &v);
        sceVu0AddVector(w->eye.translation, &D_01B00CF0, &v);
        break;
    case 172:
        if (w->timer < 41) {
            screen_shake_start(w->shake, 4.0f, 8.0f, 4.0f, 8.0f, 1.0f, 0.0f, 30.0f, 0);
            w->state++;
        }
        /* fallthrough */
    case 173:
        v.x = 0.0f;
        v.y = 100.0f;
        v.z = -20.0f;
        v.w = 0.0f;
        sceVu0ApplyMatrix(&v, w->frame.mA0, &v);
        sceVu0AddVector(w->eye.translation, &D_01B00CF0, &v);
        if (w->timer <= 0) {
            w->state = 410;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 410:
        MsCameraSetScrDpt(w->camera.id, 380.0f);
        ego_cam_start_depth_ramp_apply(&w->camera, 380.0f, 0.0f, 0);
        w->focus.v.x = 0.0f;
        w->focus.v.y = -250.0f;
        w->focus.v.z = 0.0f;
        w->eye.translation[0] = w->focus.v.x;
        w->eye.translation[1] = w->focus.v.y;
        w->eye.translation[2] = w->focus.v.z;
        w->rotation.v.x = 0x1000;
        w->rotation.v.y = 0x1000;
        w->rotation.v.z = 0;
        w->base = -50.0f;
        w->target.translation[0] = 0.0f;
        w->target.translation[1] = 0.0f;
        w->target.translation[2] = w->base;
        w->speed = -3.0f;
        w->timer = 40;
        w->state++;
        ego_se_init(&w->sound, &D_01B00BB0, &D_01B00970, &D_01B008E0, D_01B0070C, 2);
        w->sound.flags |= 6;
        ego_se_start(&w->sound, 0);
        /* fallthrough */
    case 411:
        if (w->timer < 40) {
            ego_part_free(&w->flare);
            ego_part_stop(&w->flare);
            w->state++;
        }
        /* fallthrough */
    case 412:
        w->base += w->speed;
        w->target.translation[2] = w->base;
        w->speed *= 0.98f;
        if (w->timer <= 0) {
            ego_cam_start_depth_ramp_apply(&w->camera, 600.0f, 0.95f, 0);
            w->timer = 40;
            w->state++;
            w->turnX = 0;
            w->turnY = 0;
        }
        break;
    case 413:
        w->base += w->speed;
        w->target.translation[2] = w->base;
        w->speed *= 0.98f;
        w->turnX += 0x10;
        w->rotation.v.x += w->turnX;
        if (w->rotation.v.x >= 0x2E00) {
            w->rotation.v.x = 0x2E00;
        }
        w->turnY += 4;
        w->rotation.v.y -= w->turnY;
        if (w->rotation.v.y <= 0x600) {
            w->rotation.v.y = 0x600;
        }
        if (w->timer <= 0) {
            w->timer = 30;
            w->base = w->target.translation[2];
            w->state++;
            w->speed = 250.0f;
            w->turn = -w->speed;
        }
        break;
    case 414:
        w->rotation.v.x += 0x100;
        if (w->rotation.v.x >= 0x2E00) {
            w->rotation.v.x = 0x2E00;
        }
        w->rotation.v.y -= 0x40;
        if (w->rotation.v.y <= 0x600) {
            w->rotation.v.y = 0x600;
        }
        w->turn *= 0.9f;
        w->target.translation[2] = w->base - (w->speed + w->turn);
        if (w->timer <= 0) {
            w->state = 500;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 500:
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -280.0f;
        v.w = 0.0f;
        sceVu0ApplyMatrix(&v, w->frame.mA0, &v);
        sceVu0AddVector(&w->focus.v, &w->focus.v, &v);
        sceVu0AddVector(w->eye.translation, w->eye.translation, &v);
        w->target.translation[2] -= -280.0f;
        {
            int index = 0;

            {
                /* Center of all characters that are hit, relative to `base`. */
                struct { EgoFloat4 position, sum, base; } c, *p = &c;
                EgoFloat4 *center = &w->center, *sum;
                float inverse;
                int count, bits;

                vec_copy(&c.base, &D_01B00900);
                c.sum.x = 0.0f;
                c.sum.y = 0.0f;
                c.sum.z = 0.0f;
                p->sum.w = 1.0f;
                count = 0;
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
        sceVu0SubVector(&w->center, &w->center, &w->bodyFrame.mA0[3]);
        w->center.w = 1.0f;
        sceVu0SubVector(&w->way, &w->focus.v, &w->center);
        w->base = 1.0f;
        w->turnX = 0;
        w->timer = 290;
        w->state++;
        /* fallthrough */
    case 501:
        w->base -= 0.005f;
        if (w->base <= 0.0f) {
            w->base = 0.0f;
            w->state++;
        }
        sceVu0ScaleVector(&v, &w->way, w->base);
        sceVu0AddVector(&w->focus.v, &w->center, &v);
        sceVu0CopyVector(w->eye.translation, &w->focus.v);
        /* fallthrough */
    case 502:
        w->turnX += 3;
        if (w->turnX >= 0x80) {
            w->turnX = 0x80;
        }
        w->rotation.v.y += w->turnX;
        if (w->timer <= 0) {
            w->state = 600;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 600:
        D_01B00C60.fade.currentColor[3] = 0.0f;
        D_01B00C60.fade.targetColor[3] = 0.0f;
        ego_blur_start_fade(&D_01B00C60, 0, 1.0f, 1.0f);
        w->focus.v.x = 0.0f;
        w->focus.v.y = -80.0f;
        w->focus.v.z = 0.0f;
        w->eye.translation[0] = w->focus.v.x;
        w->eye.translation[1] = w->focus.v.y;
        w->eye.translation[2] = w->focus.v.z;
        w->rotation.v.x = 0;
        w->rotation.v.y = 0x3600;
        w->rotation.v.z = -0x2400;
        w->target.translation[0] = 0.0f;
        w->target.translation[1] = 0.0f;
        w->target.translation[2] = -200.0f;
        ego_chr_set_hide(w->actor, 0);
        w->timer = 90;
        w->state++;
        /* fallthrough */
    case 601:
        if (w->timer <= 0) {
            w->state = 10000;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000:
        w->timer = 0;
        w->state++;
        /* fallthrough */
    case 10001:
        if (w->timer <= 0) {
            ego_cam_detach(&w->camera);
            ego_cam_free(&w->camera);
            ego_task_unlink(call->task);
        }
        break;
    }
    sceVu0CopyVector(&D_01B00D10, &w->eye.node.v);
    w->timer--;
}
