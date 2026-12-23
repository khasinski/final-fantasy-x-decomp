#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_dual_laser_task(EgoTaskCall *call)
{
    DualLaser *w = call->context;
    EgoFloat4 point;
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    int i;

again:
    switch (w->state) {
    case 0:
        if (w->lasers[0].state > 0x10 && w->lasers[1].state > 0x10) {
            w->state = 0x10;
        }
        break;

    case 0x10:
        w->index = 0;
        w->timer = D_01B00710[0];
        w->state = 0x11;
        /* fallthrough */
    case 0x11:
        if (w->timer > 0) {
            break;
        }
        ego_vec_init(&w->chargePos[w->index], &D_01B00B08);
        point.x = D_01B00720[w->index];
        point.y = 0.0f;
        point.z = 0.0f;
        point.w = 1.0f;
        sceVu0ApplyMatrix(&w->chargePos[w->index].v, w->mat.mA0, &point);

        ego_vec_init(&w->chargeScale[w->index], &D_01B00B08);
        w->chargeScale[w->index].v.x = 1.0f;
        w->chargeScale[w->index].v.y = 1.0f;
        w->chargeScale[w->index].v.z = 1.0f;
        if (w->index >= 2) {
            w->chargeScale[w->index].v.w = 0.6f * 0.8f;
        } else {
            w->chargeScale[w->index].v.w = (frnd() * 0.3f + 0.0f) * 0.8f;
        }
        ego_std_mat_init(&w->chargeMat[w->index], &D_01B00B08, &D_01B008E0, &w->chargePos[w->index], &D_01B008B0,
                         &w->chargeScale[w->index]);
        ego_part_init(&w->chargePart[w->index], &D_01B00B28, &w->chargeMat[w->index], D_01B2E0D4, &D_01B2E0A8, 0);
        point.x = w->chargeScale[w->index].v.w;
        ego_shake_start(w->shake, point.x * 3.0f, point.x * 8.0f, point.x * 12.0f, point.x * 20.0f, 25.0f, 0);
        if (w->index == 0) {
            ego_se_init(&w->se, &D_01B00B08, &D_01B008E0, &w->position, D_01B00640, 2);
            ego_se_start(&w->se, 0);
        }
        w->index++;
        if (w->index >= 3) {
            w->timer = 5;
            w->state++;
        } else {
            for (i = 0; i < w->targets->count; i++) {
                LaserTarget *target = LASER_TARGET(w->targets, i);

                MsDamageSetMotion(target->chr.id, D_01B006A0[MsRnd() & 1], 1);
            }
            w->timer = D_01B00710[w->index];
        }
        break;

    case 0x12:
        if (w->timer <= 0) {
            for (i = 0; i < w->targets->count; i++) {
                MsSetDamage(D_01B00730, w->targets->chrs[i].id, 0);
            }
            w->state = 0x1000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x1000:
        i = 0x2000;
        i &= w->lasers[0].state;
        i &= w->lasers[1].state;
        if (i) {
            ego_bone_mat_detach(&w->bone);
            ego_bone_mat_free(&w->bone);
            ego_ivec_detach(&w->turn);
            ego_ivec_free(&w->turn);
            ego_std_mat_detach(&w->mat);
            ego_std_mat_free(&w->mat);
            ego_vec_detach(&w->position);
            ego_vec_free(&w->position);
            ego_ivec_detach(&w->rotation);
            ego_ivec_free(&w->rotation);
            ego_task_unlink(call->task);
            ego_task_free(call->task);
            w->state = 0x2000;
        }
        break;
    }
    w->timer--;
}
