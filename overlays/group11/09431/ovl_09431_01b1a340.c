#include "total_annihilation.h"
#include "ovl_resident.h"

extern void EgoThCst_get_flag_800(void *);
extern void KeVu0CopyVecXYZ(void *, void *);

void total_annihilation_bolt_task(EgoTaskCall *call)
{
    Bolt *bolt = call->context;
    struct { ParticleNode *path; int arrived; } query;
    int i;

retry:
    switch (bolt->state) {
    case 0:
        bolt->state = 0x10;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 0x10:
        query.path = &bolt->path;
        EgoThCst_get_flag_800(&query);
        if (query.arrived) {
            ParticlePath *path = query.path->pathState.path;

            ego_vec_init(&bolt->hitPos, &D_01B00B08);
            KeVu0CopyVecXYZ(&bolt->hitPos.v, path->samples[path->lastIndex]);
            bolt->hitPos.v.w = 1.0f;
            ego_vec_init(&bolt->hitScale, &D_01B00B08);
            sceVu0CopyVector(&bolt->hitScale.v, &bolt->scale.v);
            bolt->hitScale.v.w *= 0.65f;
            ego_std_mat_init(&bolt->hitMat, &D_01B00B08, &D_01B008E0, &bolt->hitPos, &D_01B008B0, &bolt->hitScale);
            ego_part_init(&bolt->hitPart, &D_01B00B28, &bolt->hitMat, D_01B2E0D4, &D_01B2E0A8, 3);

            if (bolt->hitAll) {
                for (i = 0; i < bolt->targets->count; i++) {
                    LaserTarget *target = LASER_TARGET(bolt->targets, i);

                    MsDamageSetMotion(target->chr.id, D_01B006A0[MsRnd() & 1], 1);
                    MsSetDamage(D_01B00730, bolt->targets->chrs[i].id, 6);
                }
            } else {
                MsDamageSetMotion(bolt->target->id, D_01B006A0[MsRnd() & 1], 1);
            }
            bolt->state = 0x1000;
        }
        break;

    case 0x1000:
        i = 4;
        i &= bolt->part.flags;
        i &= bolt->hitPart.flags;
        if (i) {
            ego_vec_detach(&bolt->hitPos);
            ego_vec_free(&bolt->hitPos);
            ego_vec_detach(&bolt->hitScale);
            ego_vec_free(&bolt->hitScale);
            ego_std_mat_detach(&bolt->hitMat);
            ego_std_mat_free(&bolt->hitMat);
            ego_th_cst_detach(&bolt->path);
            ego_th_cst_free(&bolt->path);
            ego_vec_detach(&bolt->position);
            ego_vec_free(&bolt->position);
            ego_vec_detach(&bolt->scale);
            ego_vec_free(&bolt->scale);
            ego_ivec_detach(&bolt->rotation);
            ego_ivec_free(&bolt->rotation);
            ego_std_mat_detach(&bolt->mat);
            ego_std_mat_free(&bolt->mat);
            ego_task_unlink(call->task);
            ego_task_free(call->task);
            bolt->state = 0x2000;
        }
        break;
    }
    bolt->timer--;
}
