#ifndef FFX_EGO_SCENE_CALLS_H
#define FFX_EGO_SCENE_CALLS_H

#include "shared/ego/camera/camera.h"
#include "shared/ego/objects.h"

/* Calls of the Ego runtime that the camera and scene tasks of the summons share, see task_and_control_init.h. */

extern void EgoCam_start_eye_ramp(void *);
extern void EgoCam_start_screen_offset(void *);
extern void EgoChr_cloth_reset(void *);
extern void EgoChr_play_motion(void *);
extern void EgoChr_set_draw_en_effect(void *);
extern void EgoChr_set_pos(void *);
extern void EgoChr_set_rot(void *);
extern void EgoChr_visit(void *);

/* The camera moves to `position`. */
static __inline__ void ego_cam_start_eye_ramp(EgoCam *cam, EgoFloat4 *position, float rate)
{
    struct { EgoCam *cam; EgoFloat4 *position; float rate; } m;
    m.cam = cam;
    m.position = position;
    m.rate = rate;
    EgoCam_start_eye_ramp(&m);
}

static __inline__ void ego_cam_start_screen_offset(EgoCam *cam, EgoFloat4 *offset, EgoFloat4 *rate, int mode)
{
    struct { EgoCam *cam; EgoFloat4 *offset, *rate; int mode; } m;
    m.cam = cam;
    m.offset = offset;
    m.rate = rate;
    m.mode = mode;
    EgoCam_start_screen_offset(&m);
}

static __inline__ void ego_chr_cloth_reset(EgoChr *chr)
{
    struct { EgoChr *chr; } m;
    m.chr = chr;
    EgoChr_cloth_reset(&m);
}

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion(&m);
}

static __inline__ void ego_chr_set_draw_en_effect(EgoChr *chr, int off)
{
    struct { EgoChr *chr; int off; } m;     /* the library passes off == 0 to Ch_DrawEnEffect */
    m.chr = chr;
    m.off = off;
    EgoChr_set_draw_en_effect(&m);
}

static __inline__ void ego_chr_set_pos(EgoChr *chr, EgoFloat4 *position)
{
    struct { EgoChr *chr; EgoFloat4 *position; } m;
    m.chr = chr;
    m.position = position;
    EgoChr_set_pos(&m);
}

static __inline__ void ego_chr_set_rot(EgoChr *chr, float yaw)
{
    struct { EgoChr *chr; float yaw; } m;
    m.chr = chr;
    m.yaw = yaw;
    EgoChr_set_rot(&m);
}

/* Updates the character now; objects that carry `mark` were visited already. */
static __inline__ void ego_chr_visit(EgoChr *chr, u8 mark)
{
    struct { EgoChr *chr; u8 done, mark; } m;
    m.chr = chr;
    m.mark = mark;
    EgoChr_visit(&m);
}

/* A position at the origin. */
static __inline__ void ego_vec_init_origin(EgoVec *position, EgoNode *parent)
{
    ego_vec_init(position, parent);
    position->v.x = 0.0f;
    position->v.y = 0.0f;
    position->v.z = 0.0f;
    position->v.w = 1.0f;
}

/* A rotation of zero. */
static __inline__ void ego_ivec_init_zero(EgoIVec *angles, EgoNode *parent)
{
    ego_ivec_init(angles, parent);
    angles->v.x = 0;
    angles->v.y = 0;
    angles->v.z = 0;
}

#endif
