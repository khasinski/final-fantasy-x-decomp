#include "shared/script/effect_script.h"
#include "shared/battle/resident_api.h"
#include "slice_api.h"

extern PairedScene *g_scene;
extern u32 g_footstep_bones[];

extern void ribbon_trail_draw(Ribbon *, RibbonVector *, RibbonVector *);
extern void zanmato_ribbon_init(DelayedRibbon *);
extern void *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern P8PObj *particle_obj_pool_alloc(void);
extern void effect_target_get_bone_pos(int, int, void *, void *);
extern float effect_target_get_ground_y(int);
extern void *effect_target_get_handle(int);
struct Chr;
extern void Ch_EffectSetMotionEventFunc(struct Chr *chr, void (*a)(void *, int), s32 b);
extern void zanmato_get_blade_tip_pos(void *);

void zanmato_blade_ribbon_task(void *task)
{
    RibbonVector right;
    RibbonVector left;
    PairedScene *scene = g_scene;
    DelayedRibbon *trail;

    effect_target_get_opt_pos(0, 12, &right);
    effect_target_get_opt_pos(0, 11, &left);
    trail = &scene->effects.screen.bladeRibbon;
    if (trail->fadeDelay > 0) {
        trail->fadeDelay -= 1;
    } else if (trail->ribbon.colors[1].channel[3] >= 2) {
        trail->ribbon.colors[1].channel[3] -= 2;
    } else {
        effect_task_free(task);
        return;
    }
    ribbon_trail_draw(&trail->ribbon, &left, &right);
}

void zanmato_blade_ribbon_start(void)
{
    zanmato_ribbon_init(&g_scene->effects.screen.bladeRibbon);
    effect_task_enqueue(effect_task_alloc(zanmato_blade_ribbon_task));
}

void zanmato_footstep_dust_cb(void *unused, int foot)
{
    if (foot < 2) {
        PairedScene *scene = g_scene;
        P8PObj *obj = particle_obj_pool_alloc();
        if (obj != 0) {
            float r = op_random_p(1.0f);
            particle_mgr_start(g_particle_mgr, obj, 4, (r + 0.5f) * 0.01f, 0, 0, 0);
            effect_target_get_bone_pos(-1, g_footstep_bones[foot], 0, obj->trans.f);
            obj->rot.v.y = scene->heading;
            obj->trans.v.y = effect_target_get_ground_y(-1);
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

void zanmato_blade_drag_spark_cb(EffectScript *script)
{
    if ((++script->reg[0].number & 1) == 0) {
        PairedScene *scene = g_scene;
        P8PObj *obj = particle_obj_pool_alloc();
        if (obj != 0) {
            float r = op_random_p(1.0f);
            particle_mgr_start(g_particle_mgr, obj, 3, (r + 0.5f) * 0.015f, 0, 0, 0);
            zanmato_get_blade_tip_pos(obj->trans.f);
            obj->rot.v.y = scene->heading;
            obj->trans.v.y = effect_target_get_ground_y(-1);
        }
    }
}
