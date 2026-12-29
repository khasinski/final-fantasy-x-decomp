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

#define SHARED_FN scene_camera_update_slot
#define SHARED_S1 effect_camera_track_step_checked
#define SHARED_S2 effect_camera_roll_step_checked
#define SHARED_S3 effect_camera_depth_step_checked
#define SHARED_S4 effect_camera_shake_apply
#define SHARED_S5 g_msg_camera_bad_mode
#define SHARED_S6 effect_debug_error_screen
#define SHARED_S7 g_kacam_file_name
#define SHARED_S8 g_effect_camera_id
#define SHARED_S9 effect_get_map_center
#define SHARED_S10 g_msg_field_len
#define SHARED_S11 vec3_distance
#include "shared/camera/scene_camera_update_slot.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
