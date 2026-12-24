#include "../../ribbon.h"
#include "ovl_resident.h"
#include "externs.h"

extern u32 g_footstep_bones[];

extern void ribbon_trail_draw(Ribbon *, RibbonVector *, RibbonVector *);
extern void zanmato_ribbon_init(DelayedRibbon *);
extern void *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern u8 *particle_obj_pool_alloc(void);
extern void effect_target_get_bone_pos(int, u32, int, void *);
extern float effect_target_get_ground_y(int);
extern void *effect_target_get_handle(int);
struct Chr;
extern void Ch_EffectSetMotionEventFunc(struct Chr *chr, void (*a)(void *, int), s32 b);
extern void zanmato_get_blade_tip_pos(void *);

void zanmato_blade_ribbon_task(void *a0)
{
    RibbonVector right;
    RibbonVector left;
    u8 *st = g_state_db20;
    DelayedRibbon *trail;

    effect_target_get_opt_pos(0, 12, &right);
    effect_target_get_opt_pos(0, 11, &left);
    trail = (DelayedRibbon *)(st + 0x1350);
    if (trail->fadeDelay > 0) {
        trail->fadeDelay -= 1;
    } else if (trail->ribbon.colors[1].channel[3] >= 2) {
        trail->ribbon.colors[1].channel[3] -= 2;
    } else {
        effect_task_free(a0);
        return;
    }
    ribbon_trail_draw(&trail->ribbon, &left, &right);
}

void zanmato_blade_ribbon_start(void)
{
    zanmato_ribbon_init((DelayedRibbon *)(g_state_db20 + 0x1350));
    effect_task_enqueue(effect_task_alloc(zanmato_blade_ribbon_task));
}

void zanmato_footstep_dust_cb(void *a0, int a1)
{
    if (a1 < 2) {
        u8 *st = g_state_db20;
        u8 *obj = particle_obj_pool_alloc();
        if (obj != 0) {
            float r = op_random_p(1.0f);
            particle_mgr_start(g_particle_mgr, obj, 4, 0, 0, 0, (r + 0.5f) * 0.01f);
            effect_target_get_bone_pos(-1, g_footstep_bones[a1], 0, obj + 0xD0);
            *(float *)(obj + 0xC4) = *(float *)(st + 0x1B08);
            *(float *)(obj + 0xD4) = effect_target_get_ground_y(-1);
        }
    }
}

void zanmato_footstep_cb_register(void)
{
    Ch_EffectSetMotionEventFunc(effect_target_get_handle(-1), zanmato_footstep_dust_cb, 0);
}

void zanmato_footstep_cb_clear(void)
{
    Ch_EffectSetMotionEventFunc(effect_target_get_handle(-1), 0, 0);
}

void zanmato_blade_drag_spark_cb(u8 *a0)
{
    s32 cnt = *(s32 *)(a0 + 0x2C) + 1;
    *(s32 *)(a0 + 0x2C) = cnt;
    if ((cnt & 1) == 0) {
        u8 *st = g_state_db20;
        u8 *obj = particle_obj_pool_alloc();
        if (obj != 0) {
            float r = op_random_p(1.0f);
            particle_mgr_start(g_particle_mgr, obj, 3, 0, 0, 0, (r + 0.5f) * 0.015f);
            zanmato_get_blade_tip_pos(obj + 0xD0);
            *(float *)(obj + 0xC4) = *(float *)(st + 0x1B08);
            *(float *)(obj + 0xD4) = effect_target_get_ground_y(-1);
        }
    }
}
