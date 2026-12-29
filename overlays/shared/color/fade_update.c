#include "shared/sound/sound_and_fade.h"
#include "shared/battle/resident_api.h"
/* Shared 09116-family fade task tick (448 B, 91 containers). */

extern void effect_task_free(P8Task *);

void effect_screen_fade_task(P8Task *task)
{
    P8Fade *f = task->arg.work;
    float col[4];
    int bg[4];
    float ratio;
    float inv;

    if (f->delay > 0) {
        f->delay--;
        return;
    }
    f->remaining--;
    ratio = (float)f->remaining / (float)f->duration;
    inv = 1.0f - ratio;
    col[0] = f->end[0] * inv + f->start[0] * ratio;
    col[1] = f->end[1] * inv + f->start[1] * ratio;
    col[2] = f->end[2] * inv + f->start[2] * ratio;
    col[3] = f->end[3] * inv + f->start[3] * ratio;
    yiSetColorScale(col);
    if (f->changeBackground == 1) {
        bg[0] = (f->backgroundStart[0] * f->remaining + f->backgroundEnd[0] * (f->duration - f->remaining)) / f->duration;
        bg[1] = (f->backgroundStart[1] * f->remaining + f->backgroundEnd[1] * (f->duration - f->remaining)) / f->duration;
        bg[2] = (f->backgroundStart[2] * f->remaining + f->backgroundEnd[2] * (f->duration - f->remaining)) / f->duration;
        bg[3] = (f->backgroundStart[3] * f->remaining + f->backgroundEnd[3] * (f->duration - f->remaining)) / f->duration;
        yiSetColorOffset(bg);
    }
    if (f->remaining <= 0) {
        effect_task_free(task);
    }
}
