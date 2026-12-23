#ifndef FFX_EGO_SCENE_CALLS_H
#define FFX_EGO_SCENE_CALLS_H

#include "ego_camera.h"
#include "ego_objects.h"

/* Calls of the Ego runtime that the camera and scene tasks of the summons share, see ego_init.h. */

extern void EgdBlur2_detach(void *);    /* name inferred, the same code as EgoNode_detach, one copy per class */
extern void EgoCam_start_eye_ramp(void *);
extern void EgoCam_start_screen_offset(void *);
extern void EgoCam_free(void *);        /* empty in retail, name from its use only */
extern void EgoChr_cloth_reset(void *);
extern void EgoChr_play_motion(void *);
extern void EgoChr_set_draw_en_effect(void *);
extern void EgoChr_set_hide(void *);
extern void EgoChr_set_pos(void *);
extern void EgoChr_set_rot(void *);
extern void EgoChr_visit(void *);

static __inline__ void ego_blur_detach(BlurNode *blur)
{
    struct { BlurNode *blur; } m;
    m.blur = blur;
    EgdBlur2_detach(&m);
}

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

static __inline__ void ego_cam_free(EgoCam *cam)
{
    struct { EgoCam *cam; } m;
    m.cam = cam;
    EgoCam_free(&m);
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

static __inline__ void ego_chr_set_hide(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide(&m);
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

#endif
