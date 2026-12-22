#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoChr_cloth_reset(void *);
void EgoChr_calc_elements(void *);
void EgoChr_get_scale(void *);
void EgoChr_get_clamped_width(void *);
void EgoChr_set_gravity(void *);
void EgoChr_set_clip(void *);
void EgoChr_set_draw_situation(void *);
void EgoChr_set_draw_en_effect(void *);
void EgoChr_set_hide(void *);
void EgoChr_set_shade_color(void *);
void EgoChr_start_bounce(void *);
void EgoChr_set_pos(void *);
void EgoChr_set_org_mtx(void *);
void EgoChr_clear_org_mtx(void *);
void EgoChr_start_return_lerp(void *);
void EgoChr_start_lerp_to(void *);
void EgoChr_start_lerp_offset(void *);
void EgoChr_get_dist_to_chr(void *);
void EgoChr_calc_arc_height_to_chr(void *);
void EgoChr_calc_arc_height_to_pos(void *);
void EgoChr_get_yaw16_to_pos(void *);
void EgoChr_get_yaw16(void *);
void EgoChr_face_pos(void *);
void EgoChr_set_rot(void *);
void EgoChr_start_motion_move(void *);
void EgoChr_start_motion_move_delayed(void *);
void EgoChr_set_transparent(void *);
void EgoChr_check_motion(void *);
void EgoChr_play_motion(void *);
void EgoChr_play_motion_loop(void *);
void EgoChr_play_motion_then_loop(void *);
void EgoChr_get_top_pos(void *);
void EgoChr_get_btl_pos(void *);
void EgoChr_get_ground_pos(void *);
void EgoChr_get_center_pos(void *);
void EgoChr_get_optpos17(void *);
void EgoChr_get_optpos17_grounded(void *);
void EgoChr_get_pos(void *);
void EgoChr_get_bone_pos(void *);
void EgoChr_get_bottom_pos(void *);
void EgoChr_get_optpos(void *);
void EgoChr_get_bone_mtx(void *);
void EgoChr_get_root_mtx(void *);

void func_01B04028(void *arg)
{
    EgoChr_cloth_reset(arg);
}

void func_01B04060(void *arg)
{
    EgoChr_calc_elements(arg);
}

void func_01B04098(void *arg)
{
    EgoChr_get_scale(arg);
}

void func_01B040D0(void *arg)
{
    EgoChr_get_clamped_width(arg);
}

void func_01B04108(void *arg)
{
    EgoChr_set_draw_en_effect(arg);
}

void func_01B04140(void *arg)
{
    EgoChr_set_gravity(arg);
}

void func_01B04178(void *arg)
{
    EgoChr_set_clip(arg);
}

void func_01B041B0(void *arg)
{
    EgoChr_set_draw_situation(arg);
}

void func_01B041E8(void *arg)
{
    EgoChr_set_hide(arg);
}

void func_01B04220(void *arg)
{
    EgoChr_set_shade_color(arg);
}

void func_01B04258(void *arg)
{
    EgoChr_start_bounce(arg);
}

void func_01B04290(void *arg)
{
    EgoChr_set_org_mtx(arg);
}

void func_01B042C8(void *arg)
{
    EgoChr_start_return_lerp(arg);
}

void func_01B04300(void *arg)
{
    EgoChr_start_lerp_to(arg);
}

void func_01B04338(void *arg)
{
    EgoChr_start_lerp_offset(arg);
}

void func_01B04370(void *arg)
{
    EgoChr_get_dist_to_chr(arg);
}

void func_01B043A8(void *arg)
{
    EgoChr_calc_arc_height_to_chr(arg);
}

void func_01B043E0(void *arg)
{
    EgoChr_calc_arc_height_to_pos(arg);
}

void func_01B04418(void *arg)
{
    EgoChr_set_transparent(arg);
}

void func_01B04450(void *arg)
{
    EgoChr_check_motion(arg);
}

void func_01B04488(void *arg)
{
    EgoChr_get_bone_pos(arg);
}

void func_01B044C0(void *arg)
{
    EgoChr_set_pos(arg);
}

void func_01B044F8(void *arg)
{
    EgoChr_clear_org_mtx(arg);
}

void func_01B04530(void *arg)
{
    EgoChr_play_motion(arg);
}

void func_01B04568(void *arg)
{
    EgoChr_play_motion_loop(arg);
}

void func_01B045A0(void *arg)
{
    EgoChr_play_motion_then_loop(arg);
}

void func_01B045D8(void *arg)
{
    EgoChr_get_pos(arg);
}

void func_01B04610(void *arg)
{
    EgoChr_get_bottom_pos(arg);
}

void func_01B04648(void *arg)
{
    EgoChr_get_optpos(arg);
}

void func_01B04680(void *arg)
{
    EgoChr_get_center_pos(arg);
}

void func_01B046B8(void *arg)
{
    EgoChr_get_optpos17(arg);
}

void func_01B046F0(void *arg)
{
    EgoChr_get_optpos17_grounded(arg);
}

void func_01B04728(void *arg)
{
    EgoChr_get_top_pos(arg);
}

void func_01B04760(void *arg)
{
    EgoChr_get_btl_pos(arg);
}

void func_01B04798(void *arg)
{
    EgoChr_get_bone_mtx(arg);
}

void func_01B047D0(void *arg)
{
    EgoChr_get_root_mtx(arg);
}

void func_01B04808(void *arg)
{
    EgoChr_get_ground_pos(arg);
}

void func_01B04840(void *arg)
{
    EgoChr_start_motion_move(arg);
}

void func_01B04878(void *arg)
{
    EgoChr_start_motion_move_delayed(arg);
}

void func_01B048B0(void *arg)
{
    EgoChr_face_pos(arg);
}

void func_01B048E8(void *arg)
{
    EgoChr_set_rot(arg);
}

void func_01B04920(void *arg)
{
    EgoChr_get_yaw16(arg);
}

void func_01B04958(void *arg)
{
    EgoChr_get_yaw16_to_pos(arg);
}
