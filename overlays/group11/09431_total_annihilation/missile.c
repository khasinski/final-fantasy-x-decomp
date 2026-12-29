#include "vu0.h"
#include "scene.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

extern float sceVu0InnerProduct(void *a, void *b);
extern void sceVu0InterVector(void *dst, void *a, void *b, float t);

static inline float vec_length(EgoFloat4 *v)
{
    float len;

    OVL_LENGTH_XYZ_V0(len, &v->x);
    return len;
}

void total_annihilation_missile_task(EgoTaskCall *call)
{
    Missile *missile = call->context;
    EgoFloat4 toTarget;
    EgoFloat4 direction;
    float length;

loop:
    switch (missile->state) {
    case 0:
        missile->state++;
        /* fallthrough */
    case 1:
        if (missile->rotation.v.x <= 0x4000) {
            missile->state = 0x10;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x10:
        missile->spin.v.x = 0;
        missile->spin.v.y = missile->side << 13;
        missile->acceleration.v.y = -0.25f;
        missile->speed = frnd() - 0.5f;
        missile->state++;
        /* fallthrough */
    case 0x11:
        if (-missile->speed <= missile->velocity.v.y) {
            break;
        }
        missile->state = 0x20;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 0x20:
        ego_chr_get_optpos17(missile->target, &missile->targetPos);
        toTarget.x = 0.0f;
        toTarget.y = -12.0f / missile->mat.scaleNode->v.w;
        toTarget.z = 0.0f;
        toTarget.w = 0.0f;
        sceVu0ApplyMatrix(&toTarget, missile->mat.worldMatrix, &toTarget);
        missile->velocity.v.x += toTarget.x;
        missile->velocity.v.z += toTarget.z;
        missile->speed = vec_length(&missile->velocity.v);
        missile->turn = 1.0f;
        total_annihilation_orb_trail_start(&missile->trail, &missile->mat);
        missile->state++;
        break;

    case 0x21:
        missile->speed += 0.7f;
        sceVu0SubVector(&toTarget, &missile->targetPos, &missile->position.v);
        length = vec_length(&toTarget);
        sceVu0Normalize(&toTarget, &toTarget);
        sceVu0Normalize(&direction, &missile->velocity.v);
        if (sceVu0InnerProduct(&toTarget, &direction) < 0.0f || length <= 15.0f) {
            missile->state = 0x50;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        {
            float turn = missile->turn;

            missile->turn = turn * 0.75f;
            missile->movMat.blend = 1.0f - turn;
        }
        sceVu0InterVector(&toTarget, &direction, &toTarget, 0.75f);
        sceVu0Normalize(&toTarget, &toTarget);
        sceVu0ScaleVector(&toTarget, &toTarget, missile->speed);
        missile->velocity.v.x = toTarget.x;
        missile->velocity.v.y = toTarget.y;
        missile->velocity.v.z = toTarget.z;
        break;

    case 0x50:
        ego_omd_detach(&missile->mesh);
        ego_omd_free(&missile->mesh);
        ego_add_vec_detach(&missile->acceleration);
        ego_add_vec_free(&missile->acceleration);
        missile->velocity.v.x = missile->velocity.v.y = missile->velocity.v.z = missile->velocity.v.w = 0.0f;
        ego_add_ivec_detach(&missile->spin);
        ego_add_ivec_free(&missile->spin);
        missile->scale.v.w *= ((frnd() - 0.99f) * 0.8f + 0.4f) * 1000.0f;
        ego_part_init(&missile->part, &g_effect_root, &missile->mat, g_particle_cfg, &g_particle_heap_mgr, 5);
        length = missile->scale.v.w;
        ego_shake_start(missile->shake, length, length * 3.0f, length * 3.0f, length * 7.0f, 20.0f, 0);
        missile->state++;
        missile->timer = 20;
        break;
    case 0x51:
        if (missile->timer <= 0) {
            missile->trail.state = 0x1000;
            missile->state = 0x1000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 0x1000:
        if ((missile->part.flags & 4) && (missile->trail.state & 0x2000)) {
            ego_std_mat_detach(&missile->mat);
            ego_std_mat_free(&missile->mat);
            ego_ivec_detach(&missile->rotation);
            ego_ivec_free(&missile->rotation);
            ego_vec_detach(&missile->scale);
            ego_vec_free(&missile->scale);
            ego_mov_mat_detach(&missile->movMat);
            ego_mov_mat_free(&missile->movMat);
            ego_vec_detach(&missile->position);
            ego_vec_free(&missile->position);
            ego_task_unlink(call->task);
            ego_task_free(call->task);
            missile->state = 0x2000;
        }
        break;
    }
    missile->timer--;
}
