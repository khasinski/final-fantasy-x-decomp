#include "target_motion.h"
#include "task_transition.h"
#include "vu0.h"

#include "ovl_resident.h"
extern s32 g_target_count;
extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern TargetMotion_09342 g_target_launches[];
extern u8 g_particle_mgr[];
extern u8 *g_ppp_packet_buf;

extern void *MsGetWeaponHandle(u32, int);

extern void effect_target_get_pos(int, MotionVector *, int);
extern void effect_target_set_pos(int, MotionVector *);
extern s32 effect_target_set_gravity(int, int);
extern void effect_apply_damage(s32, int);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern int particle_mgr_update(void *, void *);

void earthquake_crack_set_all_draw_situation(int a0);
void earthquake_crack_set_list_draw_situation(u8 *a0, int a1, int a2);

void earthquake_crack_main_task(P8Task *a0)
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
            SetTaskCountdown(a0, 3, effect_task_terminate_after_delay);
        }
    }
}

void earthquake_crack_target_launch_task(P8Task *a0)
{
    MotionVector v00;
    TargetMotion_09342 *e = a0->arg.work;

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
        effect_task_free(a0);
    }
}

void earthquake_crack_set_all_draw_situation(int a0)
{
    s32 n;
    u8 *p;

    p = MsGetBattleList(9, &n);
    earthquake_crack_set_list_draw_situation(p, n, a0);
    p = MsGetBattleList(11, &n);
    earthquake_crack_set_list_draw_situation(p, n, a0);
}

void earthquake_crack_set_list_draw_situation(u8 *a0, int a1, int a2)
{
    int i;
    for (i = 0; i < a1; i++) {
        u32 id = a0[i];
        void *p;
        Ch_DrawSetSituation(MsGetChrHandle(id), a2);
        p = MsGetWeaponHandle(id, 0);
        if (p != 0) {
            Ch_DrawSetSituation(p, a2);
        }
        p = MsGetWeaponHandle(id, 1);
        if (p != 0) {
            Ch_DrawSetSituation(p, a2);
        }
    }
}
