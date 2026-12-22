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

void func_01B040B8(void *arg)
{
    EgoChr_cloth_reset(arg);
}

void func_01B040F0(void *arg)
{
    EgoChr_calc_elements(arg);
}

void func_01B04128(void *arg)
{
    EgoChr_get_scale(arg);
}

void func_01B04160(void *arg)
{
    EgoChr_get_clamped_width(arg);
}

void func_01B04198(void *arg)
{
    EgoChr_set_draw_en_effect(arg);
}

void func_01B041D0(void *arg)
{
    EgoChr_set_gravity(arg);
}

void func_01B04208(void *arg)
{
    EgoChr_set_clip(arg);
}

void func_01B04240(void *arg)
{
    EgoChr_set_draw_situation(arg);
}

void func_01B04278(void *arg)
{
    EgoChr_set_hide(arg);
}

void func_01B042B0(void *arg)
{
    EgoChr_set_shade_color(arg);
}

void func_01B042E8(void *arg)
{
    EgoChr_start_bounce(arg);
}

void func_01B04320(void *arg)
{
    EgoChr_set_org_mtx(arg);
}

void func_01B04358(void *arg)
{
    EgoChr_start_return_lerp(arg);
}

void func_01B04390(void *arg)
{
    EgoChr_start_lerp_to(arg);
}

void func_01B043C8(void *arg)
{
    EgoChr_start_lerp_offset(arg);
}

void func_01B04400(void *arg)
{
    EgoChr_get_dist_to_chr(arg);
}

void func_01B04438(void *arg)
{
    EgoChr_calc_arc_height_to_chr(arg);
}

void func_01B04470(void *arg)
{
    EgoChr_calc_arc_height_to_pos(arg);
}

void func_01B044A8(void *arg)
{
    EgoChr_set_transparent(arg);
}

void func_01B044E0(void *arg)
{
    EgoChr_check_motion(arg);
}

void func_01B04518(void *arg)
{
    EgoChr_get_bone_pos(arg);
}

void func_01B04550(void *arg)
{
    EgoChr_set_pos(arg);
}

void func_01B04588(void *arg)
{
    EgoChr_clear_org_mtx(arg);
}

void func_01B045C0(void *arg)
{
    EgoChr_play_motion(arg);
}

void func_01B045F8(void *arg)
{
    EgoChr_play_motion_loop(arg);
}

void func_01B04630(void *arg)
{
    EgoChr_play_motion_then_loop(arg);
}

void func_01B04668(void *arg)
{
    EgoChr_get_pos(arg);
}

void func_01B046A0(void *arg)
{
    EgoChr_get_bottom_pos(arg);
}

void func_01B046D8(void *arg)
{
    EgoChr_get_optpos(arg);
}

void func_01B04710(void *arg)
{
    EgoChr_get_center_pos(arg);
}

void func_01B04748(void *arg)
{
    EgoChr_get_optpos17(arg);
}

void func_01B04780(void *arg)
{
    EgoChr_get_optpos17_grounded(arg);
}

void func_01B047B8(void *arg)
{
    EgoChr_get_top_pos(arg);
}

void func_01B047F0(void *arg)
{
    EgoChr_get_btl_pos(arg);
}

void func_01B04828(void *arg)
{
    EgoChr_get_bone_mtx(arg);
}

void func_01B04860(void *arg)
{
    EgoChr_get_root_mtx(arg);
}

void func_01B04898(void *arg)
{
    EgoChr_get_ground_pos(arg);
}

void func_01B048D0(void *arg)
{
    EgoChr_start_motion_move(arg);
}

void func_01B04908(void *arg)
{
    EgoChr_start_motion_move_delayed(arg);
}

void func_01B04940(void *arg)
{
    EgoChr_face_pos(arg);
}

void func_01B04978(void *arg)
{
    EgoChr_set_rot(arg);
}

void func_01B049B0(void *arg)
{
    EgoChr_get_yaw16(arg);
}

void func_01B049E8(void *arg)
{
    EgoChr_get_yaw16_to_pos(arg);
}
