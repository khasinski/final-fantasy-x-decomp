#include "beam_projectile.h"
/* Shared 09176/09391 impact burst (608 B). */

#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));


extern int fn_ovl_0bd0(void);

void ovl_09177_0f20(BeamWork *work)
{
    sceVu0FVECTOR vec;
    int type;
    int count;
    int i;
    int delay;
    P8PObj *ctx;

    fn_ovl_17a0(-1, vec, 5);
    switch (fn_ovl_0bd0()) {
        case 1:
            type = 2;
            count = 32;
            break;
        case 2:
            type = 2;
            count = 64;
            break;
        default:
            type = 0;
            count = 24;
            break;
    }

    ctx = &work->impact;
    fn_ovl_40c0(&g_ovl_mgr, ctx, type, 0, 0, g_ovl_dat_4680, 0.06f);
    MMI_COPY_VEC_A3(ctx->trans.f, vec);
    ctx->rot.v.y = fn_ovl_1678(-1);
    ctx->param.chr = fn_ovl_1550(-1);

    delay = 0;
    i = 0;
    if (count != 0) {
        do {
            AnimatedParticleSlot *part = fn_ovl_5e10();
            if (part == 0) {
                break;
            }
            fn_ovl_5488(&part->animation, func_002B49A0(g_ovl_res, 9, 0));
            if ((i & 3) == 0) {
                delay++;
            }
            fn_ovl_17a0(-1, part->pos, 5);
            vec[0] = func_001ACED8() - 1.5f;
            vec[1] = func_001ACED8() - 1.5f;
            vec[2] = func_001ACED8() - 1.5f;
            func_002DCEC8(vec, vec);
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
