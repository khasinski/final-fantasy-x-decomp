#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 D_01B00598[];
extern s32 D_01B093BC;

extern void func_01B053D0(void *, void *, void *);
extern void func_01B08DB8(TargetTrack *, s32);

void func_01B02780(void) {
    float v[4];
    SceneWork_09441 *base = D_01B093A8;
    TargetTrack *track = base->tracks;
    TargetMotion_09441 *motion = base->motion;
    s32 count;
    s32 i;
    P8Task *t;

    func_01B05968(base->motionTask);
    count = D_01B007C4;

    for (i = 0; i < count; i++, motion++) {
        s32 rnd;
        P8PObj *object;
        func_01B03328(i, v, 3);
        motion->position[0] = v[0];
        motion->position[1] -= 200.0f;
        motion->position[2] = v[2];
        motion->rotation[0] = func_002B3DB0(3.1415927f);
        motion->rotation[1] = func_002B3DB0(3.1415927f);
        motion->rotation[2] = 0;
        motion->scale[0] = 1.0f;
        motion->scale[1] = 1.0f;
        motion->scale[2] = 1.0f;
        func_01B04B18(i, motion->matrix, motion->rotation);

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

        rnd = func_002EFD78() % 11;
        motion->frames = 30;
        motion->delay = rnd + 20;

        if (func_01B03D00(i) == 1) {
            u8 *attachment;
            s32 flag;
            object = &base->impacts[i];

            func_01B05C48(&D_01B092E0, object, 0.3f, 2, rnd + 48, 0, func_01B02750);
            {
                float *d = object->trans.f;
                __asm__ volatile("lq       $7, 0(%1)\n"
                                 "sq       $7, 0(%0)"
                                 :
                                 : "r"(d), "r"(v)
                                 : "$7", "memory");
            }
            object->trans.v.y -= 1.0f;
            object->rot.v.y = base->targetYaw;
            object->param.chr = func_01B030D8(i);

            attachment = base->attachments[i];
            func_01B053D0(attachment, D_01B10250, D_01B00598);
            flag = D_01B093BC;
            object->attachment = attachment;

            if (flag != 0) {
                float yaw;
                object = &base->followers[i];
                func_01B05C48(&D_01B092E0, object, 0.3f, 4, 20, 0, 0);
                yaw = base->targetYaw;
                object->param.chr = i;
                object->on_tick = func_01B02738;
                object->rot.v.y = yaw;
            }

            func_01B08DB8(track, 15);
            track->start[0] = 2.0f;
            track->start[1] = 1.0f;
            track->start[2] = 0;
            track->end[0] = 2.0f;
            track->end[1] = 1.0f;
            track->end[2] = 0;
            track->delay = rnd + 50;
            track->flags |= 3;
            track++;
            func_01B04390(i, -1);
        } else {
            object = &base->followers[i];
            if (D_01B093BC != 0) {
                func_01B05C48(&D_01B092E0, object, 0.3f, 4, 0, 20, func_01B02750);
            } else {
                func_01B05C48(&D_01B092E0, object, 0.0f, 4, 0, 20, func_01B02750);
            }
            func_01B03328(i, object->trans.f, 4);
            object->rot.v.y = base->targetYaw;
            object->param.chr = func_01B030D8(i);
        }
    }

    t = func_01B058E8(func_01B02460);
    t->group = 1;
    func_01B05AB0(t);
    base->motionTask = t;
    func_01B09098(&base->effects[1], 20, 30, 0.5f, 1.0f);
}
