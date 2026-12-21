#ifndef FFX_OPP_ANIM_H
#define FFX_OPP_ANIM_H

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

/* D_00373728 in opcode order. Each handler returns the next bytecode address. */
OppAnimCommand func_002AE200;
OppAnimCommand func_002AE210;
OppAnimCommand func_002AE228;
OppAnimCommand opp_anmm_wait_random;
OppAnimCommand opp_anmm_v;
OppAnimCommand func_002AE3E0;
OppAnimCommand opp_anmm_vr;
OppAnimCommand opp_anmm_anm;
OppAnimCommand opp_anmm_f;
OppAnimCommand opp_anmm_scale;
OppAnimCommand func_002AE620;
OppAnimCommand opp_anmm_rgba;
OppAnimCommand opp_anmm_fin;
OppAnimCommand func_002AE728;
OppAnimCommand func_002AE770;
OppAnimCommand opp_anmm_jloop;
OppAnimCommand func_002AE840;
OppAnimCommand opp_anmm_rgba3;
OppAnimCommand func_002AE930;
OppAnimCommand func_002AE9E0;
OppAnimCommand opp_anmm_fin_en_bone5;
OppAnimCommand opp_anmm_fin_en_bone3x;
OppAnimCommand opp_anmm_scale_cscale;
OppAnimCommand func_002AE960;
OppAnimCommand func_002AECB8;
OppAnimCommand opp_anmm_gw_wscale;

#endif
