#include "blur_track.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"


void effect_screen_blur_task(P8Task *task) {
    BlurTrack *b = task->arg.work;

    if (b->delay > 0) {
        b->delay--;
        return;
    }
    Sg_Blur((b->start * b->remaining + b->end * (b->duration - b->remaining)) / b->duration);
    if (b->remaining == 0) {
        if (b->onFinish != 0) {
            b->onFinish(b);
        }
        if ((b->flags & 1) == 0) {
            b->flags |= 0x8000;
            effect_task_free(task);
        }
    } else {
        b->remaining--;
    }
}
