#ifndef FFX_09437_SCENE_H
#define FFX_09437_SCENE_H

#include "shared/color/color_track.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/overdrive/overdrive_gs_globals.h"

struct Chr;

/* Work area of the Blitz Ace scene. The field names are guessed from their use. */
typedef struct {
    P8PObj particles[23];   /* 0x0000 */
    P8Mtx casterMatrix;     /* 0x1B50: the last row is the position */
    P8Vec casterRotation;   /* 0x1B90 */
    P8Vec casterPosition;   /* 0x1BA0 */
    P8Mtx ballMatrix;       /* 0x1BB0 */
    P8Vec ballRotation;     /* 0x1BF0 */
    P8Vec ballPosition;     /* 0x1C00 */
    P8Vec origin;           /* 0x1C10: where the caster stands before the scene */
    P8Vec approach;         /* 0x1C20: in front of the target */
    P8Vec pathStart;        /* 0x1C30: of the ball, later of the backflip */
    P8Vec pathEnd;          /* 0x1C40 */
    P8Vec shotRotation;     /* 0x1C50 */
    ColorTrack flash;       /* 0x1C60 */
    u8 pad1D00[0xD0];
    P8Fade fades[2];        /* 0x1DD0: dark, back to normal */
    u8 pad1E50[0xC0];
    float yaw;              /* 0x1F10: of the caster */
    int afterimage;         /* 0x1F14: -1 = none */
    int partner;            /* 0x1F18 */
    int partnerModel;       /* 0x1F1C: -1 = no partner */
    int partnerVoice;       /* 0x1F20 */
    int pathFrames;         /* 0x1F24: frames left on the path */
    int sparkDelay;         /* 0x1F28 */
    int flipFrames;         /* 0x1F2C */
    int finished;           /* 0x1F30 */
} BlitzAceWork;

extern BlitzAceWork *g_scene_work;
extern P8PppMgr g_particle_mgr;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern struct Chr *effect_target_get_handle(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_get_opt_pos(int, int, void *);
extern void vec3_add_rotated_offset(void *rotation, void *position, void *offset);
extern void effect_apply_damage_all(P8PObj *);

#endif
