#include "scene.h"
#include "shared/battle/effect_api.h"
#include "ffx/particle_light.h"

extern DissolveDeathWork *g_scene_work;
extern void *g_caster_hsv_palette;

static inline int lerp_int(int x, int t, int d)
{
    return (t * x) / d;
}

void dissolve_death_hsv_desat_task(P8Task *task)
{
    DissolveDeathWork *effect = g_scene_work;
    int t, s, v;

    if (effect->hsvFrames > 0) {
        effect->hsvFrames--;
    }
    {
        int d = 80;
        t = d - effect->hsvFrames;
        s = lerp_int(-48, t, d);
        v = lerp_int(-16, t, 80);
    }
    op_chara_hsv(effect_target_get_handle(-1), g_caster_hsv_palette, 0, s, v, 0);
    if (effect->hsvFrames <= 0) {
        effect_task_free(task);
    }
}
