#ifndef FFX_09555_SCENE_H
#define FFX_09555_SCENE_H

#include "../../magus_summon_work.h"

struct Chr;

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
