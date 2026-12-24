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

void EgoChr_cloth_reset_thunk(void *arg)
{
    EgoChr_cloth_reset(arg);
}

void EgoChr_calc_elements_thunk(void *arg)
{
    EgoChr_calc_elements(arg);
}

void EgoChr_get_scale_thunk(void *arg)
{
    EgoChr_get_scale(arg);
}

void EgoChr_get_clamped_width_thunk(void *arg)
{
    EgoChr_get_clamped_width(arg);
}

void EgoChr_set_draw_en_effect_thunk(void *arg)
{
    EgoChr_set_draw_en_effect(arg);
}

void EgoChr_set_gravity_thunk(void *arg)
{
    EgoChr_set_gravity(arg);
}

void EgoChr_set_clip_thunk(void *arg)
{
    EgoChr_set_clip(arg);
}

void EgoChr_set_draw_situation_thunk(void *arg)
{
    EgoChr_set_draw_situation(arg);
}

void EgoChr_set_hide_thunk(void *arg)
{
    EgoChr_set_hide(arg);
}

void EgoChr_set_shade_color_thunk(void *arg)
{
    EgoChr_set_shade_color(arg);
}

void EgoChr_start_bounce_thunk(void *arg)
{
    EgoChr_start_bounce(arg);
}

void EgoChr_set_org_mtx_thunk(void *arg)
{
    EgoChr_set_org_mtx(arg);
}

void EgoChr_start_return_lerp_thunk(void *arg)
{
    EgoChr_start_return_lerp(arg);
}

void EgoChr_start_lerp_to_thunk(void *arg)
{
    EgoChr_start_lerp_to(arg);
}

void EgoChr_start_lerp_offset_thunk(void *arg)
{
    EgoChr_start_lerp_offset(arg);
}

void EgoChr_get_dist_to_chr_thunk(void *arg)
{
    EgoChr_get_dist_to_chr(arg);
}

void EgoChr_calc_arc_height_to_chr_thunk(void *arg)
{
    EgoChr_calc_arc_height_to_chr(arg);
}

void EgoChr_calc_arc_height_to_pos_thunk(void *arg)
{
    EgoChr_calc_arc_height_to_pos(arg);
}

void EgoChr_set_transparent_thunk(void *arg)
{
    EgoChr_set_transparent(arg);
}

void EgoChr_check_motion_thunk(void *arg)
{
    EgoChr_check_motion(arg);
}

void EgoChr_get_bone_pos_thunk(void *arg)
{
    EgoChr_get_bone_pos(arg);
}

void EgoChr_set_pos_thunk(void *arg)
{
    EgoChr_set_pos(arg);
}

void EgoChr_clear_org_mtx_thunk(void *arg)
{
    EgoChr_clear_org_mtx(arg);
}

void EgoChr_play_motion_thunk(void *arg)
{
    EgoChr_play_motion(arg);
}

void EgoChr_play_motion_loop_thunk(void *arg)
{
    EgoChr_play_motion_loop(arg);
}

void EgoChr_play_motion_then_loop_thunk(void *arg)
{
    EgoChr_play_motion_then_loop(arg);
}

void EgoChr_get_pos_thunk(void *arg)
{
    EgoChr_get_pos(arg);
}

void EgoChr_get_bottom_pos_thunk(void *arg)
{
    EgoChr_get_bottom_pos(arg);
}

void EgoChr_get_optpos_thunk(void *arg)
{
    EgoChr_get_optpos(arg);
}

void EgoChr_get_center_pos_thunk(void *arg)
{
    EgoChr_get_center_pos(arg);
}

void EgoChr_get_optpos17_thunk(void *arg)
{
    EgoChr_get_optpos17(arg);
}

void EgoChr_get_optpos17_grounded_thunk(void *arg)
{
    EgoChr_get_optpos17_grounded(arg);
}

void EgoChr_get_top_pos_thunk(void *arg)
{
    EgoChr_get_top_pos(arg);
}

void EgoChr_get_btl_pos_thunk(void *arg)
{
    EgoChr_get_btl_pos(arg);
}

void EgoChr_get_bone_mtx_thunk(void *arg)
{
    EgoChr_get_bone_mtx(arg);
}

void EgoChr_get_root_mtx_thunk(void *arg)
{
    EgoChr_get_root_mtx(arg);
}

void EgoChr_get_ground_pos_thunk(void *arg)
{
    EgoChr_get_ground_pos(arg);
}

void EgoChr_start_motion_move_thunk(void *arg)
{
    EgoChr_start_motion_move(arg);
}

void EgoChr_start_motion_move_delayed_thunk(void *arg)
{
    EgoChr_start_motion_move_delayed(arg);
}

void EgoChr_face_pos_thunk(void *arg)
{
    EgoChr_face_pos(arg);
}

void EgoChr_set_rot_thunk(void *arg)
{
    EgoChr_set_rot(arg);
}

void EgoChr_get_yaw16_thunk(void *arg)
{
    EgoChr_get_yaw16(arg);
}

void EgoChr_get_yaw16_to_pos_thunk(void *arg)
{
    EgoChr_get_yaw16_to_pos(arg);
}
