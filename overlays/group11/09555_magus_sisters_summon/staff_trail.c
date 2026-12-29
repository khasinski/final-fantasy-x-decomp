#include "shared/magus_summon_scene_work.h"

extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void magus_summon_get_staff_tip_pos(float *);
extern void animated_trail_init(AnimatedTrail *, ShapeAnimation *, float *);
extern void magus_summon_staff_trail_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void magus_summon_start_staff_trail(void)
{
    MagusSummonWork *w = g_scene_work;
    AnimatedTrail *trail = &w->staffTrail;
    ShapeAnimation *animation;
    float tip[4];

    animation = *particle_mgr_get_shape_anim(&g_particle_mgr, 10);
    magus_summon_get_staff_tip_pos(tip);
    animated_trail_init(trail, animation, tip);

    trail->steps = 320;
    trail->spacing = 0.15f;
    trail->endScale = 2.0f;
    trail->startColor.rgba[3] = 0x40;
    trail->startColor.rgba[2] = 0x40;
    trail->startColor.rgba[1] = 0x40;
    trail->startColor.rgba[0] = 0x40;
    w->trailFrames = 40;
    w->sparkFrames = 75;

    effect_task_enqueue(effect_task_alloc(magus_summon_staff_trail_task));
}
