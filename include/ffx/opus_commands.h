#ifndef FFX_OPUS_COMMANDS_H
#define FFX_OPUS_COMMANDS_H

#include "ffx/types.h"

/* D_00373118, indexed by the low byte of the opcode. Shared entries
 * are declared once. The dispatcher supplies the current instruction
 * and resumes at the halfword address returned by the handler. */
OpusCommand opu_end; /* 00 */
OpusCommand opu_end_all; /* 01 */
OpusCommand func_0029B9B0; /* 02 */
OpusCommand opu_call; /* 03 */
OpusCommand func_0029C360; /* 04 */
OpusCommand func_0029DC40; /* 05 */
OpusCommand opu_wait; /* 09 */
OpusCommand func_0029E360; /* 0A, 0B, 0C, 0D, 0E, 0F */
OpusCommand func_0029E6F0; /* 12, 13, 14, 15, 16, 17 */
OpusCommand opu_matrix_chara; /* 1A */
OpusCommand opu_end_no; /* 1D */
OpusCommand opu_sloop; /* 1E */
OpusCommand opu_jloop; /* 1F */
OpusCommand opu_mem; /* 21 */
OpusCommand opu_damage; /* 22 */
OpusCommand func_002A1680; /* 23 */
OpusCommand ope_anm; /* 24, 25 */
OpusCommand opu_task; /* 26 */
OpusCommand opu_tc_load; /* 27 */
OpusCommand opu_clut_load; /* 28 */
OpusCommand opu_texture_load; /* 29 */
OpusCommand func_002A0C58; /* 2A */
OpusCommand opu_se; /* 2B */
OpusCommand func_0029DED8; /* 2E */
OpusCommand func_0029DD98; /* 2F */
OpusCommand opu_unit; /* 32 */
OpusCommand func_0029C378; /* 33 */
OpusCommand func_0029D580; /* 35 */
OpusCommand opu_v_u2; /* 36 */
OpusCommand opu_vzero; /* 37 */
OpusCommand opu_rgba_en; /* 38 */
OpusCommand opu_camera; /* 39 */
OpusCommand func_0029D478; /* 3A */
OpusCommand func_002A4AA0; /* 3C */
OpusCommand func_0029D3A8; /* 3D */
OpusCommand func_0029E030; /* 3E */
OpusCommand opu_motion; /* 3F */
OpusCommand func_002A1C90; /* 40 */
OpusCommand func_002A5658; /* 41 */
OpusCommand ope_draw; /* 44 */
OpusCommand opu_v_en_move; /* 48 */
OpusCommand ope_anm_sippo; /* 4A */
OpusCommand func_002A1698; /* 4D */
OpusCommand opu_mimic; /* 4E */
OpusCommand opu_sys; /* 4F */
OpusCommand func_002A1658; /* 51 */
OpusCommand opu_et_etc; /* 52 */
OpusCommand opu_mfifo; /* 53 */
OpusCommand opu_mdmap; /* 54 */
OpusCommand opu_et_eff; /* 55 */
OpusCommand opu_damage_motion; /* 56 */
OpusCommand func_0029C3C8; /* 57 */
OpusCommand func_002A0FF0; /* 5A */
OpusCommand opu_signal; /* 5C */
OpusCommand opu_unit_en; /* 5D */
OpusCommand opu_v_en; /* 5F */
OpusCommand opu_v_get; /* 61 */
OpusCommand opu_length; /* 63 */
OpusCommand opu_en_lock; /* 64 */
OpusCommand opu_local_etc; /* 67 */
OpusCommand opu_local_link; /* 68 */
OpusCommand func_002A1538; /* 6B */
OpusCommand opu_vibration; /* 6C */
OpusCommand func_002A9470; /* 6D */
OpusCommand opu_r_etc; /* 6E */
OpusCommand opu_md_etc; /* 6F */
OpusCommand opu_level; /* 70 */
OpusCommand opu_v_2d; /* 71 */
OpusCommand opu_r_en; /* 72 */
OpusCommand opu_s_div; /* 73 */
OpusCommand opu_unit_max; /* 7D */
OpusCommand opu_et_no; /* 7E */
OpusCommand opu_et_end; /* 7F */
OpusCommand opu_unit_etc; /* 80 */
OpusCommand opu_v_scale; /* 81 */
OpusCommand opu_mdc_break; /* 82 */
OpusCommand opu_unit_ex; /* 83 */
OpusCommand opu_encount; /* 84 */
OpusCommand opu_weapon_etc; /* 85 */
OpusCommand opu_spl; /* 86 */
OpusCommand opu_etc; /* 88 */
OpusCommand opu_mdc; /* 89 */
OpusCommand opu_matrix_etc; /* 8A */
OpusCommand opu_v_etc; /* 8C */
OpusCommand func_0029FD20; /* 8E */
OpusCommand func_002A1A60; /* 8F */
OpusCommand opu_rgba_map; /* 90 */
OpusCommand opu_v_lerp; /* 92 */
OpusCommand func_002A3600; /* 96 */
OpusCommand opu_en_on; /* 97 */
OpusCommand opu_v_en_bone; /* 98, 99 */
OpusCommand opu_float_move; /* 9C */
OpusCommand opu_jump_etc; /* A1 */
OpusCommand opu_jump_etc2; /* A2 */
OpusCommand opu_float_cmp; /* A4 */
OpusCommand opu_ffxlight; /* A8 */
OpusCommand opu_gw; /* A9, AD */
OpusCommand opu_matrix_bone; /* AA */
OpusCommand opu_gs_etc; /* AB */
OpusCommand func_002A0010; /* AC */
OpusCommand opu_gw_etc; /* AF */
OpusCommand opu_wait_cond; /* B0 */
OpusCommand opu_ffx; /* C0 */
OpusCommand opu_en_etc; /* C9 */
OpusCommand opu_r_u; /* CA */
OpusCommand func_0029FF10; /* D2 */
OpusCommand func_002A6758; /* D3 */
OpusCommand opu_bind2; /* D4 */
OpusCommand opu_et_ovl; /* D5 */
OpusCommand func_0029E598; /* D6, D7, D8, D9, DA, DB */
OpusCommand opu_part_init; /* DC */
OpusCommand opu_part_run; /* DD */
OpusCommand opu_part_kill; /* DE */
OpusCommand opu_file; /* DF */
OpusCommand opu_v_256; /* E0 */
/* Original empty stub at 0xE1 leaves the return register untouched. */
void opu_vran_256(void);
OpusCommand opu_fin_type; /* F2 */
OpusCommand opu_dvd; /* FE */
OpusCommand opu_world; /* FF */

