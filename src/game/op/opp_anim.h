#ifndef FFX_OPP_ANIM_H
#define FFX_OPP_ANIM_H

/* Position of a shape in an animation list, set by the FIN commands. */
enum {
    OPP_FIN_CARTESIAN = 0,
    OPP_FIN_POLAR_OFFSET = 2,
    OPP_FIN_POLAR = 3,
    OPP_FIN_BONE_LERP = 4,
    OPP_FIN_BONE_LOCAL = 5
};

typedef struct {
    u16 op;
    s16 arg;
} OppCmd16;

typedef struct {
    u16 op;
    u8 arg;
    u8 pad;
} OppCmd8;

typedef struct {
    u16 op;
    s16 minimum;
    s16 maximum;
} OppCmdScaleRange;

/* g_OppAnimHandlerTable in opcode order. Each handler returns the next bytecode address. */
OppAnimCommand opp_anmm_end;
OppAnimCommand opp_anmm_wait;
OppAnimCommand opp_anmm_jump;
OppAnimCommand opp_anmm_wait_random;
OppAnimCommand opp_anmm_v;
OppAnimCommand opp_anmm_vran;
OppAnimCommand opp_anmm_vr;
OppAnimCommand opp_anmm_anm;
OppAnimCommand opp_anmm_f;
OppAnimCommand opp_anmm_scale;
OppAnimCommand opp_anmm_scale_random;
OppAnimCommand opp_anmm_rgba;
OppAnimCommand opp_anmm_fin;
OppAnimCommand opp_anmm_rgba2;
OppAnimCommand opp_anmm_sloop;
OppAnimCommand opp_anmm_jloop;
OppAnimCommand opp_anmm_branch_random;
OppAnimCommand opp_anmm_rgba3;
OppAnimCommand opp_anmm_gw_lf;
OppAnimCommand opp_anmm_seq;
OppAnimCommand opp_anmm_fin_en_bone5;
OppAnimCommand opp_anmm_fin_en_bone3x;
OppAnimCommand opp_anmm_scale_cscale;
OppAnimCommand opp_anmm_gw_bscale;
OppAnimCommand opp_anmm_sword_attribute;
OppAnimCommand opp_anmm_gw_wscale;

#endif
