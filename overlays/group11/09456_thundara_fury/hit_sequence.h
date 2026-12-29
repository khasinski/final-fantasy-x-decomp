#ifndef FFX_09456_FURY_SCENE_H
#define FFX_09456_FURY_SCENE_H

#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"

/* Scenes that strike random targets many times (09456, 09469). The field names are guessed from their use. */

enum { FURY_HIT_FREE = 255 };

/* One running strike */
typedef struct {
    u8 pad000[0x2DC];
    int state;                  /* 0x2DC: FURY_HIT_FREE = not in use */
    u8 pad2E0[0x40];
} FuryHit;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float chances[8];           /* 0x1C: share of each target in the strikes that are left */
    int timer;                  /* 0x3C: frames to the next strike */
    int frame;                  /* 0x40 */
    int total;                  /* 0x44: strikes left */
    int counts[10];             /* 0x48: strikes left per target */
    FuryHit hits[6];            /* 0x70 */
} FuryScene;

extern int g_effect_id, g_caster_id;
extern EgoNode g_scene_root;    /* parent of the transforms */
extern EgoNode g_effect_root;   /* parent of the drawn objects */
extern EgoTgts g_target_group;
extern ModelLight g_bg_light;

#endif
