#include "shared/particle/burst_work.h"
#include "shared/battle/resident_api.h"

extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_ovl_mgr;
extern EgoPartRes *g_ovl_res;
extern int g_caster_id;

void rolling_thunder_uw_burst_task(EgoTaskCall *call)
{
    MultiHitBurst *burst = call->context;

    burst->time += 1.0f / 30.0f;
    switch (burst->state) {
    case 0:
        if (burst->time >= 1.0f) {
            ego_vec_init(&burst->burstPosition, &g_scene_root);
            sceVu0CopyVector(&burst->burstPosition.v, &burst->strikePosition.v);
            burst->burstPosition.v.y += 20.0f;

            ego_vec_init(&burst->burstScale, &g_scene_root);
            burst->burstScale.v.z = burst->burstScale.v.y = burst->burstScale.v.x = 1.0f;
            burst->burstScale.v.w = (burst->size * 0.3f) * 0.8f;
            ego_std_mat_init(&burst->burstTransform, &g_scene_root, &g_root_mat, &burst->burstPosition,
                             &g_root_rot, &burst->burstScale);
            ego_part_init(&burst->burst, &g_effect_root, &burst->burstTransform, g_ovl_res, &g_ovl_mgr, 0);

            MsSetDamage(g_caster_id, burst->target->id, 32);
            burst->state++;
        }
        break;
    case 1:
        if ((burst->strike.flags & 4) && (burst->burst.flags & 4)) {
            multi_hit_burst_end(call, burst);
        }
        break;
    }
}
