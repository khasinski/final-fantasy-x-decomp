#include "scene_camera.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
extern int g_camera_marker_enabled;
extern char D_01B05C68[];
extern char D_01B05CA8[];
extern char D_01B05CD0[];
extern char D_01B05CE0[];
extern char D_01B05CF0[];
extern char D_01B05D00[];
extern char D_01B05D10[];
extern char D_01B05D28[];
extern char D_01B05D40[];
extern char D_01B05D58[];
extern char D_01B05D70[];
extern char D_01B05D80[];
extern char D_01B05D90[];
extern char D_01B05DA0[];
extern char D_01B05DB8[];
extern char D_01B05DC8[];
extern char D_01B05DD8[];
extern int g_effect_camera_id;
extern Vec3 D_01B074D0[];
extern Vec3 D_01B077D0[];
extern float D_01B07AD0[];
extern float D_01B07BD0[];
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
#define SHARED_S3 D_01B05CA8
#define SHARED_S4 D_01B05CD0
#define SHARED_S5 effect_camera_get_active_index
#define SHARED_S6 effect_camera_set_active
#define SHARED_S7 g_camera_marker_enabled
#define SHARED_S8 scene_camera_get_slot
#define SHARED_S9 D_01B05CE0
#define SHARED_S10 D_01B05CF0
#define SHARED_S11 vec3_dir_to_pitch_yaw
#define SHARED_S12 D_01B05D00
#define SHARED_S13 D_01B05D10
#define SHARED_S14 D_01B05D28
#define SHARED_S15 D_01B05D40
#define SHARED_S16 D_01B05D58
#define SHARED_S17 g_camera_edit_last_key
#define SHARED_S18 effect_camera_track_set_table
#define SHARED_S19 D_01B074D0
#define SHARED_S20 D_01B077D0
#define SHARED_S21 effect_camera_roll_set_table
#define SHARED_S22 D_01B07AD0
#define SHARED_S23 effect_camera_depth_set_table
#define SHARED_S24 D_01B07BD0
#define SHARED_S25 D_01B05D70
#define SHARED_S26 D_01B05D80
#define SHARED_S27 D_01B05D90
#define SHARED_S28 D_01B05DA0
#define SHARED_S29 effect_get_map_center
#define SHARED_S30 g_effect_camera_id
#define SHARED_S31 D_01B05C68
#define SHARED_S32 vec3_distance
#define SHARED_S33 D_01B05DB8
#define SHARED_S34 D_01B05DC8
#define SHARED_S35 D_01B05DD8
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
