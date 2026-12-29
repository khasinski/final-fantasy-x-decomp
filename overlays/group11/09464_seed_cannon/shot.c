#include "scene.h"
#include "shared/battle/resident_api.h"
#include "effect_runtime.h"
#include "ffx/oef2.h"

void ronso_seed_cannon_shot_task(EgoTaskCall *call)
{
    EgoFloat4 unused[3]; /* DEBT(PADDING): 48 bytes of the stack, nothing uses them */
    Work09464 *w = call->context;
    EgoTrwGdHit *motion = &w->motion;

    w->elapsed += 1.0f / 30.0f;
    if (w->elapsed >= 3.0f) {
        w->phase = 2;
    }

    switch (w->phase) {
    case 0:
        if (w->motion.arrived == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        ego_vec_init(&w->hitPosition, &g_scene_root);
        *(u_long128 *)&w->hitPosition.v = *(u_long128 *)&g_target_pos.v;
        ego_ivec_init(&w->hitRotation, &g_scene_root);
        w->hitRotation.v.x = g_caster_ang.base.v.x;
        w->hitRotation.v.y = g_caster_ang.base.v.y + 0x8000;
        w->hitRotation.v.z = g_caster_ang.base.v.z;
        ego_std_mat_init(&w->hitTransform, &g_scene_root, &g_root_mat, &w->hitPosition, &w->hitRotation, &g_hit_effect_scale);
        ego_part_init(&w->hitEffect, &g_effect_root, &w->hitTransform, g_particle_cfg, &g_particle_heap_mgr, 0);
        TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
        motion->base.v.x *= -0.2f;
        motion->base.v.z *= -0.2f;
        ego_se_init(&g_shot_ses[2], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_shot_ses[2], 0);
        MsSetDamage(g_caster_id, -5, 0);
        w->phase = 2;
        break;
    case 2:
        if (w->motion.bounceCount != 0) {
            w->mesh.alpha -= 0x10;
            if (w->mesh.alpha == 0) {
                ego_omd_detach_thunk(&w->mesh);
                ego_task_unlink(call->task);
            }
        }
        break;
    }
}
