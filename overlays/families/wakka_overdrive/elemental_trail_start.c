#include "shared/battle/overdrive/shot_scene_resources.h"

/* Resolves to reels_elem_charge_trail_task_gated (09490) or reels_elem_charge_trail_task (09609). */
extern void reels_elem_charge_trail_task(P8Task *);

void reels_elem_charge_trail_start(void) {
    TrailScene *s = g_scene;
    TrailGroup *sub = &s->group;

    if (sub->mode == 0) {
        reels_elem_fire_trail_init(&sub->trail);
    }
    if (sub->mode != 1) {
        sub->remaining = 0x71;
        effect_task_enqueue(effect_task_alloc(reels_elem_charge_trail_task));
    }
}
