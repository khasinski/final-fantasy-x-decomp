#include "scene.h"
#include "shared/ego/fire_heap_resources.h"
#include "shared/battle/resident_api.h"

extern float g_burst_times_sec[];
extern int g_caster_id;
extern EgoIVec g_root_rot;

void boss_fire_burst_task(EgoTaskCall *arg) {
    BossFireBurstCtx *ctx = (BossFireBurstCtx *)arg->context;
    float t;

    t = ctx->time + (1.0f / 30.0f);
    ctx->time = t;
    if (t >= g_burst_times_sec[ctx->step]) {
        if (ctx->step == 2) {
            MsSetDamage(g_caster_id, g_target_group.slots[ctx->idx].character.id, 0);
        }

        ego_vec_init(&ctx->pos[ctx->step], &g_scene_root);
        sceVu0CopyVector(&ctx->pos[ctx->step].v, &ctx->basePos.v);

        ctx->pos[ctx->step].v.x += (frnd() - 1.0f) * 8.0f - 4.0f;
        ctx->pos[ctx->step].v.y += 2.5f - (frnd() - 1.0f) * 7.0f;
        ctx->pos[ctx->step].v.z += (frnd() - 1.0f) * 8.0f - 4.0f;
        ctx->pos[ctx->step].v.w = 1.0f;

        ego_vec_init(&ctx->scl[ctx->step], &g_scene_root);
        ctx->scl[ctx->step].v.x = 1.0f;
        ctx->scl[ctx->step].v.y = 1.0f;
        ctx->scl[ctx->step].v.z = 1.0f;
        ctx->scl[ctx->step].v.w = (frnd() - 1.0f) * 0.6f + 0.9f;

        ego_std_mat_init(&ctx->mats[ctx->step], &g_scene_root, &g_root_mat, &ctx->pos[ctx->step], &g_root_rot, &ctx->scl[ctx->step]);
        ego_part_init(&ctx->parts[ctx->step], &g_effect_root, &ctx->mats[ctx->step], g_particle_cfg, &g_particle_heap_mgr, 0);

        ctx->step += 1;
        if (ctx->step >= 4) {
            ego_task_unlink(arg->task);
        }
    }
}
