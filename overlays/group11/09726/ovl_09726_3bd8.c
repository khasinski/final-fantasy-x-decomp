#include "rolling_thunder_burst.h"
#include "ovl_resident.h"

extern int g_ovl_ptr_814;

void rolling_thunder_burst_task(EgoTaskCall *call)
{
    MultiHitBurst *burst = call->context;

    burst->time += 1.0f / 30.0f;
    switch (burst->state) {
    case 0:
        if (burst->time >= 1.0f) {
            ego_vec_init(&burst->burstPosition, &g_ovl_dat_0be8);
            sceVu0CopyVector(&burst->burstPosition.v, &burst->strikePosition.v);
            if (ego_chr_is_flying(burst->target->id) != 0) {
                burst->burstPosition.v.y += 20.0f;
            } else {
                burst->burstPosition.v.y += 4.0f;
            }

            ego_vec_init(&burst->burstScale, &g_ovl_dat_0be8);
            burst->burstScale.v.z = burst->burstScale.v.y = burst->burstScale.v.x = 1.0f;
            burst->burstScale.v.w = (burst->size * 0.3f) * 0.8f;
            ego_std_mat_init(&burst->burstTransform, &g_ovl_dat_0be8, &g_ovl_dat_09c0, &burst->burstPosition,
                             &g_ovl_dat_0990, &burst->burstScale);
            ego_part_init(&burst->burst, &g_ovl_dat_0c08, &burst->burstTransform, g_ovl_res, &g_ovl_mgr, 0);

            MsSetDamage(g_ovl_ptr_814, burst->target->id, 32);
            burst->state++;
        }
        break;
    case 1:
        if ((burst->strike.flags & 4) && (burst->burst.flags & 4)) {
            ego_vec_detach(&burst->strikePosition);
            ego_vec_free(&burst->strikePosition);
            ego_vec_detach(&burst->strikeScale);
            ego_vec_free(&burst->strikeScale);
            ego_std_mat_detach(&burst->strikeTransform);
            ego_std_mat_free(&burst->strikeTransform);
            ego_vec_detach(&burst->burstPosition);
            ego_vec_free(&burst->burstPosition);
            ego_vec_detach(&burst->burstScale);
            ego_vec_free(&burst->burstScale);
            ego_std_mat_detach(&burst->burstTransform);
            ego_std_mat_free(&burst->burstTransform);
            ego_se_detach(&burst->se);
            ego_se_free(&burst->se);
            ego_task_unlink(call->task);
            burst->state = 255;
        }
        break;
    }
}
