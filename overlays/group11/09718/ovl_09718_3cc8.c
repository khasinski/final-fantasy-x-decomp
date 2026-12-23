#include "../09726/multi_hit_burst.h"
#include "ovl_resident.h"

/* Start of one hit of Heat Blaster (shared by 09455 and 09718). */

extern struct Oef2Hdr *g_ovl_ptr_4d8;
extern EgoTaskTag g_ovl_dat_8b0;
extern EgoIVec g_ovl_dat_670;       /* default rotation */
extern EgoStdMat g_ovl_dat_6a0;     /* world */
extern EgoNode g_ovl_dat_8c8;       /* parent of the transforms */
extern EgoNode g_ovl_dat_8e8;       /* parent of the drawn objects */
extern struct HeapMgr g_ovl_dat_edb0;
extern EgoPartRes *g_ovl_ptr_eddc;

extern void ego_multi_hit_strike_damage_task_025s(EgoTaskCall *);
extern void ego_multi_hit_strike_burst_damage_task_025s(EgoTaskCall *);

void heat_blaster_burst_start(MultiHitBurst *burst, EgoChr *target, float size)
{
    if (ego_chr_is_flying(target->id) != 0) {
        ego_task_init(&burst->task, ego_multi_hit_strike_damage_task_025s, burst);
        ego_task_push_back(&g_ovl_dat_8b0, &burst->task);

        ego_vec_init(&burst->strikePosition, &g_ovl_dat_8c8);
        ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
        ego_vec_init(&burst->strikeScale, &g_ovl_dat_8c8);
        burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
        burst->strikeScale.v.w = size;
        ego_std_mat_init(&burst->strikeTransform, &g_ovl_dat_8c8, &g_ovl_dat_6a0, &burst->strikePosition,
                         &g_ovl_dat_670, &burst->strikeScale);
        ego_part_init(&burst->strike, &g_ovl_dat_8e8, &burst->strikeTransform, g_ovl_ptr_eddc, &g_ovl_dat_edb0, 3);
    } else {
        ego_task_init(&burst->task, ego_multi_hit_strike_burst_damage_task_025s, burst);
        ego_task_push_back(&g_ovl_dat_8b0, &burst->task);

        ego_vec_init(&burst->strikePosition, &g_ovl_dat_8c8);
        ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
        ego_vec_init(&burst->strikeScale, &g_ovl_dat_8c8);
        burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
        burst->strikeScale.v.w = size;
        ego_std_mat_init(&burst->strikeTransform, &g_ovl_dat_8c8, &g_ovl_dat_6a0, &burst->strikePosition,
                         &g_ovl_dat_670, &burst->strikeScale);
        ego_part_init(&burst->strike, &g_ovl_dat_8e8, &burst->strikeTransform, g_ovl_ptr_eddc, &g_ovl_dat_edb0, 2);
    }

    ego_se_init(&burst->se, &g_ovl_dat_8c8, &g_ovl_dat_6a0, &burst->strikePosition, g_ovl_ptr_4d8, 0);
    ego_se_start(&burst->se, 0);

    burst->strikePosition.v.x += (frnd() - 0.99f) * 10.0f + -5.0f;
    burst->strikePosition.v.y += (frnd() - 0.99f) * 4.0f + -2.0f;
    burst->strikePosition.v.z += (frnd() - 0.99f) * 10.0f + -5.0f;
    burst->time = 0.0f;
    burst->size = size;
    burst->w588 = 0;
    burst->target = target;
    burst->state = 0;
}
