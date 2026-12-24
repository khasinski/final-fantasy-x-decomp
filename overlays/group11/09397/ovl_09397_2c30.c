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

static inline int lerp_int(int x, int t, int d)
{
    return (t * x) / d;
}

void dissolve_death_hsv_desat_task(void *task)
{
    FadeEffect *effect = g_scene_work;
    int t, s, v;

    if (effect->framesRemaining > 0) {
        effect->framesRemaining--;
    }
    {
        int d = 80;
        t = d - effect->framesRemaining;
        s = lerp_int(-48, t, d);
        v = lerp_int(-16, t, 80);
    }
    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, 0, s, v, 0);
    if (effect->framesRemaining <= 0) {
        effect_task_free(task);
    }
}
