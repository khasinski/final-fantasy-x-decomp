#ifndef FFX_OPUS_COMMANDS_H
#define FFX_OPUS_COMMANDS_H

#include "ffx/types.h"

/* g_OpusCommandHandlerTable, indexed by the low byte of the opcode. Shared entries
 * are declared once. The dispatcher supplies the current instruction
 * and resumes at the halfword address returned by the handler. */
OpusCommand opu_end; /* 00 */
OpusCommand opu_end_all; /* 01 */
OpusCommand opu_jump; /* 02 */
OpusCommand opu_call; /* 03 */
OpusCommand opu_ret; /* 04 */
OpusCommand opu_f; /* 05 */
OpusCommand opu_wait; /* 09 */
OpusCommand opu_v; /* 0A, 0B, 0C, 0D, 0E, 0F */
OpusCommand opu_vran; /* 12, 13, 14, 15, 16, 17 */
OpusCommand opu_matrix_chara; /* 1A */
OpusCommand opu_end_no; /* 1D */
OpusCommand opu_sloop; /* 1E */
OpusCommand opu_jloop; /* 1F */
OpusCommand opu_mem; /* 21 */
OpusCommand opu_damage; /* 22 */
OpusCommand opu_alpha; /* 23 */
OpusCommand ope_anm; /* 24, 25 */
OpusCommand opu_task; /* 26 */
OpusCommand opu_tc_load; /* 27 */
OpusCommand opu_clut_load; /* 28 */
OpusCommand opu_texture_load; /* 29 */
OpusCommand opu_task_off; /* 2A */
OpusCommand opu_se; /* 2B */
OpusCommand opu_fu; /* 2E */
OpusCommand opu_f0; /* 2F */
OpusCommand opu_unit; /* 32 */
OpusCommand opu_no; /* 33 */
OpusCommand opu_death; /* 35 */
OpusCommand opu_v_u2; /* 36 */
OpusCommand opu_vzero; /* 37 */
OpusCommand opu_rgba_en; /* 38 */
OpusCommand opu_camera; /* 39 */
OpusCommand ope_dbg_draw; /* 3A */
OpusCommand ope_md; /* 3C */
OpusCommand opu_dbg; /* 3D */
OpusCommand opu_fc; /* 3E */
OpusCommand opu_motion; /* 3F */
OpusCommand opu_rgba; /* 40 */
OpusCommand opu_motion_etc; /* 41 */
OpusCommand ope_draw; /* 44 */
OpusCommand opu_v_en_move; /* 48 */
OpusCommand ope_anm_sippo; /* 4A */
OpusCommand ope_flash; /* 4D */
OpusCommand opu_mimic; /* 4E */
OpusCommand opu_sys; /* 4F */
OpusCommand opu_otz; /* 51 */
OpusCommand opu_et_etc; /* 52 */
OpusCommand opu_mfifo; /* 53 */
OpusCommand opu_mdmap; /* 54 */
OpusCommand opu_et_eff; /* 55 */
OpusCommand opu_damage_motion; /* 56 */
OpusCommand opu_nop; /* 57 */
OpusCommand ope_fin; /* 5A */
OpusCommand opu_signal; /* 5C */
OpusCommand opu_unit_en; /* 5D */
OpusCommand opu_v_en; /* 5F */
OpusCommand opu_v_get; /* 61 */
OpusCommand opu_length; /* 63 */
OpusCommand opu_en_lock; /* 64 */
OpusCommand opu_local_etc; /* 67 */
OpusCommand opu_local_link; /* 68 */
OpusCommand opu_anm_etc; /* 6B */
OpusCommand opu_vibration; /* 6C */
OpusCommand opu_astatus; /* 6D */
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
OpusCommand opu_ground; /* 8E */
OpusCommand ope_anmm; /* 8F */
OpusCommand opu_rgba_map; /* 90 */
OpusCommand opu_v_lerp; /* 92 */
OpusCommand ope_blur; /* 96 */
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
OpusCommand opu_vran_etc; /* AC */
OpusCommand opu_gw_etc; /* AF */
OpusCommand opu_wait_cond; /* B0 */
OpusCommand opu_ffx; /* C0 */
OpusCommand opu_en_etc; /* C9 */
OpusCommand opu_r_u; /* CA */
OpusCommand opu_v_rev; /* D2 */
OpusCommand opu_situation; /* D3 */
OpusCommand opu_bind2; /* D4 */
OpusCommand opu_et_ovl; /* D5 */
OpusCommand opu_vr; /* D6, D7, D8, D9, DA, DB */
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
OpusCommand opf_normal; /* 0 */
OpusCommand opf_cir; /* 3 */
OpusCommand opf_sph; /* 4 */
OpusCommand opf_cir_y; /* 5 */
OpusCommand opf_rel; /* 6 */
OpusCommand opf_cir2; /* 7 */
OpusCommand opf_cir_gw; /* 8 */
OpusCommand opf_cirz_gw; /* 9 */
void opf_spl_gw(ScriptThread *th, u16 *pc); /* 10 */
OpusCommand opf_rel2; /* 11 */

/* g_OppDrawHandlerTable, indexed by the resident draw selector. */
OpusDraw opp_anm; /* 1 */
OpusDraw opp_md; /* 2 */
OpusDraw opp_flash; /* 4 */
OpusDraw opp_weapon_shadow; /* 5 */
OpusDraw opp_gline; /* 6 */
OpusDraw opp_blur; /* 7 */
OpusDraw opp_dbg; /* 8 */
OpusDraw opp_anmm; /* 9 */
OpusDraw opp_anm_sippo; /* 10 */
OpusDraw opp_et_ovl; /* 11 */
OpusDraw opp_dtt; /* 12 */
OpusDraw opp_mdc; /* 13 */
OpusDraw opp_mdc_parallel4; /* 14 */
OpusDraw opp_mdc_point4; /* 15 */
OpusDraw opp_md_point4; /* 16 */
OpusDraw opp_anm_yodare; /* 17 */
OpusDraw opp_mimic; /* 18 */

#endif
