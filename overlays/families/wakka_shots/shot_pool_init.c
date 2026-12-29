#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shot_motion_globals.h"

extern s32 g_animated_particle_next_index;

P8Task *animated_particle_pool_init(AnimatedParticleSlot *slots, s32 count) {
    s32 i;
    P8Task *task;

    g_animated_particle_pool = slots;
    for (i = 0; i < count; i++) {
        slots->active = 0;
        slots++;
    }
    g_animated_particle_next_index = 0;
    g_animated_particle_pool_size = count;
    g_active_particle_count = 0;
    task = effect_task_alloc(animated_particle_pool_update_gated);
    effect_task_enqueue(task);
    return task;
}
