#include "target_motion.h"
#include "shared/task/task_transition.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern s32 g_target_count;
extern P8Motion g_caster_motion_seq;
extern TargetMotion_09342 g_target_launches[];
extern u8 g_particle_mgr[];
extern u8 *g_ppp_packet_buf;

extern void *MsGetWeaponHandle(int, int);


void earthquake_crack_set_list_draw_situation(u8 *ids, int count, int on);

void earthquake_crack_main_task(P8Task *task)
{
    int r1 = effect_motion_seq_update(&g_caster_motion_seq);
    int r2 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    int i;
    int n;

    Ch_DrawMainSituation(1);
    if (r2 == 1 && r1 == 1) {
        n = g_target_count;
        for (i = 0; i < n; i++) {
            if (g_target_launches[i].done == 0) {
                break;
            }
        }
        if (i == n) {
            earthquake_crack_set_all_draw_situation(0);
            SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
        }
    }
}

void earthquake_crack_target_launch_task(P8Task *task)
{
    MotionVector v00;
    TargetMotion_09342 *e = task->arg.work;

    if (e->delay > 0) {
        e->delay--;
        return;
    }
    if (e->motion.done == 0 && effect_motion_seq_update(&e->motion) == 1) {
        effect_apply_damage(e->motion.slot, 2);
    }
    VU0_ADD_XYZ_INPLACE(&e->velocity, &e->acceleration);

    effect_target_get_pos(e->target, &v00, 0);
    VU0_ADD_XYZ_INPLACE(&v00, &e->velocity);
    effect_target_set_pos(e->target, &v00);

    if (e->remaining > 0) {
        if (--e->remaining > 0) {
            return;
        }
    }
    e->velocity.x *= 0.9f;
    e->velocity.y = 0.0f;
    e->velocity.z *= 0.9f;
    e->acceleration.y = 0.0f;
    if (e->motion.done == 1) {
        e->done = 1;
        effect_target_set_gravity(e->target, e->savedState);
        effect_task_free(task);
    }
}

void earthquake_crack_set_all_draw_situation(int on)
{
    s32 n;
    u8 *p;

    p = MsGetBattleList(9, &n);
    earthquake_crack_set_list_draw_situation(p, n, on);
    p = MsGetBattleList(11, &n);
    earthquake_crack_set_list_draw_situation(p, n, on);
}

void earthquake_crack_set_list_draw_situation(u8 *ids, int count, int on)
{
    int i;
    for (i = 0; i < count; i++) {
        u32 id = ids[i];
        void *p;
        Ch_DrawSetSituation(MsGetChrHandle(id), on);
        p = MsGetWeaponHandle(id, 0);
        if (p != 0) {
            Ch_DrawSetSituation(p, on);
        }
        p = MsGetWeaponHandle(id, 1);
        if (p != 0) {
            Ch_DrawSetSituation(p, on);
        }
    }
}
