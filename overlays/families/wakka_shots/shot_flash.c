#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shared/battle/resident_api.h"

extern void *op_flash_ot(u8 *p, u32 col, u8 alphaLow, u8 alphaHigh);

void effect_color_flash_task_gated(P8Task *task) {
    ColorTrack *fade = task->arg.work;

    if (fade->delay > 0) {
        if (Sg_GetCurExecFrames() != 0) {
            fade->delay--;
        }
        return;
    }

    if (fade->remaining == 0) {
        if (fade->hold == 0) {
            effect_task_free(task);
            return;
        }
        if (Sg_GetCurExecFrames() != 0) {
            fade->hold--;
        }
    } else {
        if (Sg_GetCurExecFrames() != 0) {
            fade->remaining--;
        }
    }

    {
        ShapeColor col;
        u8 *rgba = col.rgba;

        rgba[0] = (fade->start[0] * fade->remaining + fade->end[0] * (fade->duration - fade->remaining)) / fade->duration;
        rgba[1] = (fade->start[1] * fade->remaining + fade->end[1] * (fade->duration - fade->remaining)) / fade->duration;
        rgba[2] = (fade->start[2] * fade->remaining + fade->end[2] * (fade->duration - fade->remaining)) / fade->duration;
        rgba[3] = (fade->start[3] * fade->remaining + fade->end[3] * (fade->duration - fade->remaining)) / fade->duration;
        op_flash_ot((u8 *)fade, col.packed, fade->blend, fade->fix);
    }
}
