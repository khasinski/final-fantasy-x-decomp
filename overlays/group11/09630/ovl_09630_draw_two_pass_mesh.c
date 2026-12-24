#define DRAW_TWO_PASS_MESH mesh_draw_two_pass
#define TEXTURE_TABLE g_effect_oef2_data
#define GET_PROJECTION_MATRICES effect_copy_screen_camera_mtx
#define LIGHT_MATRIX effect_get_light_dir_mtx
#define PROJECT_VERTICES vu0_project_points
#include "../../draw_two_pass_mesh.inc.c"
