#define DRAW_TEXTURED_MESH mesh_draw_animated_uv
#define GET_PROJECTION_MATRICES effect_copy_screen_camera_mtx
#define PROJECT_VERTICES vu0_project_points
#define MATERIAL_BLEND 0x0000008000000042ULL
#define MATERIAL_RED 0
#define MATERIAL_GREEN 128
#define MATERIAL_UV_SCALE 1.5f
#define MATERIAL_UV_ALPHA_ARGS float u, float v, int alpha
#include "shared/draw/animated_uv_mesh_draw.inc.c"
