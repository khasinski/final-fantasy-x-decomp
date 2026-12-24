#ifndef FFX_09555_SCENE_H
#define FFX_09555_SCENE_H

#include "../../magus_summon_work.h"

struct Chr;

extern MagusSummonWork *g_scene_work;
extern EffectTargetTable g_targets;
extern P8PppMgr g_particle_mgr;

extern MagusParticle *particle_mgr_start(P8PppMgr *, MagusParticle *, int, int, int, MagusParticleFn, float);
extern int particle_mgr_free(P8PppMgr *, MagusParticle *);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

#endif
