#define PACKED_SIGNED_UV
#define DRAW_INFLUENCE_MESH mesh_draw_influence_spheres
#define DEPTH_PARAMS effect_get_fog_params
#define PROJECT_MATRICES effect_copy_screen_camera_mtx
#define LIGHT_MATRIX effect_get_light_dir_mtx
#define PROJECT_POINTS vu0_project_points_depth
#define COMPUTE_ALPHA mesh_fade_points_by_spheres
#include "../../draw_influence_mesh.inc.c"
