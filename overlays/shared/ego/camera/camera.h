#ifndef FFX_EGO_CAMERA_H
#define FFX_EGO_CAMERA_H

#include "shared/ego/task_and_control_init.h"
#include "cam_type.h"

/* Calls of the camera of an effect (EgoCam), see task_and_control_init.h. */

extern int EgoCam_init(void *);
extern void EgoCam_set_eye_src(void *);
extern void EgoCam_set_target_src(void *);
extern void EgoCam_set_eye_damp(void *);
extern void EgoCam_set_target_damp(void *);
extern void EgoCam_set_roll(void *);
extern void EgoCam_set_screen_offset(void *);
extern void EgoCam_start_depth_ramp(void *);
extern void EgoCam_start_depth_ramp_apply(void *);
extern void EgoCam_init_no_pause(void *);
extern void EgoCam_start_orbit(void *);
extern void EgoCam_set_target(void *);
extern void EgoCam_set_target_goal(void *);
extern void EgoCam_set_eye(void *);
extern void EgoCam_set_flag(void *);
extern void EgoCam_detach(void *);
extern void EgoCam_free(void *);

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

/* Version that also sets the depth at once. */
static __inline__ void ego_cam_start_depth_ramp_apply(EgoCam *cam, float depth, float rate, u32 mode)
{
    struct { EgoCam *cam; float depth, rate; u32 mode; } m;
    m.cam = cam;
    m.depth = depth;
    m.rate = rate;
    m.mode = mode;
    EgoCam_start_depth_ramp_apply(&m);
}

/* Camera that also moves while the effects are paused. */
static __inline__ void ego_cam_init_no_pause(EgoCam *cam, EgoNode *parent, float depth)
{
    struct { EgoCam *cam; EgoNode *parent; float depth; } m;
    m.cam = cam;
    m.parent = parent;
    m.depth = depth;
    EgoCam_init_no_pause(&m);
}

static __inline__ void ego_cam_set_target(EgoCam *cam, EgoFloat4 *position)
{
    struct { EgoCam *cam; EgoFloat4 *position; } m;
    m.cam = cam;
    m.position = position;
    EgoCam_set_target(&m);
}

static __inline__ void ego_cam_set_target_goal(EgoCam *cam, EgoFloat4 *position)
{
    struct { EgoCam *cam; EgoFloat4 *position; } m;
    m.cam = cam;
    m.position = position;
    EgoCam_set_target_goal(&m);
}

static __inline__ void ego_cam_set_eye(EgoCam *cam, EgoFloat4 *position)
{
    struct { EgoCam *cam; EgoFloat4 *position; } m;
    m.cam = cam;
    m.position = position;
    EgoCam_set_eye(&m);
}

/* Only these two values occur here. The names are inferred, but the member has a type other than int: retail does not
 * keep its store in order with the stores to the angles. */
enum CamOrbitMode {
    CAM_ORBIT_START = 0,
    CAM_ORBIT_CHANGE = 1
};

/* The camera turns by `angles`, damped by `rates`. */
static __inline__ void ego_cam_start_orbit(EgoCam *cam, EgoInt4 *angles, EgoFloat4 *rates, int mode)
{
    struct { EgoCam *cam; EgoInt4 *angles; EgoFloat4 *rates; enum CamOrbitMode mode; } m;
    m.cam = cam;
    m.angles = angles;
    m.rates = rates;
    m.mode = mode;
    EgoCam_start_orbit(&m);
}

static __inline__ void ego_cam_set_flag(EgoCam *cam, u32 shift, u32 set)
{
    struct { EgoCam *cam; u32 shift; u32 set; } m;
    m.cam = cam;
    m.shift = shift;
    m.set = set;
    EgoCam_set_flag(&m);
}

static __inline__ void ego_cam_detach(EgoCam *cam)
{
    EgoCam *m = cam;
    EgoCam_detach(&m);
}

static __inline__ void ego_cam_free(EgoCam *cam)
{
    struct { EgoCam *cam; } m;
    m.cam = cam;
    EgoCam_free(&m);
}

#endif
