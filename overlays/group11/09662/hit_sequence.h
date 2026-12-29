#ifndef OVL_09662_MULTI_HIT_SCENE_H
#define OVL_09662_MULTI_HIT_SCENE_H

#include "shared/particle/burst_work.h"
#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"

/* Scene of Heat Blaster (09662, 09718) and Fira Fury (09455): the hits are shared out among the targets at random. */

enum { BURST_FREE = 255 };      /* MultiHitBurst.state */

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float shares[8];            /* 0x1C; part of the remaining hits that belongs to each target */
    int delay;                  /* 0x3C; frames until the next hit */
    int frame;                  /* 0x40 */
    int hitsLeft;               /* 0x44; of all targets */
    int targetHitsLeft[8];      /* 0x48 */
    u8 pad68[8];
    MultiHitBurst bursts[6];    /* 0x070 */
} MultiHitScene;

extern EgoTgts g_target_group;
extern ModelLight g_bg_light;
extern int g_effect_id;
extern int g_caster_id;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

extern void heat_blaster_burst_start(MultiHitBurst *burst, EgoChr *target, float size);

#endif
