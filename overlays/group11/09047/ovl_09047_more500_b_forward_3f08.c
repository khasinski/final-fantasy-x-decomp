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

void func_01B03F08(void *arg)
{
    EgoChr_cloth_reset(arg);
}

void func_01B03F40(void *arg)
{
    EgoChr_calc_elements(arg);
}

void func_01B03F78(void *arg)
{
    EgoChr_get_scale(arg);
}

void func_01B03FB0(void *arg)
{
    EgoChr_get_clamped_width(arg);
}

void func_01B03FE8(void *arg)
{
    EgoChr_set_draw_en_effect(arg);
}

void func_01B04020(void *arg)
{
    EgoChr_set_gravity(arg);
}

void func_01B04058(void *arg)
{
    EgoChr_set_clip(arg);
}

void func_01B04090(void *arg)
{
    EgoChr_set_draw_situation(arg);
}

void func_01B040C8(void *arg)
{
    EgoChr_set_hide(arg);
}

void func_01B04100(void *arg)
{
    EgoChr_set_shade_color(arg);
}

void func_01B04138(void *arg)
{
    EgoChr_start_bounce(arg);
}

void func_01B04170(void *arg)
{
    EgoChr_set_org_mtx(arg);
}

void func_01B041A8(void *arg)
{
    EgoChr_start_return_lerp(arg);
}

void func_01B041E0(void *arg)
{
    EgoChr_start_lerp_to(arg);
}

void func_01B04218(void *arg)
{
    EgoChr_start_lerp_offset(arg);
}

void func_01B04250(void *arg)
{
    EgoChr_get_dist_to_chr(arg);
}

void func_01B04288(void *arg)
{
    EgoChr_calc_arc_height_to_chr(arg);
}

void func_01B042C0(void *arg)
{
    EgoChr_calc_arc_height_to_pos(arg);
}

void func_01B042F8(void *arg)
{
    EgoChr_set_transparent(arg);
}

void func_01B04330(void *arg)
{
    EgoChr_check_motion(arg);
}

void func_01B04368(void *arg)
{
    EgoChr_get_bone_pos(arg);
}

void func_01B043A0(void *arg)
{
    EgoChr_set_pos(arg);
}

void func_01B043D8(void *arg)
{
    EgoChr_clear_org_mtx(arg);
}

void func_01B04410(void *arg)
{
    EgoChr_play_motion(arg);
}

void func_01B04448(void *arg)
{
    EgoChr_play_motion_loop(arg);
}

void func_01B04480(void *arg)
{
    EgoChr_play_motion_then_loop(arg);
}

void func_01B044B8(void *arg)
{
    EgoChr_get_pos(arg);
}

void func_01B044F0(void *arg)
{
    EgoChr_get_bottom_pos(arg);
}

void func_01B04528(void *arg)
{
    EgoChr_get_optpos(arg);
}

void func_01B04560(void *arg)
{
    EgoChr_get_center_pos(arg);
}

void func_01B04598(void *arg)
{
    EgoChr_get_optpos17(arg);
}

void func_01B045D0(void *arg)
{
    EgoChr_get_optpos17_grounded(arg);
}

void func_01B04608(void *arg)
{
    EgoChr_get_top_pos(arg);
}

void func_01B04640(void *arg)
{
    EgoChr_get_btl_pos(arg);
}

void func_01B04678(void *arg)
{
    EgoChr_get_bone_mtx(arg);
}

void func_01B046B0(void *arg)
{
    EgoChr_get_root_mtx(arg);
}

void func_01B046E8(void *arg)
{
    EgoChr_get_ground_pos(arg);
}

void func_01B04720(void *arg)
{
    EgoChr_start_motion_move(arg);
}

void func_01B04758(void *arg)
{
    EgoChr_start_motion_move_delayed(arg);
}

void func_01B04790(void *arg)
{
    EgoChr_face_pos(arg);
}

void func_01B047C8(void *arg)
{
    EgoChr_set_rot(arg);
}

void func_01B04800(void *arg)
{
    EgoChr_get_yaw16(arg);
}

void func_01B04838(void *arg)
{
    EgoChr_get_yaw16_to_pos(arg);
}
