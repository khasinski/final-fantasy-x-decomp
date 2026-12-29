#ifndef FFX_EGO_BG_VAL_L_H
#define FFX_EGO_BG_VAL_L_H

#include "shared/ego/task_and_control_init.h"

/* Light of the battle map with a background color, a larger version of EgoBgVal (ModelLight). */
typedef struct EgoBgValL {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 scale;            /* 0x20 of the colors of the map */
    EgoFloat4 targetScale;      /* 0x30 */
    EgoFloat4 scaleDelta;       /* 0x40 */
    EgoFloat4 fogScale;         /* 0x50 */
    EgoFloat4 targetFogScale;   /* 0x60 */
    EgoFloat4 fogScaleDelta;    /* 0x70 */
    EgoFloat4 fog;              /* 0x80 original color */
    EgoFloat4 color;            /* 0x90 of the background */
    EgoFloat4 colorDelta;       /* 0xA0 */
    EgoFloat4 originalColor;    /* 0xB0 */
    EgoInt4 mapColor;           /* 0xC0 */
    float rate, progress;       /* 0xD0 */
    float endThreshold;         /* 0xD8 */
    float darkThreshold;        /* 0xDC */
    float colorProgress, colorRate; /* 0xE0 */
    u32 flags;                  /* 0xE8 */
    u8 padEC[4];
} EgoBgValL;

extern void EgoBgValL_init(void *);
extern void EgoBgValL_start_fade(void *);
extern void EgoBgValL_start_fade_with_threshold(void *);
extern void EgoBgValL_start_color_fade(void *);

static __inline__ void ego_bg_val_l_init(EgoBgValL *light, EgoNode *parent)
{
    struct { EgoBgValL *light; EgoNode *parent; } m;
    m.light = light;
    m.parent = parent;
    EgoBgValL_init(&m);
}

static __inline__ void ego_bg_val_l_start_fade(EgoBgValL *light, int mode, float rate)
{
    struct { EgoBgValL *light; int mode; float rate; } m;
    m.light = light;
    m.mode = mode;
    m.rate = rate;
    EgoBgValL_start_fade(&m);
}

static __inline__ void ego_bg_val_l_start_fade_with_threshold(EgoBgValL *light, int mode, float rate,
                                                              float endThreshold)
{
    struct { EgoBgValL *light; int mode; float rate, endThreshold; } m;
    m.light = light;
    m.mode = mode;
    m.rate = rate;
    m.endThreshold = endThreshold;
    EgoBgValL_start_fade_with_threshold(&m);
}

/* Fades the background to `color`, or with `restore` to the original color. */
static __inline__ void ego_bg_val_l_start_color_fade(EgoBgValL *light, EgoFloat4 *color, float rate, int restore)
{
    struct { EgoBgValL *light; EgoFloat4 *color; float rate; int restore; } m;
    m.light = light;
    m.color = color;
    m.rate = rate;
    m.restore = restore;
    EgoBgValL_start_color_fade(&m);
}

#endif
