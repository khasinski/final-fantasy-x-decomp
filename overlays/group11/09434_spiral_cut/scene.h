#ifndef OVL_09434_SCENE_H
#define OVL_09434_SCENE_H

#include "shared/battle/effect_types.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/sound/hit_sound.h"
#include "shared/color/color_track.h"

/* Work memory of the Spiral Cut scene. */
typedef struct {
    P8PObj parts[9];            /* 0x000; 0: impact, 4: impact of a miss, 5 to 8: on bone 3 during the leap */
    float origin[4];            /* 0xAB0; where the caster stood at the start */
    float target[4];            /* 0xAC0 */
    ColorTrack impactFlash;     /* 0xAD0 */
    P8Fade leapFade;            /* 0xB70 */
    P8Fade impactFade;          /* 0xBB0 */
    P8SoundFollower casterSound; /* 0xBF0 */
    u8 padC4C[4];
    P8HitSound impactSound;     /* 0xC50 */
    float jumpHeight;           /* 0xC90 */
    float yaw;                  /* 0xC94; of the caster */
    int leapFramesLeft;         /* 0xC98 */
    int afterimageId;           /* 0xC9C */
    int savedGravity;           /* 0xCA0; what effect_target_set_gravity returned */
    int success;                /* 0xCA4; selects the impact and its sounds */
    int done;                   /* 0xCA8; the script has ended */
} SpiralCutScene;

extern SpiralCutScene *g_scene_work;

#endif
