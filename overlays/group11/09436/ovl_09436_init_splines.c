#define SCALE_REGISTER "$2"
#define RENDER_OFFSET 0x170
#define TRACK_OFFSET 0x11A0
#define SPLINE_ARRAY 0x1220
#define INIT_SPLINES energy_rain_start_beams
#define WORK g_scene_work
#define RESOURCES g_particle_mgr
#define GET_RESOURCE particle_mgr_get_shape_anim
#define GET_ANGLES vec3_dir_to_pitch_yaw
#define INIT_RENDER animated_trail_init
#define UPDATE_SPLINES energy_rain_beams_task
#define QUEUE_UPDATE effect_task_enqueue
#define CREATE_UPDATE effect_task_alloc
#define INIT_TRACK effect_screen_fade_gray_start
#define OFFSET_VECTOR offsetPtr
#define ROTATED_VECTOR rotatedPtr
#define COLOR_COMPONENT color
#include "../../init_splines.inc.c"