/* jtbl_00373518. Motion updates normally pass the PC through unchanged.
 * The interpreter ignores the result, including for the void spline update. */
OpusCommand func_002B0FC0; /* 0 */
OpusCommand opf_cir; /* 3 */
OpusCommand opf_sph; /* 4 */
OpusCommand opf_cir_y; /* 5 */
OpusCommand opf_rel; /* 6 */
OpusCommand opf_cir2; /* 7 */
OpusCommand opf_cir_gw; /* 8 */
OpusCommand opf_cirz_gw; /* 9 */
void opf_spl_gw(ScriptThread *th, u16 *pc); /* 10 */
OpusCommand opf_rel2; /* 11 */

/* D_003736C0, indexed by the resident draw selector. */
OpusDraw opp_anm; /* 1 */
OpusDraw func_002AFDC0; /* 2 */
OpusDraw func_002AD890; /* 4 */
OpusDraw opp_weapon_shadow; /* 5 */
OpusDraw opp_gline; /* 6 */
OpusDraw func_002AEDC0; /* 7 */
OpusDraw func_002AF1D0; /* 8 */
OpusDraw opp_anmm; /* 9 */
OpusDraw opp_anm_sippo; /* 10 */
OpusDraw opp_et_ovl; /* 11 */
OpusDraw opp_dtt; /* 12 */
OpusDraw func_002B06B0; /* 13 */
OpusDraw opp_mdc_parallel4; /* 14 */
OpusDraw opp_mdc_point4; /* 15 */
OpusDraw opp_md_point4; /* 16 */
OpusDraw opp_anm_yodare; /* 17 */
OpusDraw opp_mimic; /* 18 */

#endif
