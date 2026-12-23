#ifndef FFX_EGO_CAMERA_H
#define FFX_EGO_CAMERA_H

#include "ego_init.h"

/* Calls of the camera of an effect (EgoCam), see ego_init.h. */

typedef struct EgoCam {
    EgoNode node;
    u8 pad1C[0x124];
} EgoCam;

extern void EgoCam_init(void *);
extern void EgoCam_set_eye_src(void *);
extern void EgoCam_set_target_src(void *);
extern void EgoCam_set_eye_damp(void *);
extern void EgoCam_set_target_damp(void *);
extern void EgoCam_set_roll(void *);
extern void EgoCam_set_screen_offset(void *);
extern void EgoCam_start_depth_ramp(void *);

/* `depth` is the distance of the projection plane. */
static __inline__ void ego_cam_init(EgoCam *cam, EgoNode *parent, float depth)
{
    struct { EgoCam *cam; EgoNode *parent; float depth; } m;
    m.cam = cam;
    m.parent = parent;
    m.depth = depth;
    EgoCam_init(&m);
}

/* The camera stands at `source`. */
static __inline__ void ego_cam_set_eye_src(EgoCam *cam, EgoVec *source)
{
    struct { EgoCam *cam; EgoVec *source; } m;
    m.cam = cam;
    m.source = source;
    EgoCam_set_eye_src(&m);
}

/* The camera looks at `source`. */
static __inline__ void ego_cam_set_target_src(EgoCam *cam, EgoVec *source)
{
    struct { EgoCam *cam; EgoVec *source; } m;
    m.cam = cam;
    m.source = source;
    EgoCam_set_target_src(&m);
}

static __inline__ void ego_cam_set_eye_damp(EgoCam *cam, float damp)
{
    struct { EgoCam *cam; float damp; } m;
    m.cam = cam;
    m.damp = damp;
    EgoCam_set_eye_damp(&m);
}

static __inline__ void ego_cam_set_target_damp(EgoCam *cam, float damp)
{
    struct { EgoCam *cam; float damp; } m;
    m.cam = cam;
    m.damp = damp;
    EgoCam_set_target_damp(&m);
}

/* `angle`: 0x10000 = full turn. */
static __inline__ void ego_cam_set_roll(EgoCam *cam, int angle)
{
    struct { EgoCam *cam; int angle; } m;
    m.cam = cam;
    m.angle = angle;
    EgoCam_set_roll(&m);
}

static __inline__ void ego_cam_set_screen_offset(EgoCam *cam, EgoFloat4 *offset)
{
    struct { EgoCam *cam; EgoFloat4 *offset; } m;
    m.cam = cam;
    m.offset = offset;
    EgoCam_set_screen_offset(&m);
}

static __inline__ void ego_cam_start_depth_ramp(EgoCam *cam, float depth, float rate, u32 mode)
{
    struct { EgoCam *cam; float depth, rate; u32 mode; } m;
    m.cam = cam;
    m.depth = depth;
    m.rate = rate;
    m.mode = mode;
    EgoCam_start_depth_ramp(&m);
}

#endif
