#ifndef FFX_09563_SCENE_H
#define FFX_09563_SCENE_H

#include "shared/camera/scene_camera.h"
#include "ffx/particle_slot.h"

/* Particles and camera keys of the event scene. The field names are guessed from their use. */

struct Chr;

/* mode 0: at a bone (or between two bones), 1: turned with the bone, 2: fixed in view space */
typedef struct {
    u8 mode;
    u8 pad01[3];
    int bone;                   /* 0x04: -1 = none, the offset is the position */
    int secondBone;             /* 0x08: -1 = none */
    u8 pad0C[4];
    float offset[4];            /* 0x10 */
    Slot80 slot;                /* 0x20 */
} EventParticle;

typedef struct {
    struct Chr *character;
    s16 yaw;                    /* 0x04: of the character, 0x10000 = full turn */
    u8 pad06[0x0A];
    EventParticle objs[12];     /* 0x10 */
} EventParticleGroup;

/* One camera movement: paths of the eye and of the point it looks at, depth and roll from [0] to [1]. */
typedef struct {
    CameraPoint *eyePoints;
    int eyeCount;               /* 0x04 */
    CameraPoint *refPoints;     /* 0x08 */
    int refCount;               /* 0x0C */
    float *ease;                /* 0x10: 0 = linear */
    float depth[2];             /* 0x14 */
    float roll[2];              /* 0x1C */
    int nextFrame;              /* 0x24: the next key starts here */
    int endFrame;               /* 0x28: the movement ends here */
} CameraKeyframe;

#if defined(__R5900__)
typedef char EventSceneLayout[
    sizeof(EventParticle) == 0xA0 && sizeof(EventParticleGroup) == 0x790 &&
    offsetof(CameraKeyframe, endFrame) == 0x28 && sizeof(CameraKeyframe) == 0x2C ? 1 : -1];
#endif

extern EventParticleGroup g_particle_groups[2];
extern CameraKeyframe *g_camera_keyframe;
extern int g_camera_keyframe_frames;
extern int g_camera_keyframe_index;

extern void event_particle_group_reset(EventParticleGroup *);
extern void event_particle_group_bind_chr(EventParticleGroup *, int);
extern void event_particle_group_update(EventParticleGroup *);
extern int scene_camera_apply_keyframe(CameraKeyframe *);
extern void scene_camera_seq_start(CameraKeyframe *);

#endif
