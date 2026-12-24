#ifndef FFX_TARGET_SHADE_PULSE_H
#define FFX_TARGET_SHADE_PULSE_H

/* Tints one target and fades it back. The colours are scalars: they are
 * passed one by one to effect_target_set_shade_color. */
typedef struct TargetShadePulse {
    float shadeR, shadeG, shadeB;
    float endR, endG, endB;       /* 0x0C 1.0 from effect_target_shade_pulse_start */
    int shadeFadeFrames;          /* 0x18 */
    int shadeFadeDelay;           /* 0x1C */
    int endFadeFrames;            /* 0x20 */
    int endFadeDelay;             /* 0x24 */
    int targetIndex;              /* 0x28 -1 = caster */
    int endWait;                  /* 0x2C */
    unsigned short flags;         /* 0x30 0x8000 = finished */
} TargetShadePulse;

#endif
