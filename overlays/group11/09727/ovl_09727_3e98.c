#include "../09726/multi_hit_burst.h"
#include "ovl_resident.h"

extern struct Oef2Hdr *D_01B007F8;
extern EgoIVec D_01B00990;      /* default rotation */
extern EgoStdMat D_01B009C0;    /* world */
extern EgoTaskTag D_01B00BD0;
extern EgoNode D_01B00BE8;      /* parent of the transforms */
extern EgoNode D_01B00C08;      /* parent of the drawn objects */
extern struct HeapMgr D_01B0EFA0;
extern EgoPartRes *D_01B0EFCC;

extern void rolling_thunder_uw_burst_task(EgoTaskCall *);

void rolling_thunder_uw_burst_start(MultiHitBurst *burst, EgoChr *target, float size)
{
    ego_task_init(&burst->task, rolling_thunder_uw_burst_task, burst);
    ego_task_push_back(&D_01B00BD0, &burst->task);

    ego_vec_init(&burst->strikePosition, &D_01B00BE8);
    ego_vec_init(&burst->strikeScale, &D_01B00BE8);
    burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
    ego_std_mat_init(&burst->strikeTransform, &D_01B00BE8, &D_01B009C0, &burst->strikePosition, &D_01B00990,
                     &burst->strikeScale);

    ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
    burst->strikePosition.v.y += (frnd() - 0.99f) * 20.0f + -10.0f;
    burst->strikeScale.v.w = size * 1.2f * 0.9f;
    ego_part_init(&burst->strike, &D_01B00C08, &burst->strikeTransform, D_01B0EFCC, &D_01B0EFA0, 2);

    ego_se_init(&burst->se, &D_01B00BE8, &D_01B009C0, &burst->strikePosition, D_01B007F8, 0);
    ego_se_start(&burst->se, 0);

    burst->strikePosition.v.x += (frnd() - 0.99f) * 20.0f + -10.0f;
    burst->strikePosition.v.z += (frnd() - 0.99f) * 20.0f + -10.0f;
    burst->size = size;
    burst->target = target;
    burst->time = 0.0f;
    burst->w588 = 0;
    burst->state = 0;
}
