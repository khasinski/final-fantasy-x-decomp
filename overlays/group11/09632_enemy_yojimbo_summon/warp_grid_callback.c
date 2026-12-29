#include "common.h"
#include "ffx/op_timed.h"

#include "scene_work.h"

extern int g_warp_grid_hook_id;

extern void warp_grid_draw(float, int);

void yojimbo_summon_warp_grid_cb(void *unused0, void *unused1)
{
    YojimboScene *scene = g_scene_work;
    float angle = 0.0f;
    int intensity = 128;

    if (scene->warpGridFramesLeft > 0) {
        scene->warpGridFramesLeft--;
    }

    switch (scene->warpGridPhase) {
    case 0: {
        int framesLeft = scene->warpGridFramesLeft;
        int duration = 50;
        float remaining;

        intensity = (framesLeft * 128) / duration;
        remaining = (float)framesLeft / 50.0f;
        angle = (1.0f - remaining) * 1.5707963705062866f + remaining * angle;
        if (framesLeft == 0) {
            scene->warpGridFramesLeft = duration;
            scene->warpGridPhase = 1;
        }
        break;
    }
    case 1: {
        int framesLeft = scene->warpGridFramesLeft;
        int duration = 50;
        float remaining;

        intensity = ((duration - framesLeft) * 128) / duration;
        remaining = (float)framesLeft / 50.0f;
        angle = (1.0f - remaining) * angle + remaining * 1.5707963705062866f;
        if (framesLeft == 0) {
            op_func_after_ot3d_free(g_warp_grid_hook_id);
            g_warp_grid_hook_id = -1;
            scene->warpGridPhase++;
        }
        break;
    }
    }

    warp_grid_draw(angle, intensity);
}
