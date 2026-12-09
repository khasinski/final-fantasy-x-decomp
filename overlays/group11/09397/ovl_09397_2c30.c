#include "common.h"

typedef struct {
    u8 pad0000[0x1444];
    int framesRemaining;
} FadeEffect;

extern FadeEffect *D_01B09E00;
extern void *D_01B09E08;
extern void *func_01B03518(int actor);
extern void op_chara_hsv(void *character, void *buffer, int hue, int saturation, int value, int flags);
extern void func_01B05D10(void *task);

void func_01B02C30(void *task)
{
    FadeEffect *effect = D_01B09E00;
    /* DEBT(REG): Keep remaining in $4 for the assignment from effect->framesRemaining. */
    register int remaining __asm__("$4");
    int duration;
    int elapsed;
    int targetValue;
    int targetSaturation;
    int saturation, value;
    /* DEBT(REG): Keep durationAtCall in $2 for the assignment from duration. */
    register int durationAtCall __asm__("$2");
    /* DEBT(REG): Keep actor in $4 for the assignment from -1. */
    register int actor __asm__("$4");

    remaining = effect->framesRemaining;
    if (remaining > 0) {
        /* DEBT(REG): Keep next in $2 for the assignment to effect->framesRemaining. */
        register int next __asm__("$2") = remaining - 1;
        effect->framesRemaining = next;
        remaining = next;
    }

    duration = 80;
    targetValue = -16;
    elapsed = duration - remaining;
    targetSaturation = -48;
    saturation = elapsed * targetSaturation;
    value = elapsed * targetValue;
    value /= duration;
    saturation /= duration;

    actor = -1;
    /* The original keeps a second copy of the duration in v0 until the lookup. */
    durationAtCall = duration;
    /* DEBT(ORDER): Require durationAtCall at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "r"(durationAtCall));
    op_chara_hsv(func_01B03518(actor), D_01B09E08, 0, saturation, value, 0);
    if (effect->framesRemaining <= 0) {
        func_01B05D10(task);
    }
}
