#ifndef FFX_OVERLAY_TARGET_SPREAD_H
#define FFX_OVERLAY_TARGET_SPREAD_H

extern float rcefTargetGetAngle(int);
extern float rcAngleDiff(float, float);

/* Expand the angular extent of the effect to include the next target. */
static inline float targetSpread(int index, float baseAngle, float spread)
{
    /* DEBT(REG): Copy the angle from f0 to f1 before comparing against the running maximum. */
    register float angle __asm__("$f1") = rcAngleDiff(rcefTargetGetAngle(index), baseAngle);

    if (spread < angle) {
        spread = angle;
    }
    return spread;
}

#endif
