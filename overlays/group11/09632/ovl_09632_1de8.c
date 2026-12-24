#include "common.h"
#include "ffx/op_timed.h"

#include "externs.h"

extern int g_warp_grid_hook_id;

extern void warp_grid_draw(float, int);

void yojimbo_summon_warp_grid_cb(void *arg0, void *arg1)
{
    DarkYojimboWork *s = g_scene_work;
    float f = 0.0f;
    int val = 128;

    if (s->warpFrames > 0) {
        s->warpFrames--;
    }

    switch (s->warpPhase) {
    case 0: {
        int c = s->warpFrames;
        int n = 50;
        float t;

        val = (c * 128) / n;
        t = (float)c / 50.0f;
        f = (1.0f - t) * 1.5707963705062866f + t * f;
        if (c == 0) {
            s->warpFrames = n;
            s->warpPhase = 1;
        }
        break;
    }
    case 1: {
        int c = s->warpFrames;
        int n = 50;
        float t;

        val = ((n - c) * 128) / n;
        t = (float)c / 50.0f;
        f = (1.0f - t) * f + t * 1.5707963705062866f;
        if (c == 0) {
            op_func_after_ot3d_free(g_warp_grid_hook_id);
            g_warp_grid_hook_id = -1;
            s->warpPhase++;
        }
        break;
    }
    }

    warp_grid_draw(f, val);
}
