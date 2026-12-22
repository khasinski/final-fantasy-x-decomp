#include "blur_track.h"
#include "p8_types.h"
#include "ovl_resident.h"

extern void fn_ovl_37a0(P8Task *);

void ovl_09343_4e50(P8Task *t) {
    BlurTrack *b = t->arg.work;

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
            fn_ovl_37a0(t);
        }
    } else {
        b->remaining--;
    }
}
