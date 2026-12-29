#!/usr/bin/env python3
"""Compare the C version of every VU0/MMI helper with its assembly (python3 -P tests/test_vu0_helpers.py).

The assembly is not rewritten here: it is taken from the headers as the PS2 build sees them (clang -E -D_R5900) and run by the
small interpreter below on random data. The C version is compiled with clang and gets the same data. A register lane
that the assembly never set is unknown; what it stores from there is not compared. Values may differ in the last bits."""
import ctypes, math, os, random, re, shutil, struct, subprocess, tempfile, unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PPP = "src/game/particle/eiProg/"
SIZE = 0x400  # bytes behind each pointer argument
BASE = 0x10000

# name: (argument kinds, C statements). Kinds: p = floats, h = s16, i = small ints, b = bytes, m = mixed (set up by FIXUP),
# f = float value, F = float out, I = int out; the arguments are called a0, a1, ... in order.
def call(name, kinds):
    return kinds, "%s(%s);" % (name, ", ".join("a%d" % i for i in range(len(kinds))))

CASES = {n: call(n, k) for k, names in {
    "p": "VU0_STORE_UNIT_W VU0_STORE_UNIT_W_NOP MMI_ZERO_MAT4 MMI_SD_ZERO_NOP",
    "pp": """MMI_COPY_VEC_A3 MMI_COPY_VEC_A3_SRC_FIRST MMI_COPY_VEC_T0 MMI_COPY_VEC_V0 MMI_COPY_VEC_V0_MEM
             VU0_KE_COPY_XYZW VU0_COPY_VEC_VF31 RC_VEC4_COPY RC_VEC4_FTOI4
             VU0_FTOI4_VF31 vu0_ftoi0_vf31 VU0_ABM_FTOI4XY VU0_ADD_XYZ_INPLACE VU0_ADD_XYZ_VF31_INPLACE VU0_SUB_XYZ_VF31_INPLACE
             VU0_ADD_XYZW_VF10_INPLACE VU0_KE_FTOI0_SB4 vu0_length_xyz_to VU0_LENGTH_XYZ_TO_V0 VU0_SCALE_BASIS_VF9_INPLACE""",
    "ppp": """VU0_MUL_MATRIX VU0_ABM_MUL_MATRIX VU0_ABM_MUL_MATRIX_SRC_FIRST VU0_ABM_APPLY_POINT VU0_ABM_APPLY_POINT_SRC_FIRST
              VU0_KE_APPLY_MATRIX RC_VEC3_SUB RC_VEC3_ADD VU0_KE_SUB_XYZW VU0_KE_ADD_XYZW VU0_ADD_XYZ VU0_ADD_XYZ_SRC_FIRST
              VU0_ADD_XYZW_VF10 vu0_add_xyz_vf4 vu0_sub_xyz_vf4 vu0_apply_basis_vf4 vu0_mul_xyz_vf10 VU0_MUL_ADD_XYZ_VF10
              vu0_scale_basis_vf9 vu0_ribbon_basis""",
    "pppp": "VU0_LERP3_256",
    "ppf": """VU0_SCALE_XYZ RC_VEC3_SCALE VU0_KE_SCALE_XYZ VU0_KE_SCALE_XYZW VU0_SCALE_XYZ_VF1 VU0_SCALE_XYZ_VF31
              vu0_scale_xyz_vf4""",
    "pf": "VU0_SCALE_XYZW_VF1_INPLACE VU0_DIV_XYZ_INPLACE VU0_SCALE_XYZ_BITS_INPLACE vu0_scale_xyz_vf31",
    "pppff": "VU0_WEIGHTED_BLEND_XYZ", "phh": "MMI_MUL_COLOR mmi_add_s16x4 VU0_ABM_PACK_XY_OFS", "pii": "mmi_add_s32x4",
    "ph": "VU0_ABM_PACK_XYZ1 VU0_ABM_PACK_XY_FIX12", "Fp": "VU0_LENGTH_XYZ_A3", "Fpp": "VU0_ABM_DIST2 VU0_DISTANCE_XYZ_VF9",
    "Ff": "VU0_SQRT VU0_ABM_SQRT", "If": "VU0_FTOI0 VU0_ABM_FTOI0", "F": "VU0_RAND_UNIT",
}.items() for n in names.split()}
CASES.update({
    "VU0_KE_LENGTH_XYZ": ("Fp", "a0 = VU0_KE_LENGTH_XYZ(a1);"),
    "vu0_dot_xyz_vf4": ("Fpp", "a0 = vu0_dot_xyz_vf4(a1, a2);"),
    "vu0_sqrt_vf2": ("Ff", "a0 = vu0_sqrt_vf2(a1);"),
    "vu0_normalize_xyz_vf8": ("Fp", "a0 = vu0_normalize_xyz_vf8(a1);"),
    "VU0_FTOI0_INPLACE": ("If", "VU0M_COPY(a0, a1); VU0_FTOI0_INPLACE(a0);"),
    "VU0_SCALE_XYZ_VF9": ("Ipf", "VU0_SCALE_XYZ_VF9(a1, a2, a0); a0 = 0;"),
    "VU0_FTOI0_CLAMP255_SB": ("pp", "VU0_FTOI0_CLAMP255_SB(a0, 5, a1, 8);"),
    "VU0_FTOI0_SHL16_SW": ("pp", "VU0_FTOI0_SHL16_SW(a0, 4, a1, 8);"),
    "MMI_ABM_COLOR_SCALE": ("Ibh", "u_long128 k; MMI_LQV(k, 0, a2); MMI_ABM_COLOR_SCALE(a0, a1, k);"),
    "MMI_ABM_LERP_COLOR": ("Iffh", "u_long128 k; MMI_LQV(k, 0, a3); VU0M_COPY(a0, a1); MMI_ABM_LERP_COLOR(a0, a2, k);"),
    "RC_VEC4_SCALE_VF31": ("ppf", "RC_VEC4_SCALE_VF31(a1, a2); VU0_SQC2(31, 0, a0);"),
    "VU0_ABM_XFORM_XY4": ("php", "VU0_LQC2(28, 0, a2); VU0_LQC2(29, 16, a2); VU0_LQC2(30, 32, a2); VU0_LQC2(31, 48, a2); "
                          "VU0_ABM_XFORM_XY4(a0, a1);"),
    "VU0_MORPH_S16_POINT": ("hhhf", "vu0_morph_weight(a3); VU0_MORPH_S16_POINT(a0, a1, a2); VU0_MORPH_S16_POINT(a0, a1, a2);"),
    "VU0_LOAD_VF1_I": ("ppp", "VU0_LOAD_VF1_I(a1, a2); VU0_SQC2(1, 0, a0);"),
    "clip": ("Ippp", "a0 = 0x3F; vu0_clip_begin(a1); VU0_CLIP_NEXT(a2, a0); VU0_CLIP_NEXT(a2, a0);"),
    "clip one": ("Ipp", "a0 = 0x3F; vu0_clip_begin(a1); VU0_CLIP_NEXT(a2, a0);"),
    "normalize array": ("p", "vu0_normalize_begin(a0); vu0_normalize_length(); vu0_normalize_step(mips_add_ptr(16, a0)); "
                        "vu0_normalize_length(); vu0_normalize_step(mips_add_ptr(32, a0));"),
    "cull": ("pppppp", "VU0_LOAD_MATRIX_ROWS(a5); YIR_CULL_XFORM(a0, a1, a2, a3, a4); YIR_VF5_LENGTH(a0);"),
    "tail": ("ppppppp", "VU0_TAIL_SETUP(a0, a1, a2); VU0_TAIL_LOAD_RING(a3, a4, a5, a6); VU0_LQC2(2, 0, a2); VU0_LQC2(3, 16, a2); "
             "VU0_LQC2(4, 32, a2); VU0_TAIL_AXES_POS(a3); VU0_TAIL_ROLL_AXES(a4); VU0_TAIL_PROJECT(); VU0_TAIL_STORE(a0); "
             "VU0_TAIL_SEG_LENGTH(a1); VU0_TAIL_LERP(a2); VU0_SQC2(29, 0, a3); VU0_TAIL_NEXT(a5); VU0_TAIL_STORE(a6);"),
    "gradient": ("Im", "pppBuildTextureGradient(a1); VU0_GET_MAC_FLAGS(a0); a0 &= 0x40; pppStoreTextureNormal(a1);"),
    "gradient reversed": ("m", "pppBuildTextureGradient(a0); pppReverseTextureGradient(); pppStoreTextureNormal(a0);"),
    "bump": ("Immpppp", "KeBmpReq r; r.mtx = a3; r.proj = a4; r.col = a5; r.color2 = a5; r.light = a6; keBmpSetup(a2, &r); "
             "keBmpLoadTextureTags(a2); KE_BMP_TRI_BEGIN(a0, a1, a2, a3); a0 &= 0xC0; STOP_IF(a0); "
             "KE_BMP_TRI_NEXT(a0, a1, a2, KE_BMP_EMIT0, KE_BMP_LIGHT1, 1); a0 &= 0xC0; STOP_IF(a0); "
             "KE_BMP_TRI_NEXT(a0, a1, a2, KE_BMP_EMIT1, KE_BMP_LIGHT2, 2); a0 &= 0xC0; STOP_IF(a0); "
             "KE_BMP_TRI_FINISH(a0, a1, a2); a0 = 0;"),
})
# overlays/shared/draw/vu0_overlay.h
CASES.update({
    "OVL_SUB_XYZ": call("OVL_SUB_XYZ", "ppp"),
    "OVL_SUB_XYZ_SRC_FIRST": call("OVL_SUB_XYZ_SRC_FIRST", "ppp"),
    "OVL_ADD_XYZ_NR": call("OVL_ADD_XYZ_NR", "ppp"),
    "OVL_SUB_XYZW": call("OVL_SUB_XYZW", "ppp"),
    "OVL_SUB_XYZW_DST_SECOND": call("OVL_SUB_XYZW_DST_SECOND", "ppp"),
    "OVL_VEC3_ADD": call("OVL_VEC3_ADD", "ppp"),
    "OVL_VEC3_ADD_SRC_FIRST": call("OVL_VEC3_ADD_SRC_FIRST", "ppp"),
    "OVL_COPY_XYZ": call("OVL_COPY_XYZ", "pp"),
    "OVL_SCALE_XYZ_INPLACE": call("OVL_SCALE_XYZ_INPLACE", "pf"),
    "OVL_SCALE_XYZW_SRC_FIRST": call("OVL_SCALE_XYZW_SRC_FIRST", "ppf"),
    "OVL_VEC4_SCALE": call("OVL_VEC4_SCALE", "ppf"),
    "OVL_SCALE_XYZ_F": ("Xppf", "OVL_SCALE_XYZ_F(a1, a2, a3, a0);"),
    "OVL_SCALE_XYZ_V1": call("OVL_SCALE_XYZ_V1", "ppf"),
    "OVL_SCALE_XYZ_A3": call("OVL_SCALE_XYZ_A3", "ppf"),
    "OVL_VEC3_SCALE_F": ("Xppf", "OVL_VEC3_SCALE_F(a1, a2, a3, a0);"),
    "OVL_VEC3_SCALE_INPLACE_F": ("Xpf", "OVL_VEC3_SCALE_INPLACE_F(a1, a2, a0);"),
    "OVL_VEC3_SCALE_INPLACE_NR": call("OVL_VEC3_SCALE_INPLACE_NR", "pf"),
    "OVL_VEC3_SCALE_L": call("OVL_VEC3_SCALE_L", "ppf"),
    "OVL_SCALE_XYZ_VF9": ("Xpf", "OVL_SCALE_XYZ_VF9(a1, a2, a0);"),
    "OVL_SCALE_ROW": call("OVL_SCALE_ROW", "pf"),
    "OVL_DIV_XYZ": call("OVL_DIV_XYZ", "ppf"),
    "OVL_DIV_XYZ_INPLACE": call("OVL_DIV_XYZ_INPLACE", "pf"),
    "OVL_DIV_XYZ_F": ("Xppf", "OVL_DIV_XYZ_F(a1, a2, a3, a0);"),
    "OVL_VEC3_SUB": call("OVL_VEC3_SUB", "ppp"),
    "OVL_ADD_XYZ_SPLIT": call("OVL_ADD_XYZ_SPLIT", "ppp"),
    "OVL_ADD_XYZ_SPLIT_IN2": call("OVL_ADD_XYZ_SPLIT_IN2", "ppp"),
    "OVL_ADD_XYZ_SPLIT_PAIR": call("OVL_ADD_XYZ_SPLIT_PAIR", "ppp"),
    "OVL_ADD_XYZ_SPLIT_LOAD": call("OVL_ADD_XYZ_SPLIT_LOAD", "ppp"),
    "OVL_DIV_XYZ_SPLIT": call("OVL_DIV_XYZ_SPLIT", "ppf"),
    "OVL_VEC3_ADD_SPLIT": call("OVL_VEC3_ADD_SPLIT", "ppp"),
    "OVL_VEC3_ADD_SPLIT_IN3": call("OVL_VEC3_ADD_SPLIT_IN3", "ppp"),
    "OVL_VEC3_SCALE_BY_X_SPLIT": call("OVL_VEC3_SCALE_BY_X_SPLIT", "ppp"),
    "OVL_VEC3_SCALE_SPLIT": call("OVL_VEC3_SCALE_SPLIT", "ppf"),
    "OVL_VEC3_SCALE_SPLIT_PAIR": call("OVL_VEC3_SCALE_SPLIT_PAIR", "ppf"),
    "OVL_SCALE_FTOI0_REVERSED3": ("pppppppf", "u32 k; T_RAW(k, a7); OVL_SCALE_FTOI0_REVERSED3(a0, a1, a2, T_POINTERS3(a3, a4, a5, a6), 8, k);"),
    "OVL_SCALE_FTOI0_PTR": ("ppppp", "void *v; OVL_LOAD_255_VF31X(); OVL_SCALE_FTOI0_PTR(a0, v, T_POINTERS3(a1, a2, a3, a4), 8);"),
    "OVL_LENGTH_XYZ_V0": call("OVL_LENGTH_XYZ_V0", "Fp"),
    "OVL_LENGTH_XZ": call("OVL_LENGTH_XZ", "Fp"),
    "OVL_SQRT_Y": call("OVL_SQRT_Y", "Fp"),
    "OVL_SQRT_Y_BEGIN": ("Ip", "OVL_SQRT_Y_BEGIN(a1); OVL_GET_Q(a0);"),
    "OVL_SQRT_MEM": ("FXfp", "OVL_SQRT_MEM(a0, a2, a1, *(int *)a3);"),
    "OVL_SQRT_ORDERED": call("OVL_SQRT_ORDERED", "Ff"),
    "OVL_NORMALIZE_XYZ": ("Xpp", "OVL_NORMALIZE_XYZ(a1, a0, a2);"),
    "OVL_SCALE_XYZ_BITS_FIRST": call("OVL_SCALE_XYZ_BITS_FIRST", "ppf"),
    "OVL_RANDOM_FLOAT": ("F", "OVL_RANDOM_FLOAT(a0);"),
    "OVL_RANDOM_VELOCITY": call("OVL_RANDOM_VELOCITY", "ppp"),
    "OVL_APPLY_MATRIX": call("OVL_APPLY_MATRIX", "ppp"),
    "OVL_PROJECT_POINT": call("OVL_PROJECT_POINT", "ppp"),
    "OVL_SCREEN_OFFSET": ("ppph", "OVL_SCREEN_OFFSET(a0, a1, a2, a3);"),
    "OVL_SCREEN_OFFSET_SPLIT": ("ppph", "OVL_SCREEN_OFFSET_SPLIT(a0, a1, a2, a3);"),
    "OVL_MUL_MATRIX": call("OVL_MUL_MATRIX", "ppp"),
    "OVL_MUL_MATRIX_NR": call("OVL_MUL_MATRIX_NR", "ppp"),
    "OVL_MUL_MATRIX_DST_LAST": call("OVL_MUL_MATRIX_DST_LAST", "ppp"),
    "OVL_ROTATE_XY": call("OVL_ROTATE_XY", "pp"),
    "OVL_ROTATE_XY_M_FIRST": call("OVL_ROTATE_XY_M_FIRST", "pp"),
    "OVL_ROTATE_XY_SPLIT": call("OVL_ROTATE_XY_SPLIT", "pp"),
    "OVL_LERP_XYZ": call("OVL_LERP_XYZ", "pppf"),
    "OVL_PLANE_POINT": call("OVL_PLANE_POINT", "ppppp"),
    "OVL_ORBIT_AXES": call("OVL_ORBIT_AXES", "pppppp"),
    "OVL_POINT_AT_DISTANCE": call("OVL_POINT_AT_DISTANCE", "pppp"),
    "OVL_TRAIL_SIDE": ("Xpppp", "OVL_TRAIL_SIDE(a1, a2, a3, a4, a0);"),
    "OVL_CENTER_TRIANGLE": call("OVL_CENTER_TRIANGLE", "pppp"),
    "OVL_FTOI4XY_NR": call("OVL_FTOI4XY_NR", "pp"),
    "OVL_FTOI4XY": call("OVL_FTOI4XY", "pp"),
    "OVL_APPROACH": call("OVL_APPROACH", "ppp"),
    "OVL_APPROACH_FTOI0": call("OVL_APPROACH_FTOI0", "pppp"),
    "OVL_APPROACH_2": call("OVL_APPROACH_2", "ppppp"),
    "OVL_APPROACH_2_NR": call("OVL_APPROACH_2_NR", "ppppp"),
    "OVL_STEP": call("OVL_STEP", "ppp"),
    "OVL_STEP_FTOI0": call("OVL_STEP_FTOI0", "pppp"),
    "OVL_STEP_2": call("OVL_STEP_2", "ppppp"),
    "OVL_STEP_Y_FTOI0": call("OVL_STEP_Y_FTOI0", "pppp"),
    "OVL_COPY_FTOI0": call("OVL_COPY_FTOI0", "ppp"),
    "OVL_MUL_FTOI0": call("OVL_MUL_FTOI0", "ppp"),
    "OVL_FADE_FTOI12": ("ipp", "OVL_FADE_FTOI12(a0, a1, a2);"),
    "OVL_FADE_FIX12": ("ipp", "OVL_FADE_FIX12(a0, a1, a2);"),
    "OVL_COPY_2": call("OVL_COPY_2", "pppp"),
    "OVL_SUB_XYZW_2": call("OVL_SUB_XYZW_2", "pppppp"),
    "OVL_SUB_XYZW_2_NR": call("OVL_SUB_XYZW_2_NR", "pppppp"),
    "OVL_STORE_UNIT_W_ONE": call("OVL_STORE_UNIT_W_ONE", "ppp"),
    "OVL_STORE_UNIT_W_ONE_SPLIT": call("OVL_STORE_UNIT_W_ONE_SPLIT", "ppp"),
    "OVL_FILL_FTOI0": ("pf", "OVL_FILL_FTOI0(a0, a1);"),
    "OVL_ONE_FTOI0": call("OVL_ONE_FTOI0", "ppp"),
    "OVL_LIGHT_INIT": ("ippppppp", "OVL_LIGHT_INIT(a0, a1, a2, a3, a4, a5, a6, a7);"),
    "OVL_LIGHT_INIT_ONE_FIRST": ("ippppppp", "OVL_LIGHT_INIT_ONE_FIRST(a0, a1, a2, a3, a4, a5, a6, a7);"),
    "OVL_CAMERA_TRACK_X": call("OVL_CAMERA_TRACK_X", "p"),
    "OVL_CAMERA_TRACK_Y": call("OVL_CAMERA_TRACK_Y", "p"),
    "OVL_CAMERA_SHAKE": call("OVL_CAMERA_SHAKE", "p"),
    "OVL_CAMERA_BACK": call("OVL_CAMERA_BACK", "pp"),
    "OVL_CAMERA_RESET": call("OVL_CAMERA_RESET", "p"),
    "OVL_LQ_A3_IN2": ("pp", "OVL_LQ_A3_IN2(a0, a1); OVL_SQ_A3_IN2(a0, a1);"),
    "OVL_COPY_VEC_A3_IN3": call("OVL_COPY_VEC_A3_IN3", "ppp"),
    "OVL_COPY_VEC2_A3": call("OVL_COPY_VEC2_A3", "pppp"),
    "OVL_COPY_VEC_VF31_M": call("OVL_COPY_VEC_VF31_M", "pp"),
    "OVL_COPY_ROW": ("pp", "OVL_COPY_ROW(a0, 0x20, a1);"),
    "OVL_COPY_ROW_2": ("pp", "OVL_COPY_ROW_2(a0, 0x20, 0x30, a1);"),
    "OVL_LENGTH_XYZ_VF31": call("OVL_LENGTH_XYZ_VF31", "Fp"),
    "OVL_DISTANCE_XYZ_VF31": call("OVL_DISTANCE_XYZ_VF31", "Fpp"),
    "OVL_SCALE_VF29_BY_VF30X": ("ppf", "VU0_LQC2(31, 0, a1); VU0_LQC2(29, 0, a0); VU0_QMTC2(30, a2); OVL_SCALE_VF29_BY_VF30X(); VU0_SQC2(29, 0, a0);"),
    "OVL_PROJECT_POINTS": ("ppp", "int n; VU0_LOAD_MATRIX_ROWS(a2); MIPS_ADDI0(n, 3); OVL_PROJECT_POINTS(a1, a0, n);"),
    "OVL_PROJECT_POINTS_PIPELINED": ("ppp", "int n; VU0_LOAD_MATRIX_ROWS(a2); MIPS_ADDI0(n, 3); OVL_PROJECT_POINTS_PIPELINED(a1, a0, n);"),
    "OVL_PROJECT_POINTS_S16": ("php", "int n; VU0_LOAD_MATRIX_ROWS(a2); MIPS_ADDI0(n, 3); OVL_PROJECT_POINTS_S16(a1, a0, n);"),
    "OVL_PROJECT_POINTS_BOTH": ("ppppp", "int n; VU0_LOAD_MATRIX_ROWS(a2); MIPS_ADDI0(n, 3); OVL_PROJECT_POINTS_BOTH(a1, a0, n, a3, a4);"),
    "OVL_PROJECT_POINTS_DEPTH": ("ppppppp", "int n; VU0_LOAD_VF1_I(a6, a6); OVL_LOAD_MATRIX_PAIR(a2, a4); OVL_ZERO_VF21(); VU0_LQC2(7, 0, a6); MIPS_ADDI0(n, 3); OVL_PROJECT_POINTS_DEPTH(7, a1, a0, n, a3, a5);"),
    "OVL_PROJECT_POINTS_KEEP_W": ("ppp", "int n; MIPS_ADDI0(n, 3); OVL_PROJECT_POINTS_KEEP_W(a2, a1, a0, n);"),
    "OVL_TRANSFORM_POINTS": ("pp", "int n; MIPS_ADDI0(n, 3); OVL_TRANSFORM_POINTS(a1, a0, n);"),
    "OVL_MUL_MATRIX_VF31": ("ppp", "OVL_MUL_MATRIX_VF31(a0, a1, a2);"),
    "OVL_XFORM_POINT_VF1": ("ppp", "VU0_LOAD_MATRIX_ROWS(a2); OVL_XFORM_POINT_VF1(a0, a1);"),
    "OVL_FACE_NORMAL": ("pppp", "OVL_FACE_NORMAL(a0, a1, a2, a3);"),
    "OVL_FACE_NORMAL_DST2": ("pppp", "OVL_FACE_NORMAL_DST2(a0, a1, a2, a3);"),
    "OVL_FACE_NORMAL_SPLIT": ("pppp", "OVL_FACE_NORMAL_SPLIT(a0, a1, a2, a3);"),
    "ovl_triangle_normal": call("ovl_triangle_normal", "pppp"),
    "ovl_load_triangle": ("pppp", "ovl_load_triangle(a1, a2, a3); OVL_FACE_NORMAL_LOADED(a0);"),
    "OVL_FACE_NORMAL_LOADED": ("pppp", "OVL_LOAD_CORNERS(a1, a2, a3); OVL_FACE_NORMAL_LOADED(a0);"),
    "OVL_FACE_NORMAL_LOADED_SPLIT": ("pppp", "OVL_LOAD_CORNERS(a1, a2, a3); OVL_FACE_NORMAL_LOADED_SPLIT(a0);"),
    "OVL_OFF_SCREEN": ("Ipppp", "OVL_LOAD_CORNERS(a1, a2, a3); VU0_LQC2(20, 0, a4); OVL_ZERO_VF21(); OVL_OFF_SCREEN(a0);"),
    "OVL_OFF_SCREEN_BLOCK": ("Ipppp", "OVL_LOAD_CORNERS(a1, a2, a3); VU0_LQC2(20, 0, a4); OVL_ZERO_VF21(); OVL_OFF_SCREEN_BLOCK(a0);"),
    "OVL_OFF_SCREEN_BLOCK4": ("Ipppp", "OVL_LOAD_CORNERS(a1, a2, a3); VU0_LQC2(20, 0, a4); OVL_ZERO_VF21(); OVL_OFF_SCREEN_BLOCK4(a0);"),
    "OVL_OFF_SCREEN_SPLIT": ("Ipppp", "OVL_LOAD_CORNERS(a1, a2, a3); VU0_LQC2(20, 0, a4); OVL_ZERO_VF21(); OVL_OFF_SCREEN_SPLIT(a0);"),
    "OVL_PUT_STQ": ("ppp", "VU0_LQC2(22, 0, a2); OVL_PUT_STQ(22, a0, a1);"),
    "OVL_LOAD_STQ_VF31": ("ppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_STQ_VF31(22, a1); VU0_SQC2(31, 0, a0);"),
    "OVL_PUT_STQ_S16": ("php", "VU0_LQC2(22, 0, a2); OVL_PUT_STQ_S16(22, a0, a1);"),
    "OVL_PUT_STQ_S16_SHIFTED": ("php", "VU0_LQC2(22, 0, a2); VU0_LQC2(19, 16, a2); OVL_PUT_STQ_S16_SHIFTED(22, a0, a1);"),
    "OVL_PUT_STQ_NORMAL": ("ppppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); VU0_LQC2(25, 0, a4); VU0_LQC2(12, 16, a4); VU0_LQC2(19, 32, a4); VU0_LQC2(17, 48, a4); OVL_PUT_STQ_NORMAL(22, a0, a1);"),
    "OVL_PUT_STQ_NORMAL_S16": ("phppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); VU0_LQC2(25, 0, a4); VU0_LQC2(12, 16, a4); VU0_LQC2(19, 32, a4); VU0_LQC2(17, 48, a4); OVL_PUT_STQ_NORMAL_S16(22, a0, a1);"),
    "OVL_PUT_STQ_NORMAL_TO": ("phpppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); VU0_LQC2(25, 0, a4); VU0_LQC2(12, 16, a4); VU0_LQC2(19, 32, a4); VU0_LQC2(17, 48, a4); OVL_PUT_STQ_NORMAL_TO(22, a5, a0, a1);"),
    "OVL_PUT_STQ_SCROLL": ("ppppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); VU0_LQC2(25, 0, a4); VU0_LQC2(12, 16, a4); VU0_LQC2(19, 32, a4); VU0_LQC2(17, 48, a4); OVL_PUT_STQ_SCROLL(22, a0, a1);"),
    "OVL_PUT_STQ_SCROLL_POSITION": ("pppppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); VU0_LQC2(25, 0, a4); VU0_LQC2(12, 16, a4); VU0_LQC2(19, 32, a4); VU0_LQC2(17, 48, a4); VU0_LQC2(16, 16, a5); OVL_PUT_STQ_SCROLL_POSITION(22, a0, a1, a5);"),
    "OVL_PUT_STQ_SCROLL_POSITION_2": ("ppppppp", "VU0_LQC2(22, 0, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); VU0_LQC2(25, 0, a4); VU0_LQC2(12, 16, a4); VU0_LQC2(19, 32, a4); VU0_LQC2(17, 48, a4); OVL_LOAD_ROWS4(9, 10, 11, 12, a6); OVL_LOAD_2(16, a4, 15, a6); OVL_PUT_STQ_SCROLL_POSITION_2(22, a0, a1, a5);"),
    "OVL_PUT_LIT_COLOR": ("pppppp", "VU0_SET_I_255(); OVL_LOAD_ROWS3(9, 10, 11, a3); OVL_LOAD_ROWS4(13, 14, 15, 16, a4); VU0_LQC2(19, 0, a5); VU0_LQC2(18, 0, a1); OVL_PUT_LIT_COLOR(a0);"),
    "OVL_PUT_LIT_COLOR_NORMAL": ("pppppp", "VU0_SET_I_255(); OVL_LOAD_ROWS3(9, 10, 11, a3); OVL_LOAD_ROWS4(13, 14, 15, 16, a4); VU0_LQC2(19, 0, a5); OVL_PUT_LIT_COLOR_NORMAL(a0, a1);"),
    "OVL_PUT_LIT_COLOR_VF31": ("pppppp", "VU0_SET_I_255(); OVL_LOAD_ROWS3(9, 10, 11, a3); OVL_LOAD_ROWS4(13, 14, 15, 16, a4); VU0_LQC2(19, 0, a5); OVL_PUT_LIT_COLOR_VF31(a0, a1);"),
    "OVL_PUT_LIT_RGBA": ("pppppp", "VU0_SET_I_255(); OVL_LOAD_ROWS3(9, 10, 11, a3); OVL_LOAD_ROWS4(13, 14, 15, 16, a4); VU0_LQC2(19, 0, a5); OVL_PUT_LIT_RGBA(a0, a1, a2);"),
    "OVL_PUT_LIT_RGBA_COLOR2": ("pppppp", "VU0_SET_I_255(); OVL_LOAD_ROWS3(9, 10, 11, a3); OVL_LOAD_ROWS4(13, 14, 15, 16, a4); VU0_LQC2(19, 0, a5); OVL_PUT_LIT_RGBA_COLOR2(a0, a1, a2);"),
    "OVL_LIT_RGBA_VF31": ("pppppp", "VU0_SET_I_255(); OVL_LOAD_ROWS3(9, 10, 11, a3); OVL_LOAD_ROWS4(13, 14, 15, 16, a4); VU0_LQC2(19, 0, a5); OVL_LIT_RGBA_VF31(a0, a1, a2); VU0_SQC2(31, 0, a0);"),
    "OVL_PUT_XYZ": ("pp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZ(22, a0);"),
    "OVL_PUT_XYZF": ("pp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF(22, a0);"),
    "OVL_PUT_XYZF_2": ("ppp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF_2(22, a0, a2);"),
    "OVL_PUT_XYZF_AND": ("pp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF_AND(22, a0, 160);"),
    "OVL_PUT_XYZF_3": ("pp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF_3(22, a0, a1);"),
    "OVL_PUT_XYZF_RAISED": ("pp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF_RAISED(22, a0);"),
    "OVL_PUT_XYZF_RAISED_2": ("pp", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF_RAISED_2(22, a0);"),
    "OVL_PUT_XYZF_FOG": ("ppf", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_PUT_XYZF_FOG(22, a0, a2);"),
    "OVL_SET_CORNER_FOG": ("ppf", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_SET_CORNER_FOG(22, a2); VU0_SQC2(22, 0, a0);"),
    "OVL_FOG_XYZF_VF31": ("ppf", "VU0_LQC2(22, 0, a1); VU0_LQC2(17, 16, a1); OVL_ZERO_VF21(); OVL_FOG_XYZF_VF31(22, a2); VU0_SQC2(31, 0, a0);"),
    "OVL_LIT_MESH_SETUP": ("ppppp", "OVL_LIT_MESH_SETUP(a4, a3); OVL_PROJECT_CORNER(23, a1, a2, a0); VU0_SQC2(23, 48, a0); VU0_SQC2(21, 64, a0);"),
    "OVL_XFORM_POINT_VF26": ("ppp", "OVL_XFORM_POINT_VF26(a0, a1, a2);"),
    "OVL_XFORM_VF18": ("ppp", "OVL_LOAD_ROWS4_PAIRS(5, 6, 7, 8, a2); OVL_XFORM_VF18(a0, a1); VU0_SQC2(18, 16, a0);"),
    "OVL_PROJECT_CORNER_S16": ("php", "VU0_LOAD_MATRIX_ROWS(a2); OVL_PROJECT_CORNER_S16(24, a0, a1); VU0_SQC2(24, 16, a0);"),
    "OVL_PROJECT_S16_VF31": ("phph", "OVL_LOAD_ROWS4(10, 11, 12, 13, a2); VU0_LQC2(19, 0, a2); OVL_PROJECT_S16_VF31(23, a1); VU0_SQC2(23, 0, a0); OVL_PUT_STQ_S16(23, (u8 *)a0 + 16, a3); OVL_PUT_XYZF(23, (u8 *)a0 + 32);"),
    "OVL_BLEND_VF5_VF6": ("ppf", "OVL_LOAD_2(5, a1, 6, a0); OVL_BLEND_VF5_VF6(a0, a2);"),
    "OVL_PROJECT_ORIGIN": ("pppp", "OVL_PROJECT_ORIGIN(a1, a2); OVL_LOAD_ROWS4(5, 6, 7, 8, a3); OVL_ENV_DIRECTION(a0, a2);"),
    "OVL_NORMALIZE_VF29": ("p", "OVL_NORMALIZE_VF29(a0);"),
    "OVL_PUT_ENV_CORNER": ("ppppppp", "VU0_SET_I_255(); VU0_LQC2(22, 0, a1); VU0_LQC2(18, 16, a1); OVL_ZERO_VF21_LOAD_3(25, a2, 16, a3, 26, a4); OVL_LOAD_ROWS3_AND(9, 10, 11, a5, 19, a6); OVL_LOAD_ROWS_0122(12, 13, 14, 15, a6); OVL_PUT_ENV_CORNER(22, a0, a3);"),
    "OVL_COPY_VEC_NR": call("OVL_COPY_VEC_NR", "pp"),
    "OVL_COPY_VEC_2_NR": call("OVL_COPY_VEC_2_NR", "pppp"),
    "OVL_MUL_FTOI0_DST_FIRST": call("OVL_MUL_FTOI0_DST_FIRST", "ppp"),
    "OVL_SCALE_XYZ_INPLACE_V0_A1": call("OVL_SCALE_XYZ_INPLACE_V0_A1", "pf"),
    "OVL_FACE_NORMAL_VF6": call("OVL_FACE_NORMAL_VF6", "pppp"),
    "OVL_SET_128": call("OVL_SET_128", "ppp"),
    "OVL_SCALE_MATRIX": call("OVL_SCALE_MATRIX", "pf"),
    "OVL_ZERO_2": ("p", "OVL_ZERO_2(a0, 0x20, 0x30);"),
    "OVL_LOAD_MATRICES": ("pptp", "OVL_LOAD_MATRICES_LIMITS(a1, a2, a3, a2 + 0x1200); VU0_SQC2(20, 80, a0); OVL_LOAD_MATRICES(a1, a2, a3); VU0_SQC2(12, 0, a0); "
                          "VU0_SQC2(15, 16, a0); VU0_SQC2(16, 32, a0); VU0_SQC2(19, 48, a0); VU0_SQC2(21, 64, a0);"),
    "OVL_LOAD_ROWS4_2": ("pp", "OVL_LOAD_ROWS4_2(28, 29, 30, 31, 192, 24, 25, 26, 27, 128, a1, a1 + 192, a1 + 128); VU0_SQC2(29, 0, a0); VU0_SQC2(31, 16, a0); "
                         "VU0_SQC2(24, 32, a0); VU0_SQC2(26, 48, a0); VU0_SQC2(27, 64, a0);"),
    "OVL_REPEAT_2": ("p", "OVL_REPEAT_2(a0, 0x80, 0x90);"),
    "OVL_LOAD_2_OFF": ("pp", "OVL_LOAD_2_OFF(8, 0x40, 9, 0x50, a1); VU0_SQC2(8, 0, a0); VU0_SQC2(9, 16, a0);"),
    "ovl corner distances": ("tpptti", "VU0_LQC2(21, 0, a1); T_SEL(OVL_CORNER_DISTANCES_YZ(a1, a0), ovl_corner_distances_yz(a1 + 0x40, a0 + 0x1280));"),
    "ovl faded triangle": ("tpptti", "int pkt; OVL_LOAD_ROWS4(16, 17, 18, 19, a2); T_SEL(OVL_PUT_FADED_TRIANGLE(pkt, a1, a0), "
                           "(vu0m_copy(a3, a0 + 0x1100), ovl_put_faded_triangle(a3 + 16, a1, a0 + 0x1120), T_U(a0, 0x1048) = T_U(a0, 0x1044)));"),
    "ovl orbit point": ("tpptti", "int pkt; OVL_LOAD_ROWS4(16, 17, 18, 19, a2); T_SEL(OVL_PUT_ORBIT_POINT(pkt, a1, a0, a4), "
                        "(vu0m_copy(a3, a0 + 0x1100), ovl_put_orbit_point(a3 + 16, a1 + 0x20, T_F(a1, 0x10), T_F(a1, 8), T_H(a1, 0x1C), a1[2], a4), "
                        "T_U(a0, 0x1048) = T_U(a0, 0x1044)));"),
    "ovl transform mesh": ("ppph", "T_SEL(OVL_TRANSFORM_MESH(a1, a3, a2, a0), ovl_transform_mesh(a1, a2, a0, T_H(a3, 0x12)));"),
    "ovl fade by height": ("tpptti", "T_SEL(OVL_FADE_BY_HEIGHT(a5, a1, a0), (ovl_fade_by_height(a2, a4, a3, T_H(a5, 0x12), T_F(a0, 0x414), T_F(a0, 0x420)), "
                           "T_U(a1, 0x44) = T_U(a1, 0x20)));"),
    "OVL_SPLIT_TRIANGLE_6": ("tppphpp", "OVL_LOAD_2_OFF(8, 0, 9, 16, a6); VU0_LQC2(10, 32, a6); VU0_LQC2(11, 48, a6); OVL_SPLIT_TRIANGLE_6(a1, a2, a3, a4, a0, a5);"),
    "ovl arc": ("tpptti", "int n; n = T_SEL(0, 0); OVL_LOAD_ROWS4(16, 17, 18, 19, a2); T_SEL(OVL_PUT_ARC(a1, a0, a4, n), ovl_test_arc(a0, a1, a3, a4));"),
    "OVL_FAN_SETUP": ("pppp", "T_SEL(OVL_FAN_SETUP(a2, a1, a0), ovl_fan_setup(a2, a1, a0 + 72, a0 + 48, a0 + 80)); "
                      "T_SEL(OVL_FAN_PROJECT(a0), ovl_fan_project(a0)); T_SEL(OVL_PUT_FAN(a0, a3, a3 + 0x300), ovl_put_fan(a0 + 16, a3, a3 + 0x300));"),
    "OVL_FAN_PROJECT": ("pppX", "T_SEL(OVL_FAN_SETUP(a2, a1, a0), ovl_fan_setup(a2, a1, a0 + 72, a0 + 48, a0 + 80)); "
                        "T_SEL(OVL_FAN_PROJECT(a0), ovl_fan_project(a0)); OVL_GET_STATUS(a3); OVL_AND(a3, 0x80);"),
    "ovl trace triangle": ("pppppp", "OVL_LOAD_RAY(a3 + 0x40, a3 + 0x50, a5); T_SEL(OVL_TRACE_TRIANGLE(a0, a1, a2, a3, a4), "
                           "ovl_trace_triangle(a0, a1, a2, (float *)(a3 + 208), (s32 *)(a3 + 212), (s8)a3[219], a4));"),
    "chr triangle": ("tppppppp", "T_SEL(CHR_VU0_INIT_STATE(a0, a1, a2, a3, a1 + 0x60, a1 + 0x70, 0), T_NONE); T_SEL(CHR_VU0_MUL_MTX(a0, a4), T_NONE); "
                     "T_SEL(CHR_VU0_DRAW_TRI(a0, a5, a6), chr_test(a0, a1, a2, a3, a4, a5, a6, a7));"),
    "p1 reflection": ("ttppptitc", "int prim; prim = T_SEL(a1, 0); T_SEL(P1_MD_LOAD_CLIP_BOUNDS(a7), T_NONE); T_SEL(P1_MD_DRAW_TRIS_REFLECTION_FOG(prim, a8, a2, a3, a0, \"4\"), "
           "p1_test_draw(a0, a1, a2, a3, a4, a6, a5, a7, a8, 4, P1_MD_LIT | P1_MD_ENV));"),
    "p1 reflection unlit": ("ttppptitc", "int prim; prim = T_SEL(a1, 0); T_SEL(P1_MD_LOAD_CLIP_BOUNDS(a7), T_NONE); T_SEL(P1_MD_DRAW_TRIS_REFLECTION(prim, a8, a2, a3, a0, \"5\"), "
           "p1_test_draw(a0, a1, a2, a3, a4, a6, a5, a7, a8, 5, P1_MD_ENV));"),
    "p1 fade": ("ttppptitc", "int prim; prim = T_SEL(a1, 0); T_SEL(P1_MD_LOAD_CLIP_BOUNDS(a7), T_NONE); T_SEL(P1_MD_DRAW_TRIS_WEIGHT_FADE_VTX16(prim, a8, a2, a3, a0), "
           "p1_test_draw(a0, a1, a2, a3, a4, a6, a5, a7, a8, 4, P1_MD_LIT | P1_MD_FADE));"),
    "p1 fade fog": ("ttppptitc", "int prim; prim = T_SEL(a1, 0); T_SEL(P1_MD_LOAD_CLIP_BOUNDS(a7), T_NONE); T_SEL(P1_MD_DRAW_TRIS_WEIGHT_FADE(prim, a8, a2, a3, a0), "
           "p1_test_draw(a0, a1, a2, a3, a4, a6, a5, a7, a8, 5, P1_MD_LIT | P1_MD_FADE | P1_MD_PRIM_COLOR | P1_MD_FOG));"),
    "p1 pieces": ("ttppptitc", "int prim; prim = T_SEL(a1, 0); T_SEL(P1_MD_LOAD_CLIP_BOUNDS(a7), T_NONE); T_SEL(P1_MD_DRAW_TRIS_DISSOLVE_VTX16(prim, a8, a2, a3, a0), "
           "p1_test_draw(a0, a1, a2, a3, a4, a6, a5, a7, a8, 4, P1_MD_LIT | P1_MD_PRIM_COLOR | 256));"),
    "p1 pieces fog": ("ttppptitc", "int prim; prim = T_SEL(a1, 0); T_SEL(P1_MD_LOAD_CLIP_BOUNDS(a7), T_NONE); T_SEL(P1_MD_DRAW_TRIS_DISSOLVE(prim, a8, a2, a3, a0, \"b 5b\\n\\taddi $14, $14, 1\\n\\t\"), "
           "p1_test_draw(a0, a1, a2, a3, a4, a6, a5, a7, a8, 5, P1_MD_LIT | P1_MD_PRIM_COLOR | P1_MD_FOG | 256));"),
    "p1 transform": ("ptppphtp", "T_SEL(P1_MD_TRANSFORM_VERTS_5E50(a5, a0, a1), p1_test_transform(a0, a1, a2, a3, a4, a5, a6, a7));"),
})
# overlays end
# helpers of the rc, yi and platform files
CASES.update({n: call(n, k) for k, names in {
    "p": "libvu0_unit_matrix",
    "pp": """RC_VEC4_ADD_INPLACE libvu0_normalize libvu0_transpose libvu0_inverse_rigid libvu0_copy_vector libvu0_copy_matrix
             libvu0_ftoi4 libvu0_ftoi0""",
    "pi": "RC_VEC4_ITOF0 libvu0_itof4 libvu0_itof0",
    "ppp": """RC_VEC4_SUB RC_VEC3_SUB_SRC_FIRST libvu0_apply_matrix libvu0_mul_matrix libvu0_cross libvu0_add libvu0_sub libvu0_mul
              libvu0_translate""",
    "ppf": "RC_VEC4_SCALE libvu0_div libvu0_div_xyz libvu0_scale libvu0_scale_xyz",
    "pf": "RC_VEC4_SCALE_INPLACE RC_VEC3_SCALE_INPLACE", "pppf": "libvu0_lerp libvu0_lerp_xyz", "ppff": "libvu0_clamp",
}.items() for n in names.split()})
CASES.update({
    "RC_VEC3_SCALE_F": ("Ippf", "RC_VEC3_SCALE_F(a1, a2, a3, a0);"),
    "RC_VEC3_ADD_VF31": ("ppp", "RC_VEC3_ADD_VF31(a1, a2); VU0_SQC2_NR(31, 0, a0);"),
    "VU0_LOAD_MATRIX_ROWS_NM": ("pp", "VU0_LOAD_MATRIX_ROWS_NM(a1); yi_transform_triangle(a0);"),
    "yi_transform_point": ("pp", "yi_load_point_matrix(a1); yi_transform_point(a0);"),
    "yi rgb to hsv": ("mpppp", "VU0_LOAD_VF1_I(a4, a4); YI_RGB_TO_HSV(a0, a1, a2, a3, 0, 0, 0);"),
    "yi rgb to hsl": ("mpppp", "VU0_LOAD_VF1_I(a4, a4); YI_RGB_TO_HSL(a0, a1, a2, a3);"),
    "yi mul add": ("mpppp", "YI_COLOR_LOAD_MUL_ADD(a1, a2, a3, a4, a1); YI_COLOR_MUL_ADD(a0);"),
    "yi mul add x4": ("mpppp", "YI_COLOR_LOAD_MUL_ADD(a1, a2, a3, a4, a1); YI_COLOR_MUL_ADD_X4(a0);"),
    "yi lut": ("mppp", "YI_COLOR_LOAD_MATRICES(a1, a2, a3); YI_COLOR_LUT(a0);"),
    "yi contrast": ("mp", "VU0_LQC2(12, 0, a1); YI_COLOR_CONTRAST_X4(a0);"),
    "vu0 memory": ("ppI", "VU0_SET_CONTROL(1, 7); VU0_LQC2(1, 0, a1); VU0_MEM_STORE_VF1(); VU0_LQC2(1, 16, a1); VU0_MEM_STORE_VF1(); "
                   "VU0_SET_CONTROL(1, 7); VU0_MEM_LOAD_VF1(); VU0_SQC2(1, 0, a0); VU0_GET_CONTROL(a2, 1);"),
    "libvu0_dot": ("Fpp", "a0 = libvu0_dot(a1, a2);"),
    "libvu0_project_points": ("ppp", "libvu0_project_points(a0, a1, a2, 3, 1);"),
    "libvu0_project_points 4 bits": ("ppp", "libvu0_project_points(a0, a1, a2, 1, 0);"),
    "libvu0_project_point": ("ppp", "libvu0_project_point(a0, a1, a2, 1);"),
    "libvu0_project_point 4 bits": ("ppp", "libvu0_project_point(a0, a1, a2, 0);"),
    "libvu0_clip_screen": ("Im", "a0 = libvu0_clip_screen(a1);"),
    "libvu0_clip_screen3": ("Immm", "a0 = libvu0_clip_screen3(a1, a2, a3);"),
    "libvu0_all_outside": ("Immmm", "int n = 2; LIBVU0_ALL_OUTSIDE(a0, a1, a2, a3, a4, n);"),
})
for mode in range(8):
    CASES["refract %d" % mode] = ("Impmpmpp", "PPP_REFRACT_INIT_VU0(a4, a2, a3, a1, a6, a7); PPP_REFRACT_DRAW_TRI(a1, a5, %d, %d, %d, a7, a0); "
                                  "a0 &= 0xC0;" % (mode & 1, mode >> 1 & 1, mode >> 2))

# ---- the effect runtime: the block of vu0.h for src/game/op and src/game/op/op_vu0.h ----
CASES.update({n: call(n, k) for k, names in {
    "p": "MMI_ZERO_20 MMI_ZERO_32 MMI_ZERO_256 MMI_UNIT_MATRIX", "pf": "MMI_SCALE_MATRIX",
    "pp": "MMI_SCALE_MATRIX_XYZ vu0_normalize_basis",
    "ppp": "vu0_translate_matrix vu0_mul_matrix33 vu0_apply_basis_vf26 vu0_project_point_ftoi4 vu0_direction",
    "ppf": "vu0_scale_vec3_vf30 vu0_scale_xyzw_vf30", "pppp": "OP_MIRROR_BEGIN OP_MIRROR_END",
}.items() for n in names.split()})
CASES.update({
    "vu0_distance_xyz_gpr": ("Fpp", "a0 = vu0_distance_xyz_gpr(a1, a2);"),
    "MMI_EXPAND_U8X4_SQ": ("pb", "u_long128 q; int v; LOAD_WORD(v, 4, a1); MMI_EXPAND_U8X4(q, v); MMI_SQV(q, 32, a0); "
                        "MMI_EXPAND_U8X4_SQ(a0, 64, v);"),
    "OP_FILL4": ("ppppp", "u_long128 q; MMI_LQV(q, 0, a4); OP_FILL4(q, a0, a1, a2, a3); OP_FILL4(q, a0, a1, a2, a3);"),
    "OPU_CLAMP_RGBA": ("Ip", "u32 k; OPU_CLAMP_RGBA(a0, a1, 0, k);"),
    "OPF_LOAD_FTOI0": ("Ip", "OPF_LOAD_FTOI0(a0, *(float *)a1);"),
    "OPF_SQRT": ("Ff", "OPF_SQRT(a0, a1);"),
    "op_rgba_to_shade": ("pb", "int v; LOAD_WORD(v, 4, a1); op_rgba_to_shade(a0, v);"),
    "op_light_blend": ("ppf", "op_light_blend_direction(a0, a1, a2, 0x3C23D70A); op_light_blend_color(a0, a1, 0x41200000);"),
    # whole structs: the C versions take the size from the type, here types of the size on the EE
    "OPUS_POOL_COPY": ("pp", "T_SEL(OPUS_POOL_COPY(a0, a1), OPUS_POOL_COPY((struct { u8 b[0x100]; } *)a0, a1));"),
    "OPUS_SLOT_CLEAR": ("p", "T_SEL(OPUS_SLOT_CLEAR(a0), OPUS_SLOT_CLEAR((struct { u8 b[0x100]; } *)a0));"),
    "OPUS_RESET_TASKS": ("p", "T_SEL(OPUS_RESET_TASKS(a0), OPUS_RESET_TASKS((struct { u32 tasks[4]; u8 waitTicks[4]; } *)a0));"),
    "OP_CHR_STATUS_CLEAR": ("p", "T_SEL(OP_CHR_STATUS_CLEAR(a0), OP_CHR_STATUS_CLEAR((struct { u8 b[32]; } *)a0));"),
    "OPUS_MOTION": ("p", "OPUS_MOTION_LOAD_POSITION(a0); OPUS_MOTION_SET_SCALE(0x3F400000); OPUS_MOTION_LOAD_VELOCITY(a0); "
                    "OPUS_MOTION_INTEGRATE(a0); OPUS_MOTION_STORE_POS(a0);"),
    "OP_RAND_FLOAT": ("FFib", "u32 k; int v; LOAD_WORD(v, 4, a3); VU0_RAND_SEED(v); OP_RAND_FLOAT(a0, k, 40.0f); "
                      "OP_RAND_FLOAT_POSITIVE(a1, k, 7.0f); OP_RAND_FLOAT(a0, k, 40.0f);"),
    "OP_RAND_INT": ("IIb", "int v; LOAD_WORD(v, 4, a2); VU0_RAND_SEED(v); OP_RAND_INT(a0, 5000); OP_RAND_INT_POSITIVE(a1, 900); "
                    "OP_RAND_INT(a0, 5000);"),
    # as they are (seed 0: both words are 0), then with x and with z set
    "OP_DIRECTION_NOT_VERTICAL": ("IIIpp", "u32 *q; int v; OP_DIRECTION_NOT_VERTICAL(a0, a3); v = 1; *(u32 *)(a3) = v; "
                                  "OP_DIRECTION_NOT_VERTICAL(a1, a3); q = (u32 *)a4; *(u32 *)&(q)[2] = v; OP_DIRECTION_NOT_VERTICAL(a2, q);"),
    "op_status_shade": ("pb", "op_status_shade(a0, STATUS(a1));"),
    "op_light_from_slot": ("ppp", "op_light_from_slot(a0, SLOT(a1), SLOT(a2));"),
    "OP_FIFO_LENGTH": ("p", "OP_FIFO_LENGTH_BEGIN(); OP_FIFO_LENGTH_ADD(a0, 0, 16); OP_FIFO_LENGTH_ADD(a0, 16, 48);"),
    "OP_STORE_ST_PLUS_ONE": ("pp", "u_long128 q; MMI_LQV(q, 0, a1); OP_STORE_ST_PLUS_ONE(a0, q);"),
    "OP_XYZ2_FAR": ("p", "u_long128 q; OP_XYZ2_FAR_7000(q); MMI_SQV(q, 0, a0); OP_XYZ2_FAR_9000(q); MMI_SQV(q, 16, a0);"),
    "OP_TEX0": ("IIpb", "u_long128 q; u32 k; MMI_LQV(q, 0, a3); OP_TEX0_BASES(a0, a1, q); OP_STORE_TEX0((TexGroup *)a2, q, k);"),
    "OP_TEX0_SET_BASES": ("buu", "u64 t; t = 0xFEDCBA9876543210ULL; OP_TEX0_SET_BASES(t, a1, a2); *(u64 *)(a0) = t;"),
    "OP_TEX0_ORIGINAL": ("buu", "u64 t; OP_TEX0_ORIGINAL(t, 0xFEDCBA9876543210ULL, 129, a1, 299, a2); *(u64 *)(a0) = t;"),
    "OP_TEX0_FROM_BASES": ("buu", "u64 t; OP_TEX0_FROM_BASES(t, a1, a2); *(u64 *)(a0) = t;"),
    "OP_MD_BBOX_TRANSFORM_VERTS": ("Ippp", "Vu0Vec *v; VU0_LQC2(16, 0, a3); VU0_LQC2(17, 16, a3); v = (Vu0Vec *)a2; a0 = 9; "
                                   "OP_MD_BBOX_TRANSFORM_VERTS(a1, v, a0); a0 = 0; VU0_SQC2(16, 0, a3); VU0_SQC2(17, 16, a3);"),
})
# op_md_vu0.h, unlit faces straight to the GIF: a1 = records, a2 = their number, a3 = ModelRenderScratch in the EE layout with the
# packet buffers behind it, a4 = projected vertices, a5 = clip bounds. a0 = first word behind the last record.
MD_MEMBERS = {"triangles": 0x1E0, "quads": 0x1E4, "packetBytes": 0x2C0, "state.request.packet": 0x334,
              "s2": 0x3D0, "s1": 0x3E0, "s0": 0x3F0}  # the last three of P1MdSavedRegs; members that are "m" operands
MD_DIRECT = "T_LOAD(27, a5); T_LOAD(28, a5 + 16); T_LOAD(29, a5 + 32); T_MD_BEGIN(a3); %s; T_MD_END(a3); T_GET(a0, a1, 0);"
CASES.update({n: ("Xtctpp", MD_DIRECT % (n + "(a1, a2, a3, a4)")) for n in (
    "OP_MD_DRAW_DIRECT_TRI_UNTEX", "OP_MD_DRAW_DIRECT_TRI_TEX", "OP_MD_DRAW_DIRECT_QUAD_UNTEX", "OP_MD_DRAW_DIRECT_QUAD_TEX",
    "OP_MD_DRAW_DIRECT_TRI_UNTEX_20")})
CASES["OP_MD_DRAW_DIRECT_TRI_TEX_22"] = (
    "Xtctpp", MD_DIRECT % "OP_MD_DRAW_DIRECT_TRI_TEX_22(a1, a2, a3, a4, a5)")
# name: size of a record, offset of its vertex indices, corners, registers in the GIF tag
MD_RECORDS = {"TRI_UNTEX": (0x14, 0xC, 3, 6), "TRI_TEX": (0x20, 0xC, 3, 9), "QUAD_UNTEX": (0x18, 0x10, 4, 8), "QUAD_TEX": (0x28, 0x10, 4, 12),
              "TRI_UNTEX_20": (0x20, 0xC, 3, 9), "TRI_TEX_22": (0x20, 0xC, 3, 9)}


# op/opp, op/opu, abm and particle. More kinds: u = u32 value, n = int value, c = count 1..60, X = exact u32 out, t = table of
# 4096 floats. T_SEL(asm, c): helpers that take structures get EE offsets in the asm and pointers in the C version.
CASES.update({
    "OPP_RANDOM_SCALED": ("In", "OPP_RANDOM_SCALED(a0, a1); OPP_RANDOM_SCALED(a0, a1);"),
    "OPP_RANDOM_BELOW": ("Inu", "OPP_RANDOM_COUNT(a1); a2 = 0x3F800000; OPP_RANDOM_BELOW(a0, a2); OPP_RANDOM_COUNT(a1); OPP_RANDOM_BELOW(a0, a2);"),
    "OPP_RANDOM_BELOW_COUNT": ("In", "OPP_RANDOM_BELOW_COUNT(a0, a1); OPP_RANDOM_BELOW_COUNT(a0, a1 + 1);"),
    "OPP_COPY_MATRIX": call("OPP_COPY_MATRIX", "pp"),
    "OPP_ZERO_TWO_MATRICES": call("OPP_ZERO_TWO_MATRICES", "pp"),
    "OPP_PACK_COLOR": ("Xp", "T_SEL(OPP_PACK_COLOR(a0, a1), a0 = vu0m_pack_color(vu0m_load(a1 + 0x40)));"),
    "OPP_CLAMP_ALPHA": ("ppu", "OPP_CLAMP_ALPHA(SLOT(a0), 0, (ShapeDrawParams *)a1, a2);"),
    "OPP_UNPACK_COLOR": call("OPP_UNPACK_COLOR", "pb"),
    "OPP_LOAD_FTOI0": ("Xp", "T_SEL(OPP_LOAD_FTOI0(a0, a1, pos[0]), a0 = vu0m_ftoi(T_F(a1, 0x90)));"),
    "OPP_FTOI0_INPLACE": ("If", "T_RAW(a0, a1); OPP_FTOI0_INPLACE(a0);"),
    "OPP_PARALLEL_LIGHT": ("pppp", "T_SEL(OPP_PARALLEL_LIGHT(a0, a1, a2, a3), vu0m_parallel_light(a0 + 0x90, a1 + 0x90, "
                           "T_F(a1, 0x3C), T_F(a1, 0x4C), T_U(a1, 0xC8), a2, a3));"),
    "OPP_POINT_LIGHT": ("ppp", "T_SEL(OPP_POINT_LIGHT(a0, a1, a2), vu0m_point_light(a0 + 0x90, T_F(a0, 0x4C), T_U(a0, 0xC8), a1, a2));"),
    "OPP_POINT_LIGHT_MDC": ("ppp", "T_SEL(OPP_POINT_LIGHT_MDC(a0, a1, a2), vu0m_point_light_mdc(a0 + 0x90, T_F(a0, 0x3C), T_F(a0, 0x4C), T_U(a0, 0xC8), a1, a2));"),
    "OPP_SCALE_BITS": ("Xf", "T_RAW(a0, a1); OPP_SCALE_BITS(a0, 0x3D800000);"),
    "OPP_COLOR_SCALED": ("puu", "OPP_COLOR_SCALED(a0, a1, a2, 0x3C800000);"),
    "OPP_POINT_LIGHT_COLOR": ("ppu", "T_SEL(OPP_POINT_LIGHT_COLOR(a0, a2, a1), vu0m_point_light_color(T_U(a0, 0xC8), T_F(a0, 0x3C), a1));"),
    "OPP_TRAIL_LERP": ("pppfu", "T_SEL(OPP_TRAIL_LERP(a0, a1, a2, a3, a4), "
                       "vu0m_trail_lerp(a0 + 0xF0, vu0m_load(a1), vu0m_load(a2), a3));"),
    "OPP_TRAIL_LERP_LOADED": ("pppf", "OPP_TRAIL_LOAD_A(a1); OPP_TRAIL_LOAD_B(a2); OPP_TRAIL_LOAD_T(a3); T_SEL(OPP_TRAIL_LERP_LOADED(a0), "
                              "vu0m_trail_lerp(a0 + 0xF0, vu0_regs.vf[31], vu0_regs.vf[30], vu0_regs.vf[28].f[0]));"),
    "OPP_TRAIL_FOLLOW": ("ppfff", "T_SEL(OPP_TRAIL_FOLLOW(a0, a1, a2, a3, a4, 0), "
                         "vu0m_trail_follow(a0, a1 + 0x40, a2, a3, a4, (s32 *)(a1 + 0x50)));"),
    "OPP_TRAIL_COLOR_RAMP": ("puucn", "T_SEL(OPP_TRAIL_COLOR_RAMP(a0, a1, a2, a3, a4), "
                             "vu0m_trail_color_ramp(a0 + 0x10, a0 + 0x20, a1, a2, a3, a4));"),
    "OPP_TRAIL_COLOR_NEXT": ("ppu", "T_SEL(OPP_TRAIL_COLOR_NEXT(a0, a1, a1, a2), "
                             "T_U(a1, 4) = vu0m_trail_color_next(a0 + 0x10, a0 + 0x20));"),
    "OPP_ANM_INTEGRATE": ("pp", "T_LOAD(16, a0 + 0x10); T_LOAD(17, a0 + 0x20); T_LOAD(18, a0 + 0x30); T_SEL(OPP_ANM_INTEGRATE(a0, a1), "
                          "(vu0m_anm_move(a0 + 0x10, a0 + 0x20), T_H(a0, 0xC) += T_H(a0, 0xE), T_H(a0, 0x3C) += T_H(a0, 0x3E), "
                          "T_U(a1, 4) = T_U(a0, 0x1C) = vu0m_add_u8x4(T_U(a0, 0x1C), T_U(a0, 0x2C))));"),
    "OPP_ANM_SCALE": ("ppp", "T_LOAD(16, a0); T_LOAD(30, a1); OPP_ANM_SCALE_VF27(0x3E800000); OPP_ANM_SCALE(0x3D800000); "
                      "OPP_ANM_ADD_VF30_SCALE(); OPP_ANM_SCALE_KEPT(); T_STORE3(16, a2);"),
    "OPP_ANM_ADD_LERP": ("ppp", "T_LOAD(16, a1); T_LOAD(29, a2); "
                         "T_SEL(OPP_ANM_ADD_LERP(a0), vu0m_anm_add_lerp(a0 + 0xC0, a0 + 0xD0)); T_STORE3(16, a2);"),
    "OPP_ANM_MATRIX": ("pppt", "T_LOAD(16, a2); T_SEL(OPP_ANM_MATRIX(a0, a1, a3), "
                       "vu0m_anm_matrix(a1 + 0x80, a1 + 0x40, a1 + 0x2C0, (float *)a3, T_H(a0, 0x3C), T_H(a0, 0xC)));"),
    "op_store_rgba_words": ("pb", "int v; LOAD_WORD(v, 4, a1); op_store_rgba_words((u_long128 *)(a0 + 32), v);"),
    "MMI_EXPAND_U8X4": ("p", "T_SEL(u_long128 q; MMI_EXPAND_U8X4(q, 0x12F48056), u_long128 q; MMI_EXPAND_U8X4(q, 0x12F48056)); T_STOREQ(q, a0);"),
    "MIPS_CVT_W_S": ("Xf", "T_SEL(MIPS_CVT_W_S(a0, a1), a0 = vu0m_ftoi(a1));"),
    "VU0_UNIT_MATRIX_VF4": call("VU0_UNIT_MATRIX_VF4", "p"),
    # abm
    "VU0_ABM_LOAD_PRODUCT": ("pphp", "VU0_ABM_LOAD_PRODUCT(a0, a1); VU0_ABM_XFORM_XY4(a3, a2);"),
    "VU0_ABM_MUL_MATRIX_SPLIT": call("VU0_ABM_MUL_MATRIX_SPLIT", "ppp"),
    "VU0_ABM_MUL_MATRIX_PAIRED_XY": call("VU0_ABM_MUL_MATRIX_PAIRED_XY", "ppp"),
    "VU0_ABM_PERSP_DIV_TO": call("VU0_ABM_PERSP_DIV_TO", "ppf"),
    "VU0_ABM_PERSP_DIV_Q": ("pfF", "VU0_ABM_PERSP_DIV_Q(a0, a1, a2);"),
    "VU0_ABM_FTOI4_XY": call("VU0_ABM_FTOI4_XY", "pp"),
    "VU0_ABM_FTOI4_XY_SRC_FIRST": call("VU0_ABM_FTOI4_XY_SRC_FIRST", "pp"),
    "VU0_ABM_SCALE_ST": call("VU0_ABM_SCALE_ST", "ppf"),
    "VU0_ABM_LENGTH_XYZ": call("VU0_ABM_LENGTH_XYZ", "Fp"),
    "VU0_ABM_NORMALIZE_XYZ": call("VU0_ABM_NORMALIZE_XYZ", "Fp"),
    "VU0_ABM_SQRT_SPLIT": call("VU0_ABM_SQRT_SPLIT", "Ff"),
    "VU0_ABM_CLIP_XY": ("Xp", "VU0_ABM_CLEAR_LOW(); VU0_ABM_CLIP_XY(a0, a1, 0x4220000041A00000ULL); a0 &= 0xC0;"),
    "VU0_ABM_RANGE_XY": ("Xp", "VU0_ABM_SET_LOW(0xC2200000C1A00000ULL); VU0_ABM_RANGE_XY(a0, a1, 0x4220000041A00000ULL); a0 &= 0xC0;"),
    "VU0_ABM_RANGE_XY4": ("Xpppp", "VU0_ABM_SET_LOW(0xC2200000C2300000ULL); "
                          "VU0_ABM_RANGE_XY4(a0, a1, a2, a3, a4, 0x4238000042300000ULL); a0 &= 0xC0;"),
    "VU0_ABM_ON_SCREEN": ("Xpu", "VU0_ABM_ON_SCREEN(a0, a1, T_SEL(a2, *(u64 *)(a1 + 0x40))); a0 &= 0xC0;"),
    "MMI_ABM_SPLAT": ("pun", "T_SEL(, u_long128 q;) MMI_ABM_SPLAT(T_SEL(a2, q), a2, a1); T_STOREQ(T_SEL(a2, q), a0);"),
    "MMI_ABM_SPLAT_V": ("pun", "T_SEL(, u_long128 q;) MMI_ABM_SPLAT_V(T_SEL(a2, q), a1); T_STOREQ(T_SEL(a2, q), a0);"),
    "MMI_ABM_COLOR_SCALE_BY": ("Xu", "a0 = 0x5A; MMI_ABM_COLOR_SCALE_BY(a0, a1);"),
    # op/opu
    "OPU_POS_DELTA": ("ppp", "T_SEL(OPU_POS_DELTA(a0, a1, a2), (vu0m_sub(a0, a2 + 0x90, a1 + 0x90, 3), T_F(a0, 0xC) = 1.0f));"),
    "OPU_SET_TRANSLATION": ("pp", "T_SEL(OPU_SET_TRANSLATION(a0, a1), (vu0m_copy(a0 + 0x30, a1 + 0x90), T_F(a0, 0x3C) = 1.0f));"),
    "OPU_LERP_BONES": ("ppfu", "T_SEL(OPU_LERP_BONES(a0, a1, a2, a3), vu0m_lerp_scaled(a0 + 0x40, a1 + 0xC0, a1 + 0xD0, a2, 16.0f));"),
    "OPU_VELOCITY_FROM_POINT": ("pp", "T_SEL(OPU_VELOCITY_FROM_POINT(a0, a1), "
                                "vu0m_store3(a0 + 0x60, vu0m_scalev(vu0m_subv(vu0m_load(a0 + 0x90), vu0m_load(a1), 3), 16.0f, 3)));"),
    "OPU_LENGTH_XYZ": ("p", "T_SEL(OPU_LENGTH_XYZ(a0), T_F(a0, 0x10) = vu0m_len3v(vu0m_load(a0)));"),
    "OPU_NORMALIZE_BASIS": call("OPU_NORMALIZE_BASIS", "p"),
    "OPU_LERP_POS": call("OPU_LERP_POS", "pppff"),
    "OPU_COPY_RESULT_TO_POS": ("pp", "T_SEL(OPU_COPY_RESULT_TO_POS(a0, a1), vu0m_store3(a0 + 0x90, vu0m_load(a1)));"),
    "OPU_ADD_PARAM_XYZ": ("ppp", "T_SEL(OPU_ADD_PARAM_XYZ(a0, a1, a2), "
                          "vu0m_store3(a0 + 0x40, vu0m_addv(vu0m_load(a2), vu0m_load(a1 + 0x40), 3)));"),
    "OPU_LOAD_TEX0": ("ph", "T_SEL(, u_long128 q = 0; u64 v;) OPU_LOAD_TEX0(T_SEL(a1, v), a1); T_SEL(, q = v;) T_STOREQ(T_SEL(a1, q), a0);"),
    "OPU_STORE_TRAIL_PAIR": call("OPU_STORE_TRAIL_PAIR", "ppp"),
    "MMI_ZERO_3Q": call("MMI_ZERO_3Q", "ppp"),
    "MIPS_FILL_4W": call("MIPS_FILL_4W", "pu"),
    "OPU_COLOR_SHADED": ("Xpp", "T_SEL(OPU_COLOR_LOAD_SHADED(a1, a2), (vu0m_color_shade(a1 + 0x40), T_F(a2, 0xC) = 128.0f, "
                         "vu0_regs.vf[31].f[3] = 128.0f)); OPU_COLOR_PACK(a0);"),
    "OPU_COLOR_WORDS": ("Xpp", "OPU_COLOR_LOAD_WORDS(a1); OPU_COLOR_PACK(a0); OPU_COLOR_LOAD_WORDS(a1); OPU_COLOR_STORE_UNIT(a2);"),
    "OPU_COLOR_PACK_RESULT": ("pp", "T_SEL(OPU_COLOR_PACK_RESULT(a0, a1), u32 c = vu0m_pack_color(vu0m_load(a0)); "
                              "__builtin_memcpy((char *)a1 + 0xC8, &c, 4));"),
    "OPU_COLOR_PACK_IN_PLACE": ("Xp", "OPU_COLOR_LOAD_RESULT(a1); a0 = 0x437F0000; OPU_COLOR_PACK_IN_PLACE(a0);"),
    "OPU_COLOR_LOAD_PARAM": ("pp", "T_SEL(OPU_COLOR_LOAD_PARAM(a0, 1), vu0_regs.vf[31] = vu0m_load(a0 + 0x40)); OPU_COLOR_STORE_UNIT(a1);"),
    "OPU_PACK_COLOR": ("Xp", "T_SEL(OPU_PACK_COLOR(a0, a1), a0 = vu0m_pack_color(vu0m_load(a1 + 0x40)));"),
    "OPU_BREAK_UNPACK_UV": ("ph", "OPU_BREAK_UNPACK_UV(T_SEL(a0, (MdcBreakPiece *)a0), T_SEL(a1, (MdcTriangle *)a1));"),
    "OPU_BREAK_PLACE_PIECE": ("ppp", "OPU_BREAK_SET_CENTER(a1); OPU_BREAK_SET_MATRIX(a2); OPU_BREAK_PLACE_PIECE(T_SEL(a0, (MdcBreakPiece *)a0));"),
    "OPU_BREAK_SPIN": ("p", "OPU_BREAK_SPIN(T_SEL(a0, (MdcBreakPiece *)a0));"),
    "OPU_BREAK_MOVE": ("pp", "T_SEL(OPU_BREAK_MOVE(a0, a1), vu0m_break_move((MdcBreakPiece *)a0, a1 + 0x10));"),
    "mdc break": ("Ippppp", "T_SEL(OP_MDC_BREAK_INIT_VU0(a4, a2), (vu0m_zero(a2 + 0x200, 16), T_U(a2, 0x230) = T_U(a2, 0x220) = "
                  "T_U(a2, 0x234) = T_U(a2, 0x224) = T_U(a2, 0x238) = T_U(a2, 0x228) = ~0u, T_U(a2, 0x23C) = T_U(a2, 0x22C) = 0)); "
                  "T_SEL(OP_MDC_BREAK_DRAW_PIECE(a1, a2, a3), if (vu0m_mdc_break_piece(a5, (MdcBreakPiece *)a1, a2 + 0x40, a4 + 0x30)) "
                  "{ T_U(a2, 0x204)++; T_U(a2, 0x208)++; T_U(a2, 0x244) += 0xA0; } T_U(a2, 0x200)++); T_GET(a0, a2, 0x204);"),
    # particle/keTrail
    "KE_MAX_XY": ("p", "KE_MAX_XY(T_SEL(a0, (Vu0Vec *)a0));"),
    "KE_COPY_XYZ": call("KE_COPY_XYZ", "pp"),
    "KE_SCALE_XYZ": call("KE_SCALE_XYZ", "ppf"),
    "KE_SCALE_XY": call("KE_SCALE_XY", "ppf"),
    "KE_ADD_XY": call("KE_ADD_XY", "ppp"),
    "KE_ADD_XYZ": call("KE_ADD_XYZ", "ppp"),
    "KE_SUB_XY": call("KE_SUB_XY", "ppp"),
    "KE_SUB_XYZ": call("KE_SUB_XYZ", "ppp"),
    "KE_PACK_LOAD_SUM": ("Xppp", "KE_PACK_LOAD_SUM(a2, a3); KE_CLIP_XY(1, 31, a0); KE_PACK_STORE(31, a1);"),
    "KE_PACK_LOAD": ("Xppu", "KE_PACK_LOAD(a2); KE_CLIP_XY(1, 2, a0); KE_PACK_SET_ADC(2, a3); KE_PACK_STORE(2, a1);"),
    "KE_NORMALIZE_XY": call("KE_NORMALIZE_XY", "pp"),
    "KE_PERSPECTIVE": call("KE_PERSPECTIVE", "Xppp"),
    "KE_PACK_PERSPECTIVE": call("KE_PACK_PERSPECTIVE", "pp"),
    "KE_SQRT_Y": ("Fp", "KE_SQRT_Y(a0, T_SEL(a1, (Vu0Vec *)a1));"),
    "KE_LENGTH_XYZ_TO": ("pp", "KE_LENGTH_XYZ_TO(T_SEL(a0, (Vu0Vec *)a0), a1);"),
    "KE_LENGTH_XY": call("KE_LENGTH_XY", "Fp"),
    # a0, a1 = strip state for start and body, and for the end; a7 = configuration, size, tint and KeThBP
    "ke ribbon": ("pppppppp", "KE_STRIP_SETUP(a6, a7, a7 + 0x80, a7 + 0x90, a2); T_SEL(KE_STRIP_AGE_COLORS(a7 + 0xA0); "
                  "KE_STRIP_LOAD_FIRST(a3); KE_STRIP_LOAD_SECOND(a3 + 0x30); KE_STRIP_START(a0, a2); KE_STRIP_BODY(a0, a2); KE_STRIP_END(a1, a2), "
                  "t_ke_ribbon(a0, a1, (KeQw *)a2, a3, a4, a5, T_F(a7, 0xD0)));"),
    "ke haze": ("Ipppppp", "T_SEL(, KeHazeArg h; __builtin_memcpy(h.pos, a4, 32); __builtin_memcpy(h.offset, a4 + 0x30, 16); "
                "h.width = T_F(a4, 0x58); h.height = T_F(a4, 0x5C);) KE_HAZE_SETUP(T_SEL(a1, (HazeSetup *)a1), a2, a3, T_SEL(a4, &h)); "
                "KE_HAZE_DRAW(a0, T_SEL(a4, &h), a5, a6);"),
})

# battle, tk, atel and op/opf
CASES.update({n: call(n, k) for k, names in {
    "p": "op_light_flip_directions", "pf": "ms_scale_xyzw ms_div_xyzw", "ppp": "ms_project_point ms_cross tk_spline3_point tk_spline3_tangent "
    "tk_spline4_point tk_spline4_tangent", "pppp": "MS_ROTATE_MATRIX_X MS_ROTATE_MATRIX_Y MS_ROTATE_MATRIX_Z",
    "pppppp": "ms_look_at", "ppppppp": "ms_screen_matrix",
}.items() for n in names.split()})
CASES.update({
    "MS_TRANSFORM": ("ppp", "ms_load_matrix(a1); VU0_LQC2(8, 0, a2); MS_TRANSFORM(12, 8); VU0_SQC2(12, 0, a0);"),
    "ms_normalize": ("pp", "VU0_LQC2(4, 0, a1); ms_normalize(); VU0_SQC2(4, 0, a0);"),
    "ms_load_direction": ("pppf", "ms_load_direction(a1, a2, a3); ms_normalize(); ms_store_scaled(a0);"),
    "ms_length_xyz": ("Fpp", "MS_LOAD_DELTA_XYZ(a1, a2); a0 = ms_length_xyz();"),
    "ms_length_xz": ("Fpp", "MS_LOAD_DELTA_XZ(a1, a2); a0 = ms_length_xz();"),
    "ms_load_translation": ("ppp", "ms_load_matrix(a1); ms_load_translation(a2); MS_TRANSFORM(11, 11); ms_store_translation(a0);"),
    "ms_polar_to_vector": ("pppfp", "ms_polar_to_vector(a1, a2, a3); VU0_SQC2(7, 16, a0); ms_add_origin(a4); VU0_SQC2(7, 0, a0);"),
    "ms_store_vector_lengths": ("pppp", "VU0_LQC2(6, 0, a2); ms_sub_origin(a3); ms_store_vector_lengths(a0, a1);"),
    "ms_scale": ("ppp", "ms_scale_load(a0, a1); ms_scale_sub_center(a2); ms_scale_store(a0);"),
    "MMI_ASM_SQ_IN2": ("pp", "MMI_ASM_LQ_IN2(8, 0, 1, a0, a1); MMI_ASM_SQ_IN2(8, 0, 0, a0, a1);"),
    "tk_segment": ("ppppp", "tk_segment_begin(a0, a1, a2, a3); tk_segment_parameter(a4);"),
    "tk_segment_measure": ("pppp", "VU0_LQC2(4, 0, a0); VU0_LQC2(5, 0, a1); VU0_LQC2(6, 0, a2); tk_segment_measure(); VU0_SQC2(9, 0, a3);"),
    "atel_snd segment": ("ppppp", "atel_snd_load_camera(a0); atel_snd_transform_start(a1); atel_snd_transform_end(a1, a2); atel_snd_blend(a3, a1); "
                         "atel_snd_distance_xz(); atel_snd_store_distance(a4);"),
    "atel_snd point": ("pppp", "atel_snd_load_camera(a0); atel_snd_transform_start(a1); atel_snd_end_is_start(); atel_snd_blend(a2, a1); "
                       "atel_snd_distance_xyz(); atel_snd_store_distance(a3);"),
    "OPF_POS_FROM_PARAM": ("p", "T_SEL(int r; OPF_POS_FROM_PARAM(r, a0, a0), ScriptSub s; u8 *r; __builtin_memcpy(&s.params[1], a0 + 0x10, 16); "
                           "OPF_POS_FROM_PARAM(r, &s, a0); __builtin_memcpy(r + 0x60, s.pos, 16));"),
    "OPF_GET_Z": ("Xpp", "u_long128 q; MMI_LQV(q, 0, a2); OPF_STORE_XY(a1, 16, q); OPF_GET_Z(a0, q);"),
    "OPF_GET_Z_APART": ("Xp", "u_long128 q; MMI_LQV(q, 0, a1); OPF_GET_Z_APART(a0, q);"),
    "OP_LIGHT_COLOR": ("XXp", "OP_LIGHT_COLOR_RGBA(a0, a2); OP_LIGHT_COLOR_RGB(a1, a2);"),
})

# The C stages of the ribbon on the EE data of the asm: vertices and strip state hold pointers, so their layout differs
KE_RIBBON = """static void t_ke_ribbon(u8 *state, u8 *end, KeQw *tags, u8 *points, u8 *packet, u8 *end_packet, float age) {
    KeThBP bp; KeStrip s; KeThVtx v[8]; int i, first = ((T_U(state, 4) & 0xFFFF) - 0x60) / 0x30 + 2;
    for (i = 0; i < 8; i++) { __builtin_memcpy(v[i].pos, points + i * 0x30, 16); v[i].thinning = T_F(points, i * 0x30 + 0x1C); }
    bp.age = age; KE_STRIP_AGE_COLORS(&bp); KE_STRIP_LOAD_FIRST(&v[0]); KE_STRIP_LOAD_SECOND(&v[1]);
    s.pkt = (KeQw *)packet; s.cur = (u8 *)&v[first]; s.left = T_U(state, 0x1C);
    s.stride = (s32)T_U(state, 0x14) < 0 ? -(int)sizeof(KeThVtx) : sizeof(KeThVtx);
    KE_STRIP_START(&s, tags); KE_STRIP_BODY(&s, tags);
    T_U(state, 0) += (u8 *)s.pkt - packet; T_U(state, 4) += ((KeThVtx *)s.cur - &v[first]) * 0x30;
    T_U(state, 0x1C) = s.left; T_U(state, 0x38) = s.clip;
    s.pkt = (KeQw *)end_packet; s.clip = T_U(end, 0x38); KE_STRIP_END(&s, tags);
}"""

# the members of a ModelRenderScratch that the drawers use, from their EE offsets to those of the compiler here, and back
MD_SCRATCH = """
static u8 t_md_ee[0x400];
#define T_MD_BEGIN(p) t_md_begin(p)
#define T_MD_END(p) t_md_end(p)
static void t_md_begin(u8 *p) {
    ModelRenderScratch *s = (ModelRenderScratch *)p;
    __builtin_memcpy(t_md_ee, p, 0x400);
    __builtin_memset(p, 0, 0x400);
    s->triangles = T_U(t_md_ee, 0x1E0);
    s->quads = T_U(t_md_ee, 0x1E4);
    __builtin_memcpy(&s->primitiveTag, t_md_ee + 0x1F0, 16);
    s->state.request.flags = T_U(t_md_ee, 0x300);
    __builtin_memcpy(&s->state.shading.color, t_md_ee + 0x350, 48);
}
static void t_md_end(u8 *p) {
    ModelRenderScratch s = *(ModelRenderScratch *)p;
    __builtin_memcpy(p, t_md_ee, 0x400);
    T_U(p, 0x1E0) = s.triangles;
    T_U(p, 0x1E4) = s.quads;
    *(u16 *)(p + 0x2C0) = s.packetBytes;
    *(u16 *)(p + 0x2C2) = s.packetQwords;
}
"""
OVL_ARC = """
/* the triangle loops of the p1 model drawers, with the scratchpad block in its 32-bit layout at b */
static void p1_test_draw(u8 *b, u8 *records, u8 *vertices, u8 *lights, u8 *table, u8 *index, u8 *pieces, u8 *clip, int count, int shift, int form)
{
    static union { ModelRenderScratch s; u8 bytes[0x1800]; u_long128 align; } area;
    P1MdPieces list;

    __builtin_memcpy(area.bytes + 0x800, b + 0x800, 0x1000);
    __builtin_memcpy(&area.s.adTag, b + 0x2E0, 16);
    __builtin_memcpy(&area.s.primitiveTag, b + 0x1F0, 16);
    __builtin_memcpy(&area.s.state.shading.color, b + 0x350, 48);
    area.s.state.request.flags = T_U(b, 0x300);
    area.s.triangles = T_U(b, 0x1E0);
    vu0_regs.vf[27] = vu0m_load(clip + 0x30), vu0_regs.vf[28] = vu0m_load(clip + 0x40), vu0_regs.vf[29] = vu0m_load(clip + 0x50);
    list.index = (const s16 *)index, list.face = (s32 *)(b + 0x424), list.pieces = pieces;
    p1MdDrawTriangles(records, count, vertices, shift, lights, &area, table, form & 256 ? &list : 0, form & 255);
    __builtin_memcpy(b + 0x800, area.bytes + 0x800, 0x1000);
    T_U(b, 0x1E0) = area.s.triangles;
}
static void p1_test_transform(u8 *req, u8 *b, u8 *matrix, u8 *local, u8 *points, u8 *omd, u8 *out, u8 *weights)
{
    OpMdDrawReq r;

    r.matrix = matrix, r.localMatrix = local, r.geometry.points = (void *)points;
    p1MdTransformFaded((P1MdOmd *)omd, &r, out, (Vu0Vec *)weights, (u16 *)(b + 0x430), T_F(b, 0x414), T_F(b, 0x418), T_F(b, 0x424), T_F(b, 0x428), 0);
    T_U(req, 0x44) = T_U(req, 0x20);
}
#define T_NONE ((void)0)
/* the character triangle with the members of the 32-bit structs; the packets go to p */
static void chr_test(u8 *b, u8 *c, u8 *tbl, u8 *projection, u8 *local, u8 *tri, u8 *normals, u8 *p)
{
    static ChrSpr spr;
    ChrDrawCtx ctx;

    __builtin_memcpy(&spr, b, 0x100);
    __builtin_memcpy(&spr.fog_tex0, b + 0x110, 16);
    __builtin_memcpy(spr.vu0_state, b + 0x120, sizeof(spr.vu0_state));
    __builtin_memcpy(&ctx.fogFullY, c + 0x50, 8);
    ctx.zbuf = *(u64 *)(c + 0x58);
    ctx.light_colors = p + 0x200, ctx.light_directions = p + 0x280;
    spr.cur = p;
    CHR_VU0_INIT_STATE(&spr, &ctx, tbl, projection, c + 0x60, p + 0x2C0, ctx);
    CHR_VU0_MUL_MTX(&spr, local);
    CHR_VU0_DRAW_TRI(&spr, (ChrTri *)tri, normals);
    __builtin_memcpy(b + 0x120, spr.vu0_state, sizeof(spr.vu0_state));
    T_U(b, 0x10C) += spr.cur - p;
}
/* OVL_PUT_ARC with the members of the 32-bit structs; the packet at buf->cur is p */
static void ovl_test_arc(u8 *b, u8 *a, u8 *p, const float *sine)
{
    static struct { struct { u8 *p; } cur, last; s32 alpha, alpha_step, angle_step, segments; Vu0Vec point_tag, strip_tag; } buf;
    static struct { float vector[4]; s16 phase; u32 color; } arc;
    int count = 0;

    buf.cur.p = p;
    buf.alpha = T_U(b, 0x1000), buf.alpha_step = T_U(b, 0x1004), buf.angle_step = T_U(b, 0x1010), buf.segments = T_U(b, 0x1014);
    buf.point_tag = vu0m_load(b + 0x1100), buf.strip_tag = vu0m_load(b + 0x1110);
    __builtin_memcpy(arc.vector, a, 16), arc.phase = T_H(a, 16), arc.color = T_U(a, 24);
    OVL_PUT_ARC(&arc, &buf, sine, count);
    T_U(b, 0x1000) = buf.alpha;
    T_U(b, 0x1048) = T_U(b, 0x1044);
    T_U(b, 0x1044) += buf.cur.p - p;
}"""

# (pointer argument, offset) of lanes that the asm fills from left-over or scratch registers and nobody reads
IGNORE = {**{n: {(0, o) for o in (0x2C0, 0x434, *(b + 0x30 * i + 0xC for b in (0x820, 0x1020) for i in range(24)))} for n in ("p1 reflection", "p1 reflection unlit", "p1 fade", "p1 fade fog", "p1 pieces", "p1 pieces fog")},
          # the GS does not read the fourth word of packed texture coordinates
          **{"OP_MD_DRAW_DIRECT_" + n: {(1, b + 0x30 * i + 0xC) for b in (0x820, 0x1020) for i in range(32)}
             for n in ("TRI_TEX", "QUAD_TEX", "TRI_TEX_22")},
          "tail": {(1, 12)}, "bump": {(1, 0x110), (1, 0x11C)}, "KE_LENGTH_XYZ_TO": {(0, 4), (0, 8), (0, 12)},
          "OPU_LOAD_TEX0": {(0, 8), (0, 12)}, "OPU_LENGTH_XYZ": {(0, 0x14), (0, 0x18), (0, 0x1C)},
          **{"yi rgb to hs" + c: {(p, o) for p in (1, 2, 3) for o in (4, 8, 12)} for c in "vl"}}


def put(buf, off, fmt, *v):
    struct.pack_into("<" + fmt, buf, off, *v)


def fix_projection(m):
    put(m, 0, "16f", 900, 0, 0, 0, 0, 900, 0, 0, 2048, 2048, 1, 1, 0, 0, 500, 0)


def fix_projection_wide(m, off):
    put(m, off, "16f", 900, 0, 0, 0, 0, 900, 0, 0, 2048, 2048, 1, 1, 2048 * 80, 2048 * 80, 100, 80)


def fix_view(m):
    put(m, 0, "16f", .8, .1, .2, 0, -.1, .9, .1, 0, -.2, 0, .9, 0, 5, -7, 300, 1)


def fixup(name, mem, rng):
    """Data for the helpers that only make sense with integers and matrices in the right places."""
    ints = lambda n, k: [rng.randint(-k, k) for _ in range(n)]
    if name.startswith("OP_MD_DRAW_DIRECT_"):
        size, first, corners, regs = MD_RECORDS[name[len("OP_MD_DRAW_DIRECT_"):]]
        prim, spr, vtx, bounds = mem[:4]
        prim[:] = bytes(rng.randrange(256) for _ in range(len(prim)))
        for i in range(61):
            put(prim, i * size + first, "%dH" % corners, *[rng.randrange(64) for _ in range(corners)])
        for i in range(64):                             # some outside of the view, as in the game
            put(vtx, i * 16, "4f", rng.uniform(1700, 2400), rng.uniform(1800, 2300), rng.uniform(100, 60000), rng.uniform(.001, 2))
        put(bounds, 0, "12f", 2048, 2048, 30000, 25000, 0, 0, 0, 150, 0, 0, 0, 250)
        put(spr, 0x1E0, "2i", *ints(2, 1000))
        put(spr, 0x1F0, "2IQ", 0x8000, regs << 28 | 0x303E4000, rng.randrange(1 << 64))
        put(spr, 0x300, "i", rng.choice([0, 0x10, 0x31, 0x2F]))
        put(spr, 0x350, "4f4i4f", *[rng.uniform(0, 1.5) for _ in range(4)], *ints(4, 5000), *[rng.uniform(-60, 90) for _ in range(4)])
        return
    if name in ("ovl faded triangle", "ovl orbit point", "ovl arc", "ovl fade by height", "OVL_SPLIT_TRIANGLE_6"):
        fix_projection(mem[-1 if name == "OVL_SPLIT_TRIANGLE_6" else 2])
        if name == "OVL_SPLIT_TRIANGLE_6":
            return
        put(mem[0], 0x1044, "I", BASE * 4)
        if name == "ovl orbit point":
            put(mem[1], 0x1C, "h", rng.randint(-9000, 9000))
        elif name == "ovl arc":
            put(mem[1], 16, "h", rng.randint(-9000, 9000))
            put(mem[0], 0x1000, "2i", rng.randint(0, 128), rng.randint(-40, 0))
            put(mem[0], 0x1010, "2i", rng.randint(-300, 300), rng.choice((0, 1, 2, 5)))
        elif name == "ovl fade by height":
            fix_view(mem[2])
            put(mem[0], 0x400, "2I", BASE * 4, BASE * 4)
            put(mem[0], 0x394, "I", BASE)
            put(mem[0], 0x414, "f", rng.uniform(-20, 20)), put(mem[0], 0x420, "f", rng.uniform(-.1, .1))
            put(mem[1], 0x2C, "I", BASE * 3), put(mem[1], 0x38, "I", BASE * 5)
            put(mem[5], 0x12, "h", rng.choice((0, 1, 7)))
        return
    if name == "OVL_SCALE_FTOI0_REVERSED3":     # the pointers T_POINTERS3 gives the C version
        put(mem[3], 8, "3I", BASE * 5, BASE * 6, BASE * 7)
        return
    if name == "OVL_SCALE_FTOI0_PTR":
        put(mem[1], 8, "3I", BASE * 3, BASE * 4, BASE * 5)
        return
    if name == "p1 transform":
        req, spr, matrix, local, points, omd, out, weights = mem
        fix_projection(matrix), fix_view(local)
        put(req, 0x20, "I", BASE * 3), put(req, 0x2C, "I", BASE * 4), put(req, 0x38, "I", BASE * 5)
        put(spr, 0x394, "I", BASE * 7), put(spr, 0x400, "I", BASE * 8)
        put(spr, 0x414, "2f", rng.uniform(-30, 30), rng.uniform(280, 320)), put(spr, 0x424, "2f", .05, .05)
        put(omd, 0x12, "h", rng.choice((0, 1, 9)))
        for i in range(9):
            put(points, 16 * i + 8, "f", rng.uniform(-20, 90))
        return
    if name.startswith("p1 "):
        spr, records, vertices, lights, table, pieces, index, clip = mem
        put(spr, 0x1E0, "i", 0), put(spr, 0x1F0, "2Q", 0x903DC00000008001, 0x412412412), put(spr, 0x300, "I", rng.choice((0, 0x10)))
        put(spr, 0x2E0, "4f", *[rng.uniform(0, 255) for _ in range(4)])
        put(spr, 0x350, "4f4i4f", *[rng.uniform(0, 1) for _ in range(4)], 100, -200, 0, 0, *[rng.uniform(0, 90) for _ in range(4)])
        put(spr, 0x400, "I", BASE * 5), put(spr, 0x420, "Ii", BASE * 7, rng.randrange(3)), put(spr, 0x430, "I", BASE * 6)
        for i in range(16):
            put(vertices, 32 * i, "8f", *[rng.uniform(1700, 2400), rng.uniform(1700, 2400), rng.uniform(100, 900), rng.uniform(.001, .01)] * 2)
            put(lights, 16 * i, "4f", *[rng.uniform(0, 1.5) for _ in range(4)])
            put(table, 16 * i, "4i" if "reflection" in name else "4f", *[rng.randint(-4096, 4096) if "reflection" in name else rng.uniform(0, 1.3) for _ in range(4)])
        for i in range(64):
            put(records, 28 * i, "4H3I4H", *[rng.randrange(16) for _ in range(4)], *[rng.randrange(1 << 32) for _ in range(3)], *[rng.randrange(16) for _ in range(4)])
        for i in range(80):
            put(index, 2 * i, "h", rng.choice((-1, -1, -2, 0, 3)))
        put(clip, 0x30, "12f", 2048, 2048, 500, 600, 0, 0, 0, 200, 0, 0, 0, 340)
        return
    if name == "chr triangle":
        spr, ctx, _, projection, local, tri, normals, out = mem
        fix_projection(projection), fix_view(local)
        for i, (x, y) in enumerate(((-60, -40), (0, 60), (60, -40)) if rng.random() < .8 else ((60, -40), (0, 60), (-60, -40))):
            put(spr, 0x60 + 16 * i, "4f", x, y + rng.uniform(-20, 20), rng.uniform(-9, 9), 0)
            put(spr, 0xD0 + 16 * i, "4i", *[rng.randint(0, 4096) for _ in range(4)])
        put(spr, 0x10C, "I", BASE * 8)
        put(ctx, 0x10, "2I", BASE * 8 + 0x200, BASE * 8 + 0x280), put(ctx, 0x30, "I", BASE * 8 + 0x2C0)
        end = rng.choice((-900, -30, 30, 900))
        put(ctx, 0x50, "2f", end + rng.uniform(5, 90), end)
        put(ctx, 0x60, "4f", 1, 1.5, 1, 1)
        put(tri, 0x14, "3H", *[rng.randrange(8) for _ in range(3)])
        for i in range(32):
            put(normals, 4 * i, "f", rng.uniform(-1, 1))
        for i in range(48):
            put(out, 0x200 + 4 * i, "f", rng.uniform(-.2, .8))
        put(out, 0x2C0, "4f", 1, .8, .6, .9)
        return
    if name == "ovl transform mesh":
        put(mem[3], 0x12, "h", rng.choice((0, 1, 7)))
        return
    if name in ("OVL_FAN_SETUP", "OVL_FAN_PROJECT"):
        p, projection, view = mem[:3]
        fix_projection(projection)
        put(p, 0, "4f", rng.uniform(-900, 900), rng.uniform(-900, 900), rng.uniform(-100, 900), 1)
        put(p, 16, "4f", *[rng.uniform(0, 255) for _ in range(4)])
        put(p, 72, "6f", 512, 256, 1791.5, 1839.5, 90, 90)
        put(view, 0, "8f", *[rng.uniform(1, 4) for _ in range(8)])
        return
    if name == "ovl trace triangle":
        a, b, c, trace = mem[:4]
        for v, xy in ((a, (-40, -40)), (b, (40, -40)), (c, (0, 50))):
            put(v, 0, "4f", *xy, rng.uniform(-5, 5), 1)
        put(trace, 0x40, "8f", 1, 2, 90, 0, rng.uniform(-30, 30), rng.uniform(-30, 30), 40, 1)
        put(trace, 208, "fi3xb", rng.uniform(-1, 1), 0, rng.randrange(2))
        return
    if name == "mdc break":
        packet, bounds = BASE * 5, mem[3]
        fix_projection_wide(mem[1], 0x40)
        put(mem[1], 0x244, "I", packet)
        for i in range(3):
            put(mem[0], i * 16, "4f", *[rng.uniform(-90, 90) for _ in range(4)])
        put(mem[0], 0x5C - 4, "I", rng.randrange(1 << 32) if rng.random() < .8 else 0x123456)
        put(bounds, 0x30, "12f", 2048, 2048, 1, 40, 0, 0, 0, 256, 0, 0, 0, 1000)
        return
    if name == "ke ribbon":
        state, end, _, points, _, _, cam, cfg = mem
        fix_projection(cam)
        n = rng.randint(0, 2)
        back = rng.random() < .5
        put(state, 0, "2I", BASE * 5, BASE * 4 + (0x60 + (0x30 * n if back else 0)))
        put(state, 0x14, "i", -0x30 if back else 0x30)
        put(state, 0x1C, "i", n)
        put(end, 0, "I", BASE * 6)
        put(end, 0x38, "I", rng.choice((0, 0, 0xC)))
        wide = 3000 if rng.random() < .4 else 150
        for i in range(5):
            put(points, i * 0x30, "4f", rng.uniform(-wide, wide), rng.uniform(-wide, wide), rng.uniform(100, 900), 1)
            put(points, i * 0x30 + 0x1C, "f", rng.uniform(0, 1))
        put(cfg, 0, "8B4xf", *[rng.randrange(256) for _ in range(8)], rng.uniform(5, 40))
        put(cfg, 0x10, "8b4xf", *[rng.randint(-128, 127) for _ in range(8)], rng.uniform(-20, 20))
        put(cfg, 0x30, "f4xf", rng.uniform(.2, .8), rng.uniform(0, .9))
        put(cfg, 0x80, "2f", rng.uniform(100, 900), rng.uniform(100, 900))
        put(cfg, 0x90, "4f", *[rng.uniform(-.2, 1.3) for _ in range(4)])
        put(cfg, 0xD0, "f", rng.randint(0, 2))
        return
    if name == "ke haze":
        fix_projection(mem[2])
        arg = mem[3]
        put(arg, 0, "4f", rng.uniform(-900, 900), rng.uniform(-900, 900), rng.uniform(200, 900), 1)
        put(arg, 0x10, "4f", *[rng.uniform(0, 255) for _ in range(4)])
        put(arg, 0x3C, "I", rng.randrange(4))
        put(mem[0], 0x80, "4i", *[rng.randint(-30000, 30000) for _ in range(4)])
        return
    if name in ("KE_PACK_LOAD_SUM", "KE_PACK_LOAD"):
        put(mem[1], 0, "4f", rng.uniform(-900, 5000), rng.uniform(-900, 5000), 900, rng.uniform(-2, 90))
    if name == "KE_PERSPECTIVE":
        fix_projection(mem[1])
    if name == "OP_LIGHT_COLOR":
        put(mem[0], 0, "4f", *[rng.uniform(-.2, 1.3) for _ in range(4)])
    if name == "OPU_COLOR_WORDS":
        put(mem[0], 0, "4i", *[rng.randint(-100, 500) for _ in range(4)])
    if name.startswith("gradient"):
        put(mem[-1], 32, "12i", *ints(12, 500))
    elif name == "bump":
        fix_projection(mem[3]), fix_view(mem[2])
        # projection includes the view translation: put it in the z row's place
        put(mem[3], 48, "4f", 2048 * 300, 2048 * 300, 500, 300)
        put(mem[1], 0xB0, "12i", *ints(12, 90))
        put(mem[1], 0x120, "12i", *ints(12, 4096))
        put(mem[1], 0x150, "4f", *[rng.uniform(-1, 1) for _ in range(4)])
        put(mem[1], 0x160, "12i", *ints(12, 4096))
    elif name.startswith("refract"):
        fix_projection(mem[3]), fix_view(mem[1])
        put(mem[0], 0x60, "12i", *ints(12, 90))
        put(mem[0], 0xC0, "4i", *ints(4, 4000))
    elif name in ("OPP_PACK_COLOR", "OPP_CLAMP_ALPHA"):
        put(mem[0], 0x30, "8f", *[rng.uniform(-200, 500) for _ in range(8)])
    elif name == "VU0_ABM_ON_SCREEN":
        put(mem[0], 0, "2f", rng.uniform(1600, 2500), rng.uniform(1700, 2400))
    elif name == "OPP_PARALLEL_LIGHT" and mem[0][:16] == bytes(16):
        put(mem[1], 0x4C, "f", 0)
    elif name.startswith("yi "):
        scale = 16 if "hs" in name else 1
        for i in range(4):
            put(mem[0], 16 * i, "4i", *[rng.randrange(256) * scale for _ in range(3)], 0)
        if "hs" not in name:
            put(mem[1], 0, "12f", *[rng.uniform(-1, 1) for _ in range(12)])
            if len(mem) > 3:
                put(mem[2], 0, "12f", *[rng.uniform(-1, 1) for _ in range(12)])
            put(mem[min(3, len(mem) - 1)], 0, "4f", rng.uniform(0, 3), 255, 128, 0)
    elif name.startswith("libvu0_clip"):
        for m in mem:
            put(m, 0, "4f", *[rng.choice([0, 4096, rng.uniform(-50, 5000)] + [rng.uniform(1, 4000)] * 12) for _ in range(4)])
    elif name == "libvu0_all_outside":
        put(mem[0], 0, "4f", -1, -1, 0, .5), put(mem[1], 0, "4f", 1, 1, 0, 3)
        put(mem[2], 0, "16f", 1, .1, 0, 0, -.1, 1, 0, 0, 0, 0, 1, 0, .1, 0, 0, 1)
        put(mem[3], 0, "12f", *[rng.uniform(-3, 3) if i % 4 < 3 else rng.uniform(0, 3.5) for i in range(12)])


# ---- the interpreter: a 128-bit register is a list of four u32, None where the value is unknown ----
U32 = 0xFFFFFFFF
f2b = lambda f: struct.unpack("<I", struct.pack("<f", f))[0]
b2f = lambda b: struct.unpack("<f", struct.pack("<I", b))[0]
s32 = lambda b: b - (1 << 32) if b >> 31 else b
FMAX = b2f(0x7F7FFFFF)


def fround(x):
    if abs(x) > FMAX or x != x:
        return f2b(math.copysign(FMAX, x))
    return f2b(x)


def lift(fn):
    return lambda *a: None if None in a else fn(*a)


add, sub, mul = (lift(lambda a, b, op=op: fround(op(b2f(a), b2f(b)))) for op in
                 (lambda a, b: a + b, lambda a, b: a - b, lambda a, b: a * b))
vmax, vmin = (lift(lambda a, b, op=op: f2b(op(b2f(a), b2f(b)))) for op in (max, min))
sqrt = lift(lambda a: fround(math.sqrt(abs(b2f(a)))))


@lift
def div(a, b):
    a, b = b2f(a), b2f(b)
    return fround(a / b) if b else f2b(math.copysign(FMAX, math.copysign(1, a) * math.copysign(1, b)))


def split(regs, n):
    """lanes as n-bit pieces"""
    return [None if r is None else r >> s & (1 << n) - 1 for r in regs for s in range(0, 32, n)]


def join(parts, n):
    k = 32 // n
    return [None if None in parts[i:i + k] else sum(p << n * j for j, p in enumerate(parts[i:i + k])) for i in range(0, len(parts), k)]


class Stop(Exception):
    pass


# contents of VU0 data memory before each case, as floats; 256 quadwords
VU0_MEM = [i * 1.25 - 20 for i in range(1024)]


class Machine:
    def __init__(self, mem):
        self.mem = mem                       # bytearrays, argument i at BASE * (i + 1)
        self.unknown = [set() for _ in mem]  # byte offsets that were stored from unknown lanes
        self.vf = [[None] * 4 for _ in range(32)]
        self.vf[0] = [0, 0, 0, f2b(1.0)]
        self.acc, self.gpr = [None] * 4, {0: [0] * 4}
        self.q = self.i = None
        self.status = self.mac = self.clip = 0
        self.r = 0
        self.steps = 0
        self.vi = {1: None}                 # integer registers
        self.vumem = [[f2b(f) for f in VU0_MEM[i:i + 4]] for i in range(0, 1024, 4)]
        self.time, self.history = 0, [(-9, 0)]  # coprocessor instructions so far, and (time, MAC flags) of those that set flags

    def seen_flags(self, delay):
        """MAC flags of the last instruction that is at least `delay` steps back: the flags come out of a pipeline. The original
        code waits one step longer for the status flags than for the MAC flags."""
        return [mac for time, mac in self.history if time <= self.time - delay][-1]

    def at(self, addr, size):
        if 0x10000000 <= addr < 0x10010000:     # DMA registers: the channel is always idle
            self.mem.append(bytearray(16)), self.unknown.append(set())
            return len(self.mem) - 1, 0
        n, off = divmod(addr, BASE)
        assert 0 < n <= len(self.mem) and off + size <= len(self.mem[n - 1]), hex(addr)
        return n - 1, off

    def load(self, addr, n):
        i, off = self.at(addr, n * 4)
        return [None if any(o in self.unknown[i] for o in range(o4, o4 + 4)) else struct.unpack_from("<I", self.mem[i], o4)[0]
                for o4 in range(off, off + n * 4, 4)]

    def store(self, addr, lanes):
        self.store_bytes(addr, split(lanes, 8))

    def store_bytes(self, addr, data):
        i, off = self.at(addr, len(data))
        for o, b in enumerate(data, off):
            if b is None:
                self.unknown[i].add(o)
            else:
                self.mem[i][o] = b
                self.unknown[i].discard(o)

    def run(self, text, ops):
        """ops: list of register lists (inputs and outputs alike), changed in place"""
        text = re.sub(r"\.rept 5\n(.*?)\.endr", r"\1", text, flags=re.S)
        lines = [l.split("#")[0].strip() for l in re.split(r"\n|;", text)]
        lines = [l for l in lines if l and not re.match(r"\.p2align|\.set (no)?at", l)]
        labels = {}
        code = []
        noreorder, delay_slot = False, []
        for l in lines:
            if re.fullmatch(r"\w+:", l):
                labels.setdefault(l[:-1], []).append(len(code))
            elif l.startswith(".set"):
                noreorder = l.split()[1] == "noreorder" or noreorder and l.split()[1] != "reorder"
            else:
                code.append(l)
                delay_slot.append(noreorder)
        pc, jump = 0, None
        while pc < len(code):
            target = self.step(code[pc], ops)
            self.steps += 1
            pc += 1
            if jump is not None:
                pc, jump = jump, None
            elif target == "skip":                  # a branch likely that is not taken drops its delay slot
                pc += 1
            elif target:
                places = labels[target[:-1]]
                jump = min(p for p in places if p >= pc) if target[-1] == "f" else max(p for p in places if p < pc)
                if not delay_slot[pc - 1]:      # the assembler fills the delay slot with a nop
                    pc, jump = jump, None

    @staticmethod
    def wide(op, x, y):
        """Whether `and` or `or` of registers with the upper halves x and y needs 64 bits: the lanes of `or` cover two known halves."""
        return (x is None) != (y is None) or op == "and" and x is not None

    def step(self, line, ops):
        op, _, rest = line.partition(" ")
        args = [a.strip() for a in rest.split(",")] if rest.strip() else []
        self.time += op[0] == "v" or "c2" in op
        if op[0] == "v":
            return self.vu(op, args)
        if op == ".word":
            word = int(args[0], 16)
            if word >> 26 == 0x12 and word & 0x7FF == 0x1FF:    # vclipw with less than xyz in its encoding
                return self.vu("vclipw.xyz", ["$vf%d" % (word >> 11 & 31), "$vf%dw" % (word >> 16 & 31)])
            assert word & ~(31 << 16) == 0x4A0003BD, line   # vsqrt Q, $vfNx
            self.q = sqrt(self.vf[word >> 16 & 31][0])
            return None

        def reg(a):
            if a[0] == "%":
                return ops[int(a[1:])]
            return self.gpr.setdefault(a[1:] if a[1] == "f" else int(a[1:]), [None] * 4)

        def put_reg(a, v):
            if a != "$0":
                reg(a)[:] = v

        def addr(a):
            if re.fullmatch(r"%\d+", a):        # an "m" operand: asm() passes its address
                return s32(ops[int(a[1:])][0])
            off, base = re.fullmatch(r"(.*)\((.*)\)", a).groups()
            off = eval(re.sub(r"%(\d+)", lambda m: str(ops[int(m[1])][0]), off) or "0")
            return s32(reg(base)[0]) + s32(off & U32)
        word = lambda v: [v & U32, None, None, None]
        val = lambda a: reg(a)[0]
        op = op.replace(".ni", "")
        if op == "lqc2":
            self.vf[int(args[0][3:])] = self.load(addr(args[1]), 4)
        elif op == "sqc2":
            self.store(addr(args[1]) & ~15, self.vf[int(args[0][3:])])
        elif op == "qmtc2":
            self.vf[int(args[1][3:])] = list(reg(args[0]))
        elif op == "qmfc2":
            put_reg(args[0], self.vf[int(args[1][3:])])
        elif op == "ctc2":
            if args[1] == "$vi21":
                self.i = val(args[0])
            elif args[1] in ("$vi1", "$vi5"):
                self.vi[int(args[1][3:])] = val(args[0]) & 0xFFFF
            else:
                assert args == ["$0", "$vi16"], line
                self.status = 0
        elif op == "cfc2":
            put_reg(args[0], word({
                "$vi1": self.vi[1], "$vi18": self.clip, "$vi22": self.q, "$vi17": self.seen_flags(5) if args[1] == "$vi17" else 0,
                "$vi16": self.status | bool(self.seen_flags(6) & 0xF) | bool(self.seen_flags(6) & 0xF0) << 1}[args[1]]))
        elif op in ("mfc1", "move"):
            put_reg(args[0], reg(args[1]))
        elif op == "mtc1":
            put_reg(args[1], reg(args[0]))
        elif op == "lui":
            v = int(args[1], 0) << 16
            put_reg(args[0], [v & U32, U32 * (v >> 31), None, None])
        elif op == "lq":
            put_reg(args[0], self.load(addr(args[1]), 4))
        elif op == "ld":
            put_reg(args[0], self.load(addr(args[1]), 2) + [None] * 2)
        elif op == "lw":
            put_reg(args[0], word(self.load(addr(args[1]), 1)[0]))
        elif op == "lh":
            i, off = self.at(addr(args[1]), 2)
            put_reg(args[0], word(struct.unpack_from("<h", self.mem[i], off)[0]))
        elif op in ("sq", "sd", "sw"):
            self.store(addr(args[1]) & (~15 if op == "sq" else ~0), reg(args[0])[:{"sq": 4, "sd": 2, "sw": 1}[op]])
        elif op in ("sh", "sb"):
            self.store_bytes(addr(args[1]), split(reg(args[0]), 8)[:1 + (op == "sh")])
        elif op in ("li", "dli"):
            n = int(args[1], 0)
            put_reg(args[0], [n & U32, n >> 32 & U32, None, None])
        elif op in ("addi", "addiu", "andi"):
            n = int(args[2], 0)
            x = val(args[1])
            put_reg(args[0], [None] * 4 if x is None else word(x & n if op == "andi" else x + n))
        elif op == "xor" or op in ("and", "or") and self.wide(op, reg(args[1])[1], reg(args[2])[1]):
            # 64 bits; an unknown upper half is the sign of the lower one
            x, y = ([v, (U32 if v >> 31 else 0) if hi is None else hi] for v, hi in (reg(r)[:2] for r in args[1:]))
            put_reg(args[0], [m ^ n if op == "xor" else m & n if op == "and" else m | n for m, n in zip(x, y)] + [None, None])
        elif op in ("add", "and"):
            a, b = val(args[1]), val(args[2])
            put_reg(args[0], word(a & b if op == "and" else a + b))
        elif op == "dsll":
            v, hi = reg(args[1])[:2]
            put_reg(args[0], [v << int(args[2]) & U32, ((U32 if v >> 31 else 0) if hi is None else hi) << int(args[2]) & U32
                              | v << int(args[2]) >> 32, None, None])
        elif op in ("beqz", "bnez"):
            return args[1] if (val(args[0]) == 0) == (op == "beqz") else None
        elif op == "bne":
            return args[2] if val(args[0]) != val(args[1]) else None
        elif op == "b":
            return args[0]
        elif op in ("pcpyld", "pcpyud"):
            a, b = reg(args[1]), reg(args[2])
            put_reg(args[0], b[:2] + a[:2] if op == "pcpyld" else a[2:] + b[2:])
        elif op == "j":
            return args[0]
        elif op == "por":
            put_reg(args[0], [lift(lambda x, y: x | y)(x, y) for x, y in zip(reg(args[1]), reg(args[2]))])
        elif op in ("nop", "mtsab"):
            assert op == "nop" or args == ["$0", "4"]
        elif op == "qfsrv":
            assert args[1] == args[2]
            put_reg(args[0], reg(args[1])[1:] + reg(args[1])[:1])
        elif op == "prot3w":
            a = reg(args[1])
            put_reg(args[0], [a[1], a[2], a[0], a[3]])
        elif op[:4] == "pext":
            n = {"b": 8, "h": 16, "w": 32}[op[5]]
            hi, lo = split(reg(args[1]), n), split(reg(args[2]), n)
            k = len(lo) // 2 if op[4] == "u" else 0
            put_reg(args[0], join([x for p in list(zip(lo, hi))[k:k + len(lo) // 2] for x in p], n))
        elif op in ("ppacb", "ppach"):
            n = 8 if op == "ppacb" else 16
            put_reg(args[0], join(split(reg(args[2]), n)[::2] + split(reg(args[1]), n)[::2], n))
        elif op == "pmulth":
            h = lambda a: [x if x is None else x - ((x & 0x8000) << 1) for x in split(reg(a), 16)[::2]]
            put_reg(args[0], [lift(lambda x, y: x * y & U32)(x, y) for x, y in zip(h(args[1]), h(args[2]))])
        elif op == "psrlw":
            put_reg(args[0], [lift(lambda x: x >> int(args[2]))(x) for x in reg(args[1])])
        elif op in ("paddw", "paddh"):
            n = 32 if op == "paddw" else 16
            put_reg(args[0], join([lift(lambda x, y: x + y & (1 << n) - 1)(x, y)
                                   for x, y in zip(split(reg(args[1]), n), split(reg(args[2]), n))], n))
        elif op in ("paddsw", "psubsw"):
            sat = lambda v: max(-1 << 31, min((1 << 31) - 1, v)) & U32
            g = -1 if op == "psubsw" else 1
            put_reg(args[0], [lift(lambda x, y: sat(s32(x) + g * s32(y)))(x, y) for x, y in zip(reg(args[1]), reg(args[2]))])
        else:
            return self.step_more(line, op, args, reg, put_reg, addr)
        return None

    def step_more(self, line, op, args, reg, put_reg, addr):
        """Instructions that only the helpers of op/opp, op/opu, abm and particle use"""
        val = lambda a: reg(a)[0]
        word = lambda v: [v & U32, None, None, None]
        long = lambda v: [v & U32, v >> 32 & U32, None, None]
        if op == "ori":
            put_reg(args[0], [val(args[1]) | int(args[2], 0), reg(args[1])[1], None, None])
        elif op == "dsrl":
            put_reg(args[0], word(val(args[1]) >> int(args[2])))    # of small positive numbers
        elif op == "psraw":
            put_reg(args[0], [lift(lambda x: s32(x) >> int(args[2], 0) & U32)(x) for x in reg(args[1])])
        elif op == "mtlo":
            self.lo = val(args[0])
        elif op == "maddu":
            self.lo = self.lo + val(args[1]) * val(args[2]) & U32
            put_reg(args[0], word(self.lo))
        elif op == "multu":
            self.lo = val(args[0]) * val(args[1]) & U32
        elif op == "mult":
            self.lo = val(args[1]) * val(args[2]) & U32
            put_reg(args[0], word(self.lo))
        elif op == "mflo":
            put_reg(args[0], word(self.lo))
        elif op in ("sll", "srl"):
            put_reg(args[0], word(val(args[1]) << int(args[2]) if op == "sll" else val(args[1]) >> int(args[2])))
        elif op == "lbu":
            i, off = self.at(addr(args[1]), 1)
            put_reg(args[0], word(self.mem[i][off]))
        elif op == "bnel":
            return args[2] if val(args[0]) != val(args[1]) else "skip"
        elif op == "psllw":
            put_reg(args[0], [lift(lambda x: x << int(args[2], 0) & U32)(x) for x in reg(args[1])])
        elif op == "ppacw":
            put_reg(args[0], reg(args[2])[::2] + reg(args[1])[::2])
        elif op == "lhu":
            put_reg(args[0], word(int.from_bytes(bytes(split(self.load(addr(args[1]) & ~3, 1), 8)), "little") >> 8 * (addr(args[1]) & 2) & 0xFFFF))
        elif op == "beq":
            return args[2] if val(args[0]) == val(args[1]) else None
        elif op == "bgez":
            return args[1] if s32(val(args[0])) >= 0 else None
        elif op in ("add.s", "mul.s"):
            put_reg(args[0], [(add if op == "add.s" else mul)(val(args[1]), val(args[2])), None, None, None])
        elif op in ("blez", "bgtz"):
            return args[1] if (s32(val(args[0])) > 0) == (op == "bgtz") else None
        elif op == "lb":
            i, off = self.at(addr(args[1]), 1)
            put_reg(args[0], word(struct.unpack_from("<b", self.mem[i], off)[0]))
        elif op == "dsll32":
            put_reg(args[0], long(val(args[1]) << 32 + int(args[2]))[:2] + reg(args[0])[2:])
        elif op == "dsra32":
            put_reg(args[0], long(s32(reg(args[1])[1]) >> int(args[2])))
        elif op == "dsrl32":
            v = reg(args[1])[1]
            put_reg(args[0], long((U32 if v is None else v) >> int(args[2])))    # upper half of -1
        elif op in ("lwu", "lwc1"):
            put_reg(args[0], word(self.load(addr(args[1]), 1)[0]))
        elif op == "swc1":
            self.store(addr(args[1]), reg(args[0])[:1])
        elif op == "sub.s":
            put_reg(args[0], [sub(val(args[1]), val(args[2])), None, None, None])
        elif op == "cvt.w.s":
            put_reg(args[0], word(int(b2f(val(args[1])))))
        elif op == "c.le.s":
            self.fcond = b2f(val(args[0])) <= b2f(val(args[1]))
        elif op in ("bc1f", "bc1t"):
            return args[0] if self.fcond == (op == "bc1t") else None
        elif op == "b":
            return args[0]
        elif op == "pexew":
            a = reg(args[1])
            put_reg(args[0], [a[2], a[1], a[0], a[3]])
        elif op == "dsra":
            put_reg(args[0], long(val(args[1]) >> int(args[2])))    # of a word loaded by lwu
        elif op == "daddu":
            put_reg(args[0], long(val(args[1]) + val(args[2])))
        elif op == "pcpyld":
            put_reg(args[0], reg(args[2])[:2] + reg(args[1])[:2])
        elif op in ("or", "pand"):
            put_reg(args[0], [lift(lambda x, y: x | y if op == "or" else x & y)(x, y) for x, y in zip(reg(args[1]), reg(args[2]))])
        elif op == "sltiu":
            put_reg(args[0], word(val(args[1]) < int(args[2], 0)))
        elif op == "paddb":
            put_reg(args[0], join([lift(lambda x, y: x + y & 255)(x, y) for x, y in zip(split(reg(args[1]), 8), split(reg(args[2]), 8))], 8))
        else:
            raise AssertionError("unknown instruction: " + line)
        return None

    def flags(self, lanes, res):
        self.mac = 0
        for k in lanes:
            if res[k] is None:
                continue
            f = b2f(res[k])
            self.mac |= (f == 0) << 3 - k | (f < 0) << 7 - k
        self.history.append((self.time, self.mac))
        self.status |= 0x40 * bool(self.mac & 0xF) | 0x80 * bool(self.mac & 0xF0)

    def vu(self, op, args):
        op, _, dest = op.partition(".")
        lanes = ["xyzw".index(c) for c in dest]
        if op in ("vnop", "vwaitq"):
            return

        def src(a):
            """a full register, or one lane of it four times"""
            if a in ("Q", "I"):
                return [self.q if a == "Q" else self.i] * 4
            n, lane = re.fullmatch(r"\$vf(\d+)([xyzw]*)", a).groups()
            r = self.vf[int(n)]
            return [r["xyzw".index(lane)]] * 4 if len(lane) == 1 else list(r)

        def write(a, res, flags=False):
            if flags:
                self.flags(lanes, res)
            dst = self.acc if a == "ACC" else self.vf[int(re.match(r"\$vf(\d+)", a)[1])]
            if dst is not self.vf[0]:
                for k in lanes:
                    dst[k] = res[k]
        if op == "vmfir":
            v = self.vi[int(args[1][3:])]
            write(args[0], [(v - ((v & 0x8000) << 1)) & U32] * 4)
        elif op in ("vdiv", "vsqrt"):
            self.q = div(src(args[1])[0], src(args[2])[0]) if op == "vdiv" else sqrt(src(args[1])[0])
        elif op == "vrsqrt":
            self.q = div(src(args[1])[0], sqrt(src(args[2])[0]))
        elif op == "vmove":
            write(args[0], src(args[1]))
        elif op == "vmr32":
            a = src(args[1])
            write(args[0], a[1:] + a[:1])
        elif op == "vmtir":
            self.vi[1] = src(args[1])[0] & 0xFFFF
        elif op in ("vlqi", "vsqi"):
            assert args[1] == "($vi1++)"
            cell = self.vumem[self.vi[1] & 0xFF]
            self.vi[1] = self.vi[1] + 1 & 0xFFFF
            if op == "vlqi":
                write(args[0], cell)
            else:
                cell[:] = src(args[0])
        elif op == "vabs":
            write(args[0], [lift(lambda x: x & 0x7FFFFFFF)(x) for x in src(args[1])])
        elif op.startswith("vftoi"):
            k = 1 << int(op[5:])
            sat = lambda v: max(-1 << 31, min((1 << 31) - 1, v)) & U32
            write(args[0], [lift(lambda x: sat(int(b2f(x) * k)) if 0 < (x >> 23 & 255) < 255 else sat((-1 if x >> 31 else 1) << 40) if x >> 23 & 255 else 0)(x) for x in src(args[1])])
        elif op.startswith("vitof"):
            write(args[0], [lift(lambda x: fround(s32(x) / (1 << int(op[5:]))))(x) for x in src(args[1])])
        elif op == "vopmula":
            a, b = src(args[1]), src(args[2])
            write("ACC", [mul(a[(k + 1) % 3], b[(k + 2) % 3]) for k in range(3)] + [None])
        elif op == "vopmsub":
            a, b = src(args[1]), src(args[2])
            write(args[0], [sub(self.acc[k], mul(a[(k + 1) % 3], b[(k + 2) % 3])) for k in range(3)] + [None], True)
        elif op == "vclipw":
            w = abs(b2f(src(args[1])[0]))
            new = 0
            for k in range(3):
                f = b2f(src(args[0])[k])
                new |= (f > w) << 2 * k | (f < -w) << 2 * k + 1
            self.clip = (self.clip << 6 | new) & 0xFFFFFF
        elif op == "vrxor":
            self.r = (self.r ^ src(args[1])[0]) & 0x7FFFFF
        elif op == "vrinit":
            self.r = src(args[1])[0] & 0x7FFFFF
        elif op == "vrnext":
            self.r = (self.r << 1 ^ (self.r >> 4 & 1) ^ (self.r >> 22 & 1)) & 0x7FFFFF
            write(args[0], [self.r | 0x3F800000] * 4)
        else:
            m = re.fullmatch(r"v(add|sub|mul|madd|msub|max|mini)(a?)([xyzwqi]?)", op)
            if m is None or op in ("vmaxa",):
                raise AssertionError("unknown instruction: v" + op)
            a, b = src(args[1]), src(args[2])
            if m[3] in ("x", "y", "z", "w") and len(args[2].split("vf")[-1].strip("0123456789")) != 1:
                b = [b["xyzw".index(m[3])]] * 4
            two = {"add": add, "sub": sub, "mul": mul, "max": vmax, "mini": vmin}
            if m[1] in two:
                res = [two[m[1]](x, y) for x, y in zip(a, b)]
            else:
                res = [(add if m[1] == "madd" else sub)(c, mul(x, y)) for c, x, y in zip(self.acc, a, b)]
            assert (args[0] == "ACC") == bool(m[2])
            if m[1] == "sub" and args[1] == args[2]:
                res = [0] * 4               # also from an unknown register
            write(args[0], res, m[1] not in ("max", "mini"))


# ---- C text ----
def closing(t, i):
    depth = 0
    while True:
        if t[i] == '"':
            i += 1
            while t[i] != '"':
                i += 2 if t[i] == "\\" else 1
        elif t[i] in "([{":
            depth += 1
        elif t[i] in ")]}":
            depth -= 1
            if not depth:
                return i
        i += 1


def split_top(t, sep):
    out, last, i = [], 0, 0
    while i < len(t):
        if t[i] == '"' or t[i] in "([{":
            if t[i] == '"':
                i += 1
                while t[i] != '"':
                    i += 2 if t[i] == "\\" else 1
            else:
                i = closing(t, i)
        elif t[i] == sep:
            out.append(t[last:i])
            last = i + 1
        i += 1
    return out + [t[last:]]


def bare(e):
    """An operand without its casts and parentheses"""
    e = e.strip()
    while True:
        new = re.sub(r"^\(\s*(?:const |unsigned )*(?:\w+)\s*\**\s*\)\s*(?=[\w(&])", "", e)
        if new[:1] == "(" and closing(new, 0) == len(new) - 1:
            new = new[1:-1].strip()
        if new == e:
            return e
        e = new


def jumps_out(text):
    """Whether a statement jumps forward to a label that it does not define: the block goes on in the next statement"""
    return any(not re.search(r"(?m)^\s*%s:" % m[1], text[m.end():]) for m in re.finditer(r"\b(\d+)f\b", text))


class Program:
    first = None        # template and operands of a statement that jumps into the next one
    """Runs the asm statements of a preprocessed function on a Machine. Only knows the C the helpers use."""
    def __init__(self, text):
        self.text = text
        self.funcs = {}
        for m in re.finditer(r"^(?:static inline )?[\w ]+?[ *](\w+)\(([^()]*)\)\s*\{", text, re.M):
            end = closing(text, m.end() - 1)
            params = [re.findall(r"\w+", p)[-1] for p in m[2].split(",") if p.strip() not in ("", "void")]
            self.funcs[m[1]] = params, text[m.end():end]

    def value(self, e, env):
        e = bare(e)
        if e in env:
            return env[e]
        m = re.fullmatch(r"&?\s*(\w+)\s*->\s*(\w+)", e)
        if m and m[1] in env:
            return env[m[1]][m[2]]
        m = re.search(r"\(\(KeBmpWork \*\)0\)->(\w+)\[(\d)\]", e)
        if m:
            return [{"pos": 0xB0, "col": 0xE0, "nrm": 0x160}[m[1]] + 16 * int(m[2]), 0, None, None]
        if re.search(r"\(\(ScriptSub \*\)0\)->pos\[0\]\)*$", e):  # OPP_LOAD_FTOI0
            return [0x90, 0, None, None]
        m = re.fullmatch(r"\(?(\w+)\)?->params\[0\]\.xyz", e)   # OPF_POS_FROM_PARAM: offsets count from there
        if m:
            return env[m[1]]
        m = re.fullmatch(r"\*\(u8 \*\*\)(\w+)", e)     # a pointer in memory, as "m" operand: its address
        if m:
            return env[m[1]]
        m = re.search(r"\(\(ModelRenderScratch \*\)0\)->(savedS2|state\.shading\.color|state\.request\.packet)\)*$", e)
        if m:
            return [{"savedS2": 0x3D0, "state.shading.color": 0x350, "state.request.packet": 0x334}[m[1]], 0, None, None]
        if re.fullmatch(r"-?\d+\.\d*f", e):
            return [f2b(float(e[:-1])), 0, None, None]
        if re.fullmatch(r"-?(0x)?[0-9A-Fa-f]+(ULL|UL|U)?", e):
            n = int(e.rstrip("UL"), 0)
            return [n & U32, n >> 32 & U32, None, None]
        m = re.search(r"\(\(MdcBreak\w+ \*\)0\)->(\w+)(?:\[(\d)\])?|\(\(ModelClipData \*\)0\)->(bounds)\[(\d)\]", e)
        if m:
            base = {"processed": 0x200, "pieces": 0x204, "batchPieces": 0x208, "packingMasks": 0x220, "cursor": 0x244,
                    "bufferIndex": 0x248, "pieceTag": 0x1100, "bounds": 0x30}[m[1] or m[3]]
            return [base + 16 * int(m[2] or m[4] or 0), 0, None, None]
        m = re.fullmatch(r"(\w+)\s*\+\s*(\w+)", e)
        if m:
            return [self.value(m[1], env)[0] + self.value(m[2], env)[0], 0, None, None]
        return None

    def run(self, name, args, machine):
        params, body = self.funcs[name]
        env = dict(zip(params, args))
        return self.block(body, env, machine)

    def block(self, body, env, machine):
        i, last = 0, None
        pat = re.compile(r"__asm__(?: volatile)?\s*\(|STOP_IF\((\w+)\)|return (\w+);|(\w+|\b_range\.f) = (?:\(\w+ \*\))?\(?([\w.]+)\)?;|(\w+) (?:&= |= \w+ & )(\w+);|((?!if\b)\w+)\s*\(|"
                         r"\br\.(\w+) = (\w+);|(\w+) = \(\{|(_\w+);\s*\}\)|(\w+) = (\w+)->(\w+);|VU0M_COPY|"
                         r"\*\(u(32|64) \*\)&?\((\w+)\)(->params\[1\]|->pos)?(?:(?:\.xyz)?\[(\d)\])? = (\w+);|"
                         r"(?<!\w)if \((integerDepth)\) \{|return (\w+ & \w+);|"
                         r"(\w+) = \*\(const u_long128 \*\)(\w+);")
        while True:
            m = pat.search(body, i)
            if not m:
                return last
            i = m.end()
            if m[20]:
                if not self.value(m[20], env)[0]:
                    i = closing(body, i - 1)
            elif m[21]:
                a, mask = m[21].split(" & ")
                return [env[a][0] & int(mask, 0), 0, None, None]
            elif m[0].startswith("__asm__"):
                end = closing(body, i - 1)
                self.asm(body[i:end], env, machine)
                i = end
            elif m[15]:                     # *(u64 *)p = v; *(u32 *)&p[2] = w;
                addr = env[m[16]][0] + {None: 0, "->params[1]": 0x40, "->pos": 0x90}[m[17]] + 4 * int(m[18] or 0)
                machine.store(addr, env[m[19]][:int(m[15]) // 32])
            elif m[1]:
                if env[m[1]][0]:
                    raise Stop
            elif m[2]:
                return env.get(m[2])
            elif m[3]:
                v = self.value(m[4], env)
                if m[3] == "_range.f":          # a union: the same bits as an integer
                    env["_range.u"] = v
                env.setdefault(m[3], [None] * 4)[:] = v
            elif m[5]:
                env[m[5]][0] &= int(m[6], 0)
            elif m[8]:
                env.setdefault("r", {})[m[8]] = env[m[9]]
            elif m[10]:                     # x = ({ ...; _value; })
                target = m[10]
            elif m[11]:
                env[target][:] = env[m[11]]
            elif m[12]:
                env[m[12]] = list(env[m[13]][m[14]])
            elif m[22]:
                env[m[22]] = machine.load(env[m[23]][0], 4)
            elif m[7] in self.funcs or m[7] == "VU0M_COPY":
                end = closing(body, i - 1)
                a = [x.strip() for x in split_top(body[i:end], ",")]
                if m[7] == "VU0M_COPY":
                    env[a[0]][:] = env[a[1]]
                else:
                    vals = []
                    for x in a:
                        n = re.match(r"(\w+)\(", x)
                        vals.append(self.block(x + ";", env, machine) if n and n[1] in self.funcs else
                                    env["r"] if x == "&r" else self.value(x, env))
                    vals = [list(v) if isinstance(v, list) else v for v in vals]
                    last = self.run(m[7], vals, machine)
                    out = re.search(r"(\w+) = $", body[:m.start()])
                    if out:
                        env.setdefault(out[1], [None] * 4)[:] = last
                i = end + 1

    def asm(self, text, env, machine):
        parts = split_top(text, ":")
        template = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', parts[0]))
        template = template.replace("\\n", "\n").replace("\\t", " ").replace("%%", "%")
        ops, outs = [], []
        for k, part in enumerate(parts[1:3]):
            for o in split_top(part, ","):
                m = re.match(r'\s*"([^"]*)"\s*\(', o)
                if not m:
                    continue
                e = bare(o[m.end() - 1:].strip())
                cell = re.fullmatch(r"\*\((?:const )?u_long128 \*\)\((\w+)\)|\(\(u32 \*\)\((\w+)\)\)\[(\d+)\]", e)
                if "m" in m[1] and cell:    # a quadword or word in memory: the pointer with its offset
                    template = re.sub(r"%%%d\b" % len(ops), "%d(%%%d)" % (4 * int(cell[3] or 0), len(ops)), template)
                    ops.append(list(self.value(cell[1] or cell[2], env)))
                    continue
                member = re.search(r"\((?:ModelRenderScratch|P1MdSavedRegs) \*\)\s*\((\w+)\)\s*\)\s*->\s*([\w.]+)$", e)
                if "m" in m[1] and member:  # a member of the scratchpad block: the block with its offset
                    template = re.sub(r"%%%d\b" % len(ops), "%d(%%%d)" % (MD_MEMBERS[member[2]], len(ops)), template)
                    ops.append(list(self.value(member[1], env)))
                    continue
                if k == 0 and "m" not in m[1]:
                    if "+" not in m[1]:
                        env[e] = env.get(e) or [None] * 4
                    ops.append(env[e])
                    outs.append(e)
                    continue
                memory = re.fullmatch(r"\*\s*(?:\(float \*\)\s*)?(\w+)", e) if "m" in m[1] else None
                if memory:
                    ops.append(list(env[memory[1]]))
                    continue
                v = self.value(e, env)
                if m[1].isdigit():      # same register as an output
                    ops[int(m[1])][:] = v
                    v = ops[int(m[1])]
                assert v is not None or "m" in m[1], "operand " + o
                # a pointer that the block advances although it is only listed as an input is shared, others are copies
                ops.append(v if v is None or m[1].isdigit() or re.search(r"addi %%%d, %%%d," % (len(ops), len(ops)), template) else list(v))
        if self.first:                  # the second half of a block: one text with the first, its operands behind those of the first
            text, before = self.first
            template = text + "\n" + re.sub(r"%(\d+)", lambda m: "%%%d" % (int(m[1]) + len(before)), template)
            ops, self.first = before + ops, None
        if jumps_out(template):
            self.first = template, ops
            return
        machine.run(template, ops)


def same(a, b):
    if a == b or (a | b) == 1 << 31:    # 0 and -0
        return True
    if 0 < (a >> 23 & 255) < 255 and 0 < (b >> 23 & 255) < 255:
        x, y = b2f(a), b2f(b)
        return abs(x - y) <= 2e-4 * max(abs(x), abs(y), 1.0)
    if (a | b) & 0x7F800000 == 0 or a >> 31 or b >> 31 or not (0 < (a >> 23 & 255) < 255 and 0 < (b >> 23 & 255) < 255):
        if min(a & 0x7FFFFFFF, b & 0x7FFFFFFF) == 0 and max(abs(b2f(a)), abs(b2f(b))) <= 2e-4 and (a | b) & 0x7F800000:
            return True                 # 0 against a tiny float
        return abs(s32(a) - s32(b)) <= 2 + 2e-5 * abs(s32(a))
    return False


@unittest.skipUnless(shutil.which("clang"), "needs clang")
class Vu0Helpers(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.mkdtemp()
        src = ['#include "common.h"', '#include "vu0.h"', '#include "ffx/particle_prog_ext.h"', '#include "ppp_bmp_vu0.h"',
               '#include "ppp_refract_vu0.h"', '#include "ffx/rc_vu0.h"', '#include "ffx/yi_vu0.h"', '#include "ffx/vu0_dev.h"',
               '#include "ffx/vu0_lib.h"', '#include "game/op/opp_vu0.h"', '#include "game/abm/abm_vu0.h"',
               '#include "ffx/gs_env.h"', '#include "ffx/dma_channel.h"', "#if !VU0_ASM", "static DmaChannelRegs test_dma;",
               "#undef DMA_GIF_CHANNEL", "#define DMA_GIF_CHANNEL (test_dma.chcr.word = 0, &test_dma) /* always idle */", "#endif", '#include "game/op/opu/opu_vu0.h"',
               '#include "game/op/opu/opu_mdc_break_vu0.h"', '#include "game/particle/ke_vu0.h"', '#include "op_vu0.h"',
               '#include "game/op/opf_vu0.h"', '#include "game/battle/ms_vu0.h"', '#include "game/tk/tk_vu0.h"', '#include "game/atel/atel_vu0.h"',
               '#include "op_md_vu0.h"', '#include "shared/draw/vu0_overlay.h"', '#include "shared/character/chr_vu0.h"', '#include "shared/draw/model_draw_vu0.h"',
               "typedef struct TexGroup { u64 tag, tex0; } TexGroup;", "#if VU0_ASM", "#define LOAD_WORD MIPS_ASM_LW",
               "#define STATUS(p) p", "#define SLOT(p) p", "#define T_SEL(a, c) a", "#define T_RAW(d, s) d = s",
               # a struct with an array of three pointers at offset 8: 32-bit words from fixup() here, host pointers below
               "#define T_POINTERS3(p, a, b, c) p",
               "#define T_MD_BEGIN(p)", "#define T_MD_END(p)",
               '#define T_LOAD(n, p) __asm__ volatile("lqc2 $vf" #n ", 0(%0)" : : "r"(p))',
               '#define T_STORE3(n, p) __asm__ volatile("qmfc2.ni $2, $vf" #n "\\n\\tsd $2, 0(%0)\\n\\tpexew $2, $2\\n\\tsw $2, 8(%0)" : : "r"(p))',
               '#define T_GET(d, p, o) __asm__ volatile("lw %0, " #o "(%1)" : "=r"(d) : "r"(p))',
               '#define T_STOREQ(q, p) __asm__ volatile("sq %0, 0(%1)" : : "r"(q), "r"(p))', "#else",
               # the same members from their places in the 32-bit structs
               "#define STATUS(p) ({ static OpCharacterStatus _s; _s.primaryRgba = *(u32 *)((p) + 0x10); "
               "_s.secondaryRgba = *(u32 *)((p) + 0x18); &_s; })",
               "#define SLOT(p) ({ static ScriptSub _s; __builtin_memcpy(_s.pos, (p) + 0x90, 16); "
               "__builtin_memcpy(&_s.params[0], (p) + 0x30, 16); &_s; })",
               "#define LOAD_WORD(d, off, p) ((d) = *(int *)((p) + (off)))",
               "Vu0Regs vu0_regs = VU0_REGS_INIT;", "Vu0Vec vu0_data_mem[256];",
               "#define T_POINTERS3(p, a, b, c) ({ static void *_v[4]; _v[1] = a; _v[2] = b; _v[3] = c; _v; })",
               "#define T_SEL(a, c) c", "#define T_RAW(d, s) __builtin_memcpy(&(d), &(s), 4)", "#define T_F(p, o) (*(float *)((p) + (o)))",
               "#define T_U(p, o) (*(u32 *)((p) + (o)))", "#define T_H(p, o) (*(s16 *)((p) + (o)))",
               "#define T_LOAD(n, p) (vu0_regs.vf[n] = vu0m_load(p))", "#define T_STORE3(n, p) vu0m_store3(p, vu0_regs.vf[n])",
               "#define T_GET(d, p, o) ((d) = T_U(p, o))",
               "#define T_STOREQ(q, p) __builtin_memcpy(p, &(q), 16)", MD_SCRATCH,
               "#define VU0M_COPY(d, s) __builtin_memcpy(&(d), &(s), 4)", "#define STOP_IF(x) if (x) goto stop", OVL_ARC, KE_RIBBON, "#endif"]
        for n, (kinds, body) in enumerate(CASES.values()):
            params = ", ".join({"f": "float a%d", "F": "float *o%d", "I": "int *o%d", "X": "int *o%d", "u": "u32 a%d", "n": "int a%d", "c": "int a%d"}.get(k, "u8 *a%d") % i for i, k in enumerate(kinds))
            out = [(k, i) for i, k in enumerate(kinds) if k in "FIX"]
            head = "".join("%s a%d = 0;" % ("float" if k == "F" else "int", i) for k, i in out)
            tail = "".join("*o%d = a%d;" % (i, i) for k, i in out)
            src.append("#if VU0_ASM\nvoid t%d(%s) { %s }\n#else\nvoid t%d(%s) { %s %s\n goto stop; stop: %s; }\n#endif"
                       % (n, ", ".join("int a%d" % i for i in range(len(kinds))), body, n, params, head, body, tail))
        c = os.path.join(cls.tmp, "t.c")
        open(c, "w").write("\n".join(src))
        flags = ["-std=gnu89", "-w", "-O1", "-ffp-contract=off", "-fsigned-char", "-I" + ROOT + "/include", "-I" + ROOT + "/src", "-I" + os.path.join(ROOT, PPP),
                 "-I" + ROOT + "/src/game/op", "-I" + ROOT + "/overlays"]
        lib = os.path.join(cls.tmp, "t.so")
        subprocess.run(["clang", *flags, "-shared", "-fPIC", c, "-o", lib], check=True)
        cls.lib = ctypes.CDLL(lib)
        cls.asm = Program(subprocess.run(["clang", *flags, "-E", "-P", "-D_R5900", c], check=True, capture_output=True, text=True).stdout)

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.tmp)

    def check_case(self, n, name, kinds, seed):
        rng = random.Random(seed)
        gen = {"p": lambda: struct.pack("<256f", *[rng.uniform(-50, 50) for _ in range(256)]),
               "h": lambda: struct.pack("<512h", *[rng.randint(-3000, 3000) for _ in range(512)]),
               "i": lambda: struct.pack("<256i", *[rng.randint(-2**31, 2**31 - 1) for _ in range(256)]),
               "b": lambda: bytes(rng.randrange(256) for _ in range(SIZE))}
        gen["m"] = gen["p"]
        gen["t"] = lambda: struct.pack("<4096f", *[rng.uniform(-1, 1) for _ in range(4096)])
        mem = [bytearray(gen[k]()) for k in kinds if k not in "fFIXunc"]
        if seed == 0:                                   # zero vectors: division by zero, square root of zero
            for m in mem:
                m[:16] = bytes(16)
        fixup(name, mem, rng)
        c_mem = [ctypes.create_string_buffer(bytes(m), len(m)) for m in mem]
        machine = Machine(mem)
        regs, c_args, outs, k = [], [], [], 0
        for kind in kinds:
            if kind == "f":
                f = b2f(f2b(rng.uniform(-100, 100)))
                regs.append([f2b(f), None, None, None])
                c_args.append(ctypes.c_float(f))
            elif kind in "unc":
                v = {"u": rng.randrange(1 << 32), "n": rng.randint(-3000, 3000), "c": rng.randint(1, 60)}[kind]
                regs.append([v & U32, None, None, None])
                c_args.append((ctypes.c_uint if kind == "u" else ctypes.c_int)(v))
            elif kind in "FIX":
                regs.append([0, 0, None, None])
                o = (ctypes.c_float if kind == "F" else ctypes.c_int)()
                outs.append((regs[-1], o, kind))
                c_args.append(ctypes.byref(o))
            else:
                regs.append([BASE * (k + 1), 0, None, None])
                c_args.append(ctypes.cast(c_mem[k], ctypes.c_void_p))
                k += 1
        try:
            self.asm.run("t%d" % n, regs, machine)
        except Stop:
            pass
        self.assertTrue(machine.steps, "%s: no asm was run" % name)
        ctypes.memset(ctypes.addressof(ctypes.c_char.in_dll(self.lib, "vu0_regs")) + 16, 0, 0x3F0)
        ctypes.memset(ctypes.addressof(ctypes.c_char.in_dll(self.lib, "vu0_regs")) + 0x400, 0, 16)
        (ctypes.c_float * 1024).in_dll(self.lib, "vu0_data_mem")[:] = VU0_MEM
        getattr(self.lib, "t%d" % n)(*c_args)
        for want, got, kind in outs:
            got = struct.unpack("<I", bytes(got))[0]
            self.assertTrue(want[0] == got if kind == "X" else same(want[0], got), "%s seed %d: result %#x, asm %#x" % (name, seed, got, want[0]))
        known = 0
        for j, m in enumerate(mem[:len(c_mem)]):
            for off in range(0, len(m), 4):
                if (j, off) in IGNORE.get(name, ()) or any(o in machine.unknown[j] for o in range(off, off + 4)):
                    continue
                known += 1
                want, got = struct.unpack_from("<I", m, off)[0], struct.unpack_from("<I", c_mem[j].raw, off)[0]
                self.assertTrue(same(want, got), "%s seed %d: pointer %d + %#x: C %#x (%g), asm %#x (%g)"
                                % (name, seed, j, off, got, b2f(got), want, b2f(want)))
        return outs

    def test_helpers(self):
        drawn = dict.fromkeys(("bump", "ke haze", "mdc break", "refract 0", "refract 1", "refract 3", "refract 4"), 0)
        for n, (name, (kinds, _)) in enumerate(CASES.items()):
            with self.subTest(name):
                for seed in range(12):
                    outs = self.check_case(n, name, kinds, seed)
                    if name in drawn:
                        drawn[name] += outs[0][0][0] == (name == "mdc break")
        self.assertNotIn(0, drawn.values(), "nothing was on screen: %s" % drawn)


if __name__ == "__main__":
    unittest.main()
