#ifndef FFX_09555_SCENE_H
#define FFX_09555_SCENE_H

#include "animated_trail.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_types.h"
#include "screen_projection.h"

struct Chr;

typedef struct MagusParticle MagusParticle;
typedef void (*MagusParticleFn)(MagusParticle *);

/* P8PObj with its vectors as plain arrays: the code of this scene does not match with the union P8Vec,
 * whose stores the compiler keeps in order with the integer stores around them. */
struct MagusParticle {
    u8 pad00[0x60];
    float scale[4];         /* 0x60 */
    u8 pad70[0x50];
    float rot[4];           /* 0xC0 */
    float trans[4];         /* 0xD0 */
    float offset[4];        /* 0xE0 */
    u8 padF0[0x14];
    MagusParticleFn on_tick;    /* 0x104 */
    u8 pad108[0x28];
};

typedef struct {
    P8Vec rotation;
    P8Vec position;
} MagusPose;

/* Work area of the scene that summons the Magus Sisters. The characters are the summoner, the three sisters
 * (left, center, right) and the three models of the sisters that the scene loads for itself.
 * The field names are guessed from their use. */
typedef struct {
    MagusParticle particles[20];  /* 0x0000 */
    P8Mtx chrMatrices[7];   /* 0x17C0: the last row is the position */
    MagusPose poses[7];     /* 0x1980 */
    P8Vec origin;           /* 0x1A60: where the summoner stands */
    P8Vec glideStart[3];    /* 0x1A70 */
    P8Vec glideEnd[3];      /* 0x1AA0 */
    ColorTrack flashes[2];  /* 0x1AD0 */
    P8Fade fades[2];        /* 0x1C10 */
    u8 pad1C90[0x70];
    ScreenProjection blurs[3];  /* 0x1D00: one for each sister */
    AnimatedTrail staffTrail;   /* 0x20C0 */
    float yaw;              /* 0x22F0: of the summoner */
    int domeFrames;         /* 0x22F4 */
    int trailFrames;        /* 0x22F8: before the trail of the staff gets shorter */
    int sparkFrames;        /* 0x22FC */
    int glideFrames[3];     /* 0x2300 */
    int finished;           /* 0x230C */
} MagusSummonWork;

/* The start of P8Targets */
typedef struct {
    int chr;                /* 0x00 */
    int count;              /* 0x04 */
    u8 *list;               /* 0x08 */
    int mode;               /* 0x0C */
    void *handle;           /* 0x10 */
    u8 ids[48];             /* 0x14 */
    sptr handles[48];       /* 0x44: characters, indexed by chr id */
} MagusTargets;

extern MagusSummonWork *g_scene_work;
extern MagusTargets g_targets;
extern P8PppMgr g_particle_mgr;

extern int particle_mgr_start(P8PppMgr *, MagusParticle *, int, int, int, MagusParticleFn, float);
extern void particle_mgr_free(P8PppMgr *, MagusParticle *);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

#endif
