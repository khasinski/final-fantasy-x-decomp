#include "scene.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

extern u32 g_damage_motion_kinds[];
extern EgoNode g_effect_root;
extern EgoShake g_screen_shake;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

void meteor_rock_task(EgoTaskCall *arg)
{
    MeteorRock *rock = arg->context;

loop:
    switch (rock->state) {
    case 0:
        rock->fallPosition.v.y += rock->fallSpeed;
        rock->fallSpeed += 0.2f;
        if (rock->fallPosition.v.y >= 0.0f) {
            s32 i;
            s32 hitTargets;
            float size;
            rock->rotation.v.z = 0;
            rock->fallPosition.v.y = 0.1f;

            ego_part_free(&rock->particle);
            ego_part_stop(&rock->particle);
            ego_part_init(&rock->particle, &g_effect_root, &rock->transform, g_particle_cfg, &g_particle_heap_mgr, 3);

            size = rock->size;
            ego_shake_start(&g_screen_shake, 1.0f, size * 4.0f + 2.0f, 0.2f, size * 8.0f + 4.0f, 30.0f, 0);

            hitTargets = MsRnd();
            for (i = 0; i < rock->targetCount; i++) {
                if ((hitTargets >> i) & 1) {
                    EgoChr *target = rock->targets[i];
                    s32 kind = MsRnd();
                    MsDamageSetMotion(target->id, g_damage_motion_kinds[kind & 1], 1);
                }
            }
            rock->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        if (rock->particle.flags & 4) {
            ego_vec_detach(&rock->fallPosition);
            ego_vec_free(&rock->fallPosition);

            ego_vec_detach(&rock->groundPosition);
            ego_vec_free(&rock->groundPosition);

            ego_ivec_detach(&rock->rotation);
            ego_ivec_free(&rock->rotation);

            ego_vec_detach(&rock->scale);
            ego_vec_free(&rock->scale);

            ego_std_mat_detach(&rock->transform);
            ego_std_mat_free(&rock->transform);

            ego_std_mat_detach(&rock->groundTransform);
            ego_std_mat_free(&rock->groundTransform);

            rock->state = 20000;
            ego_task_unlink(arg->task);
        }
        break;
    }
    rock->timer += 1;
}
