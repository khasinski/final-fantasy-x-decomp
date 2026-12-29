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
    MeteorRock *s = arg->context;

loop:
    switch (s->state) {
    case 0:
        s->s020.v.y += s->f494;
        s->f494 += 0.2f;
        if (s->s020.v.y >= 0.0f) {
            s32 i;
            s32 rnd;
            float f;
            s->s0B0.v.z = 0;
            s->s020.v.y = 0.1f;

            ego_part_free(&s->s380);
            ego_part_stop(&s->s380);
            ego_part_init(&s->s380, &g_effect_root, &s->s0E0, g_particle_cfg, &g_particle_heap_mgr, 3);

            f = s->f488;
            ego_shake_start(&g_screen_shake, 1.0f, f * 4.0f + 2.0f, 0.2f, f * 8.0f + 4.0f, 30.0f, 0);

            rnd = MsRnd();
            for (i = 0; i < s->targetCount; i++) {
                if ((rnd >> i) & 1) {
                    EgoChr *tgt = s->targets[i];
                    s32 r2 = MsRnd();
                    MsDamageSetMotion(tgt->id, g_damage_motion_kinds[r2 & 1], 1);
                }
            }
            s->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        if (s->s380.flags & 4) {
            ego_vec_detach(&s->s020);
            ego_vec_free(&s->s020);

            ego_vec_detach(&s->s050);
            ego_vec_free(&s->s050);

            ego_ivec_detach(&s->s0B0);
            ego_ivec_free(&s->s0B0);

            ego_vec_detach(&s->s080);
            ego_vec_free(&s->s080);

            ego_std_mat_detach(&s->s0E0);
            ego_std_mat_free(&s->s0E0);

            ego_std_mat_detach(&s->s230);
            ego_std_mat_free(&s->s230);

            s->state = 20000;
            ego_task_unlink(arg->task);
        }
        break;
    }
    s->timer += 1;
}
