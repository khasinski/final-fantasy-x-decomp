#include "trail_scene.h"

/* Resolves to reels_elem_charge_trail_task_gated (09490) or reels_elem_charge_trail_task (09609). */
extern void func_01B01BB0(P8Task *);

void reels_elem_charge_trail_start(void) {
    TrailScene *s = D_01B0B398;
    TrailGroup *sub = &s->group;

    if (sub->mode == 0) {
        reels_elem_fire_trail_init(&sub->trail);
    }
    if (sub->mode != 1) {
        sub->remaining = 0x71;
        effect_task_enqueue(effect_task_alloc(func_01B01BB0));
    }
}
