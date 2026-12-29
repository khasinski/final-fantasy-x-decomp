#include "shared/camera/scene_camera.h"
#include "shared/math/effect_interpolation.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
extern int g_camera_marker_enabled;
extern char g_msg_field_len[];
extern char g_msg_camera_edit_head[];
extern char g_msg_camera_active[];
extern char g_msg_camera_move_eye[];
extern char g_msg_camera_move_ref[];
extern char g_msg_camera_log_frame[];
extern char g_msg_camera_log_angles[];
extern char g_msg_camera_log_eye[];
extern char g_msg_camera_log_ref[];
extern char g_msg_camera_log_dist[];
extern char g_msg_camera_angles[];
extern char g_msg_camera_eye[];
extern char g_msg_camera_ref[];
extern char g_msg_camera_dist[];
extern char g_msg_camera_key_eye[];
extern char g_msg_camera_key_ref[];
extern char g_msg_camera_edit_tail[];
extern int g_effect_camera_id;
extern Vec3 g_camera_edit_eyes[];
extern Vec3 g_camera_edit_refs[];
extern float g_camera_edit_rolls[];
extern float g_camera_edit_depths[];
extern int g_camera_edit_last_key;

u16 scene_pad_get_held(int);
u16 scene_pad_get_trigger(int);
int effect_camera_get_active_index(void);
int effect_camera_set_active(int);
SceneCamera *scene_camera_get_slot(int);
void vec3_dir_to_pitch_yaw(float *, float *, float *);
void effect_camera_track_set_table(SceneCamera *, int, Vec3 *, int, int);
void effect_camera_roll_set_table(SceneCamera *, float *, int, int);
void effect_camera_depth_set_table(SceneCamera *, float *, int, int);
void effect_get_map_center(float *);
float vec3_distance(float *, float *);

void op_num(const char *, ...);
void Cam_GetPos(int, int, float *, float *, float *);

#include "shared/debug/scene_camera_editor.inc.c"
