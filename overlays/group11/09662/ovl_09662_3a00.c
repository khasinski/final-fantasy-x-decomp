#include "../09726/multi_hit_burst.h"
#include "ovl_resident.h"

/* Task of one hit with a second particle at the ground (shared by 09455, 09662 and 09718). */

extern int g_ovl_ptr_4f4;
extern EgoIVec g_ovl_dat_670;       /* default rotation */
extern EgoStdMat g_ovl_dat_6a0;     /* world */
extern EgoNode g_ovl_dat_8c8;       /* parent of the transforms */
extern EgoNode g_ovl_dat_8e8;       /* parent of the drawn objects */
extern struct HeapMgr g_ovl_dat_edb0;
extern EgoPartRes *g_ovl_ptr_eddc;

void ego_multi_hit_strike_burst_damage_task_025s(EgoTaskCall *call)
{
    MultiHitBurst *burst = call->context;

    burst->time += 1.0f / 30.0f;
    switch (burst->state) {
    case 0:
        if (burst->time >= 0.25f) {
            ego_vec_init(&burst->burstPosition, &g_ovl_dat_8c8);
            ego_chr_get_optpos17_grounded(burst->target, &burst->burstPosition.v, 1);
            burst->burstPosition.v.x = burst->strikePosition.v.x;
            burst->burstPosition.v.z = burst->strikePosition.v.z;
            burst->burstPosition.v.y -= 0.2f;

            ego_vec_init(&burst->burstScale, &g_ovl_dat_8c8);
            burst->burstScale.v.z = burst->burstScale.v.y = burst->burstScale.v.x = 1.0f;
            burst->burstScale.v.w = burst->size;
            ego_std_mat_init(&burst->burstTransform, &g_ovl_dat_8c8, &g_ovl_dat_6a0, &burst->burstPosition,
                             &g_ovl_dat_670, &burst->burstScale);
            ego_part_init(&burst->burst, &g_ovl_dat_8e8, &burst->burstTransform, g_ovl_ptr_eddc, &g_ovl_dat_edb0, 1);

            MsSetDamage(g_ovl_ptr_4f4, burst->target->id, 32);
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
