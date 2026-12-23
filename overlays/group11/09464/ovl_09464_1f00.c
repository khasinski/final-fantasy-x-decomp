#include "effect.h"
#include "ovl_resident.h"
#include "externs.h"

void ronso_seed_cannon_shot_task(EgoTaskCall *call)
{
    EgoFloat4 unused[3]; /* DEBT(PADDING): 48 bytes of the stack, nothing uses them */
    Work09464 *w = call->context;
    EffectMotion *motion = &w->motion;

    w->elapsed += 1.0f / 30.0f;
    if (w->elapsed >= 3.0f) {
        w->phase = 2;
    }

    switch (w->phase) {
    case 0:
        if (w->motion.triggered == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        ego_vec_init(&w->hitPosition, &D_01B007F8);
        *(u_long128 *)&w->hitPosition.v = *(u_long128 *)&D_01B00A60.v;
        ego_ivec_init(&w->hitRotation, &D_01B007F8);
        w->hitRotation.v.x = D_01B00880.base.v.x;
        w->hitRotation.v.y = D_01B00880.base.v.y + 0x8000;
        w->hitRotation.v.z = D_01B00880.base.v.z;
        ego_std_mat_init(&w->hitTransform, &D_01B007F8, &D_01B005D0, &w->hitPosition, &w->hitRotation, &D_01B00C70);
        ego_part_init(&w->hitEffect, &D_01B00818, &w->hitTransform, D_01B0F7A4, &D_01B0F778, 0);
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00410, 5, 0));
        motion->velocity.x *= -0.2f;
        motion->velocity.z *= -0.2f;
        ego_se_init(&D_01B00DE0[2], &D_01B007F8, &D_01B00B20, &D_01B00540, D_01B00410, 1);
        ego_se_start(&D_01B00DE0[2], 0);
        MsSetDamage(D_01B00418, -5, 0);
        w->phase = 2;
        break;
    case 2:
        if (w->motion.finished != 0) {
            w->mesh.alpha -= 0x10;
            if (w->mesh.alpha == 0) {
                ego_omd_detach(&w->mesh);
                ego_task_unlink(call->task);
            }
        }
        break;
    }
}
