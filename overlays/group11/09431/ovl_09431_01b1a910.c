#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_bolt_volley_task(EgoTaskCall *call)
{
    BoltVolley *w = call->context;
    EgoFloat4 point;
    int i;
    int side;
    int rnd;
    int target;
    float size;

again:
    switch (w->state) {
    case 0:
        if (w->wait > 0) {
            break;
        }
        w->state = 10;
        goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */

    case 10:
        for (i = 0; i < w->targets->count; i++) {
            ego_vec_init(&w->targetPos[i], &D_01B00B08);
            ego_chr_get_optpos17(&LASER_TARGET(w->targets, i)->chr, &w->targetPos[i].v);
            w->targetPos[i].v.w = 1.0f;
            ego_th_tgt_init(&w->ends[i], &D_01B00B08, &w->targetPos[i], 0);
            w->ends[i].f30 = 50.0f;
            w->ends[i].f34 = 0.0f;
            w->ends[i].f38 = 10.0f;
        }
        w->finalPending = 1;
        w->remaining = 56;
        w->state++;
        w->wait = 0;
        /* fallthrough */
    case 11:
        if (w->wait > 0) {
            break;
        }
        i = w->sequence % 8;
        if (w->bolts[i].state != 0x2000) {
            break;
        }
        side = i & 1;
        rnd = MsRnd();
        if (w->finalPending && w->remaining < 21) {
            size = 1.5f;
            target = w->targets->count / 2;
        } else {
            target = rnd % w->targets->count;
            size = (frnd() + 0.2f) - 0.99f;
        }
        point.x = 0.0f;
        point.y = frnd() * 300.0f + -250.0f;
        point.z = 0.0f;
        point.w = 1.0f;
        sceVu0ApplyMatrix(&point, w->sideMat[side].mA0, &point);
        total_annihilation_bolt_start(&w->bolts[i], size, &point, &w->ends[target], rnd & 0x3FFF, side * 2 - 1,
                                      &w->targets->chrs[target], w->finalPending && w->remaining < 21, w->targets);
        if (w->finalPending && w->remaining < 21) {
            w->finalPending = 0;
        }
        w->sequence++;
        if (w->remaining <= 0) {
            w->state = 10000;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        w->wait = MsRnd() % 6 + 2;
        break;

    case 10000:
        side = 4;
        for (i = 0; i < 2; i++) {
            int free = side & 4;

            side = free & w->sidePart[i].flags;
        }
        if (side) {
            side = 0x2000;
            for (i = 0; i < 8; i++) {
                int free = side & 0x2000;

                side = free & w->bolts[i].state;
            }
            if (side) {
                for (i = 0; i < w->targets->count; i++) {
                    ego_vec_detach(&w->targetPos[i]);
                    ego_vec_free(&w->targetPos[i]);
                    ego_th_tgt_detach(&w->ends[i]);
                    ego_th_tgt_free(&w->ends[i]);
                }
                for (i = 0; i < 2; i++) {
                    ego_vec_detach(&w->sidePos[i]);
                    ego_vec_free(&w->sidePos[i]);
                    ego_vec_detach(&w->sideScale[i]);
                    ego_vec_free(&w->sideScale[i]);
                    ego_ivec_detach(&w->sideRot[i]);
                    ego_ivec_free(&w->sideRot[i]);
                    ego_std_mat_detach(&w->sideMat[i]);
                    ego_std_mat_free(&w->sideMat[i]);
                }
                ego_ivec_detach(&w->rotation);
                ego_ivec_free(&w->rotation);
                ego_std_mat_detach(&w->mat);
                ego_std_mat_free(&w->mat);
                ego_task_unlink(call->task);
                ego_task_free(call->task);
                w->state = 20000;
            }
        }
        break;
    }
    w->wait--;
    w->remaining--;
}
