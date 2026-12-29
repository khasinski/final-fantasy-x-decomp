#ifndef FFX_MAGUS_SUMMON_WORK_H
#define FFX_MAGUS_SUMMON_WORK_H

#include "magus_scene.h"

/* Work area of the scene that summons the Magus Sisters. The characters are the summoner, the three sisters
 * (left, center, right) and the three models of the sisters that the scene loads for itself.
 * The field names are guessed from their use. */
typedef struct {
    MagusParticle particles[20];  /* 0x0000 */
    P8Mtx chrMatrices[7];   /* 0x17C0: the last row is the position */
    MagusPose poses[7];     /* 0x1980: summoner, places of the left, center and right sister, their models */
    P8Vec origin;           /* 0x1A60: where the summoner stands */
    P8Vec glideStart[3];    /* 0x1A70: left, center, right */
    P8Vec glideEnd[3];      /* 0x1AA0 */
    ColorTrack flashes[2];  /* 0x1AD0 */
    P8Fade fades[2];        /* 0x1C10: 0 changes at once, 1 over time */
    u8 pad1C90[0x70];
    ScreenProjection blurs[3];  /* 0x1D00: one for each sister */
    AnimatedTrail staffTrail;   /* 0x20C0 */
    float yaw;              /* 0x22F0: of the summoner */
    int domeFrames;         /* 0x22F4 */
    int trailFrames;        /* 0x22F8: before the trail of the staff gets shorter */
    int sparkFrames;        /* 0x22FC */
    int glideFrames[3];     /* 0x2300: frames left */
    int finished;           /* 0x230C */
} MagusSummonWork;

#endif
