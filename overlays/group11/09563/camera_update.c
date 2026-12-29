#include "shared/camera/scene_camera.h"

extern char g_msg_camera_bad_mode[];
extern char g_kacam_file_name[];
extern char g_msg_field_len[];
extern int g_effect_camera_id;

int Sg_GetCurExecFrames(void);
void effect_camera_track_step_checked(CameraTrack *, float *);
void effect_camera_roll_step_checked(CameraRoll *, float *);
void effect_camera_depth_step_checked(CameraDepth *, float *);
void effect_camera_shake_apply(void *);
int printf(const char *, ...);
void effect_debug_error_screen(int, const char *, int);
void sceVu0ApplyMatrix(void *, void *, void *);
void MsCameraSetRect(int, int, void *);
void MsCameraSetRoll(int, float);
void MsCameraSetScrDpt(int, float);
void effect_get_map_center(void *);
void Cam_GetPos(u32, int, float *, float *, float *);
float vec3_distance(void *, void *);
void op_num(const char *, ...);

#include "shared/camera/scene_camera_update_slot.inc.c"
