#include "common.h"

typedef struct {
    u8 pad0000[0x1444];
    int framesRemaining;
} FadeEffect;

extern FadeEffect *g_scene_work;
extern void *g_caster_hsv_palette;
extern void *effect_target_get_handle(int actor);
extern void op_chara_hsv(void *character, void *buffer, int hue, int saturation, int value, int flags);
extern void effect_task_free(void *task);

static inline int apply_hsv_fade(int rem, int dur, int ds, int dv)
{
    int elapsed = dur - rem;
    int s = elapsed * ds;
    int v = elapsed * dv;
    /* DEBT(REG): Keep a second copy of dur in $2 across the divisions. */
    register int durationAtCall __asm__("$2");
    int actor;
    v /= dur;
    s /= dur;
    actor = -1;
    durationAtCall = dur;
    /* DEBT(ORDER): Require durationAtCall and actor at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(durationAtCall), "r"(actor));
    op_chara_hsv(effect_target_get_handle(actor), g_caster_hsv_palette, 0, s, v, 0);
    return 0;
}

void dissolve_death_hsv_desat_task(void *task)
{
    FadeEffect *effect = g_scene_work;

    if (effect->framesRemaining > 0) {
        effect->framesRemaining--;
    }
    apply_hsv_fade(effect->framesRemaining, 80, -48, -16);
    if (effect->framesRemaining <= 0) {
        effect_task_free(task);
    }
}
