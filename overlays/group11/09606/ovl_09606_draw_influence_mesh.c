#define DRAW_INFLUENCE_MESH func_01B00D00
#define DEPTH_PARAMS effect_get_fog_params
#define PROJECT_MATRICES effect_copy_screen_camera_mtx
#define LIGHT_MATRIX effect_get_light_dir_mtx
#define PROJECT_POINTS func_01B00C60
#define COMPUTE_ALPHA func_01B00B60
#include "../../draw_influence_mesh.inc.c"
