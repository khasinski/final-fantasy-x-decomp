#include "common.h"
#include "shared/battle/resident_api.h"

extern float g_path_points[10][4];
extern float g_path_point_index;
extern float g_path_frames;
extern float g_path_paused;
extern int g_effect_frame;
extern float g_path_t;
extern u8 g_spirit_path_pos;
extern float g_path_spline_table[];
extern char g_msg_s1_path2_init[];

extern int effect_debug_log(char *, ...);
extern void func_01B033E8(void *, int, int, float, int, float);
extern void effect_debug_draw_point(void *, float);
extern void op_spline_xyz(void *, float, void *, void *, int);

int yu_yevon_s1_path2_init(void)
{
    effect_debug_log(g_msg_s1_path2_init, g_effect_frame);
    op_spline_xyz_table(g_path_spline_table, g_path_points[0], 3);
    g_path_t = 0.0f;
    return 1;
}

#define SHARED_FN yu_yevon_s1_path2_update
#include "yu_yevon_spirit_path.inc.c"
#undef SHARED_FN
