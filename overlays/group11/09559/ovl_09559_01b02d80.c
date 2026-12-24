#include "scene_camera.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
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

int scene_pad_get_held(int);
int scene_pad_get_trigger(int);
int effect_camera_get_active_index(void);
void effect_camera_set_active(int);
SceneCamera *scene_camera_get_slot(int);
void vec3_dir_to_pitch_yaw(float *, float *, float *);
void effect_camera_track_set_table(SceneCamera *, int, Vec3 *, int, int);
void effect_camera_roll_set_table(SceneCamera *, float *, int, int);
void effect_camera_depth_set_table(SceneCamera *, float *, int, int);
void effect_get_map_center(float *);
float vec3_distance(float *, float *);

void op_num(const char *, ...);
double fptodp(float);
void Cam_GetPos(int, int, float *, float *, float *);

static inline void wrap_add(float *p, float d)
{
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

#define SHARED_FN scene_camera_debug_edit_update
#define SHARED_S1 scene_pad_get_held
#define SHARED_S2 scene_pad_get_trigger
#define SHARED_S3 g_msg_camera_edit_head
#define SHARED_S4 g_msg_camera_active
#define SHARED_S5 effect_camera_get_active_index
#define SHARED_S6 effect_camera_set_active
#define SHARED_S7 g_camera_marker_enabled
#define SHARED_S8 scene_camera_get_slot
#define SHARED_S9 g_msg_camera_move_eye
#define SHARED_S10 g_msg_camera_move_ref
#define SHARED_S11 vec3_dir_to_pitch_yaw
#define SHARED_S12 g_msg_camera_log_frame
#define SHARED_S13 g_msg_camera_log_angles
#define SHARED_S14 g_msg_camera_log_eye
#define SHARED_S15 g_msg_camera_log_ref
#define SHARED_S16 g_msg_camera_log_dist
#define SHARED_S17 g_camera_edit_last_key
#define SHARED_S18 effect_camera_track_set_table
#define SHARED_S19 g_camera_edit_eyes
#define SHARED_S20 g_camera_edit_refs
#define SHARED_S21 effect_camera_roll_set_table
#define SHARED_S22 g_camera_edit_rolls
#define SHARED_S23 effect_camera_depth_set_table
#define SHARED_S24 g_camera_edit_depths
#define SHARED_S25 g_msg_camera_angles
#define SHARED_S26 g_msg_camera_eye
#define SHARED_S27 g_msg_camera_ref
#define SHARED_S28 g_msg_camera_dist
#define SHARED_S29 effect_get_map_center
#define SHARED_S30 g_effect_camera_id
#define SHARED_S31 g_msg_field_len
#define SHARED_S32 vec3_distance
#define SHARED_S33 g_msg_camera_key_eye
#define SHARED_S34 g_msg_camera_key_ref
#define SHARED_S35 g_msg_camera_edit_tail
#include "shared/func_01B02D80_09559.inc.c"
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
#undef SHARED_S12
#undef SHARED_S13
#undef SHARED_S14
#undef SHARED_S15
#undef SHARED_S16
#undef SHARED_S17
#undef SHARED_S18
#undef SHARED_S19
#undef SHARED_S20
#undef SHARED_S21
#undef SHARED_S22
#undef SHARED_S23
#undef SHARED_S24
#undef SHARED_S25
#undef SHARED_S26
#undef SHARED_S27
#undef SHARED_S28
#undef SHARED_S29
#undef SHARED_S30
#undef SHARED_S31
#undef SHARED_S32
#undef SHARED_S33
#undef SHARED_S34
#undef SHARED_S35
