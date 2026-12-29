#ifndef OVL_09206_EXTERNS_H
#define OVL_09206_EXTERNS_H

#include "shared/battle/effect_api.h"

/* Shared extern declarations for overlay container 09206. */
struct EffectCamera;
struct EffectTrack;
extern struct EffectTrack *effect_camera_get_track(struct EffectCamera *cam, int sel);

#endif /* OVL_09206_EXTERNS_H */
