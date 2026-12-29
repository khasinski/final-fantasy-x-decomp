#include "families/drain/beam_projectile.h"
/* Shared 09176/09391 impact burst (608 B). */

#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "families/drain/drain_scene_globals.h"
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));


extern int drain_beam_get_damage_tier(void);

void drain_beam_emit_return_orbs(BeamWork *work)
{
    sceVu0FVECTOR vec;
    int type;
    int count;
    int i;
    int delay;
    P8PObj *ctx;

    effect_target_get_pos(-1, vec, 5);
    switch (drain_beam_get_damage_tier()) {
        case 1:
            type = 1;
            count = 32;
            break;
        case 2:
            type = 1;
            count = 64;
            break;
        default:
            type = 2;
            count = 24;
            break;
    }

    ctx = &work->impact;
    particle_mgr_start(&g_ovl_mgr, ctx, type, 0.06f, 0, 0, particle_apply_damage);
    MMI_COPY_VEC_A3(ctx->trans.f, vec);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->param.chr = effect_target_get_chr_id(-1);

    delay = 0;
    i = 0;
    if (count != 0) {
        do {
            AnimatedParticleSlot *part = animated_particle_pool_alloc();
            if (part == 0) {
                break;
            }
            shape_player_init(&part->animation, op_oef2_a_get(&g_ovl_res, 9, 0));
            if ((i & 3) == 0) {
                delay++;
            }
            effect_target_get_pos(-1, part->pos, 5);
            vec[0] = frnd() - 1.5f;
            vec[1] = frnd() - 1.5f;
            vec[2] = frnd() - 1.5f;
            sceVu0Normalize(vec, vec);
            part->life = -1;
            part->delay = delay;
            part->pos[0] += vec[0] * 6.0f;
            part->pos[1] += vec[1] * 6.0f;
            part->pos[2] += vec[2] * 6.0f;
            part->colorDuration = 0;
            part->velocity[0] = vec[0] * 0.01f;
            part->velocity[1] = vec[1] * 0.01f;
            part->velocity[2] = vec[2] * 0.01f;
            part->acceleration[1] = -0.01f;
            part->accelerationScale = 1.0f;
            part->baseScale = 0.06f;
            part->acceleration[0] = 0.0f;
            part->acceleration[2] = 0.0f;
            part->angle = 0.0f;
        } while (++i < count);
    }
}
