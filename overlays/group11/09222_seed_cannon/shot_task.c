#include "scene.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_caster_ang;
extern u_long128 g_target_pos_vec;
extern EgoVec g_hit_effect_scale;
extern EgoSe g_hit_se;

static __inline__ void copy_vec(void *dst, u_long128 *src) {
    *(u_long128 *)dst = *src;
}

void seed_cannon_shot_task(EgoTaskCall *ctx)
{
    u32 pad00[12];
    SeedCannonShot *w = (SeedCannonShot *)ctx->context;
    EgoTrwGdHit *motion = &w->motion;

    w->elapsed += (1.0f / 30.0f);
    if (w->elapsed >= 3.0f) {
        w->state = 2;
    }

    switch (w->state) {
    case 0:
        if (w->motion.arrived == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        ego_vec_init(&w->hitPos, &g_scene_root);
        copy_vec(&w->hitPos.v, &g_target_pos_vec);

        ego_ivec_init(&w->hitRot, &g_scene_root);
        w->hitRot.v.x = g_caster_ang.v.x;
        w->hitRot.v.y = g_caster_ang.v.y + 0x8000;
        w->hitRot.v.z = g_caster_ang.v.z;

        ego_std_mat_init(&w->hitMat, &g_scene_root, &g_root_mat, &w->hitPos, &w->hitRot, &g_hit_effect_scale);
        ego_part_init(&w->hitPart, &g_effect_root, &w->hitMat, g_particle_cfg, &g_particle_heap_mgr, 0);

        motion->base.v.x *= -0.2f;
        motion->base.v.z *= -0.2f;

        ego_se_init(&g_hit_se, &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_hit_se, 0);

        MsSetDamage(g_caster_id, -5, 0);
        w->state = 2;
        break;
    case 2:
        if (w->motion.bounceCount != 0) {
            w->seedModel.alpha -= 0x10;
            if (w->seedModel.alpha == 0) {
                ego_omd_detach_thunk(&w->seedModel);
                ego_task_unlink(ctx->task);
            }
        }
        break;
    }
}
