#ifndef FFX_09441_SCENE_H
#define FFX_09441_SCENE_H

#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_emit_types.h"
#include "families/bushido/target_track.h"

/* The orbit and return callbacks reuse the same eight transform records. */
typedef struct {
    float matrix[4][4];
    float velocity[4], acceleration[4], rotation[4], position[4], scale[4];
    float angle, angularVelocity, angularAcceleration;
    float startRadius, endRadius;
    int frames, delay;
    u8 padAC[4];
} TargetMotion_09441;

typedef struct {
    P8PObj objects[5];
    P8PObj followers[8], impacts[8];
    float origin[4], center[4], destination[4];
    ColorTrack colors[3];
    TargetTrack tracks[8];
    P8Fade effects[2];
    u8 attachments[8][0x40];
    TargetMotion_09441 motion[8];
    P8Task *motionTask;
    float initialYaw, targetYaw;
    int turnFrames, moveFrames, characterKey, ready;
} SceneWork_09441;
typedef SceneWork_09441 SceneWork;

extern P8Motion g_caster_motion_seq;
extern SceneWork_09441 *g_scene;
extern P8PppMgr g_particle_mgr;
extern P8Targets g_targets;

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void effect_task_free(P8Task *);
void tornado_script_task(P8Task *);
void tornado_particle_task(P8Task *);
void tornado_targets_lift_task(P8Task *);
void tornado_targets_drop_task(P8Task *);
void tornado_target_track_pos(P8PObj *);
void tornado_target_hit_cb(P8PObj *);
P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
int particle_mgr_free(P8PppMgr *, P8PObj *);

void effect_target_get_pos(int, float *, int);
void effect_target_make_scale_rot_mtx(int, float (*)[4], float *);
void vec3_dir_to_pitch_yaw(float *, float *, float *);
void vec3_add_rotated_offset(float *, float *, float *);
void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
void effect_color_flash_start(ColorTrack *, int);

#endif
