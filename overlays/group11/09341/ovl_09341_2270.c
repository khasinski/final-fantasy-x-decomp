#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *p00;
    int w04;
} Call41F0;

typedef struct {
    void *p00;
} CallCE18;

extern u8 D_01C17FD0[];
extern u8 D_01B009A0[];
extern u8 D_01B00050[];
extern u8 D_01B97FD0[];
extern u8 D_01B01460[];
extern void *D_01B0004C;
extern void *D_01B009F4;
extern void *D_01B00578;
extern void *D_01B0DEEC;

extern void ego_targets_init_simple(void);
extern void EgoTaskTag_init(CallCE18 *);
extern void func_01B041F0(Call41F0 *);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern void ego_group_effect_start(void *);

int ego_chr_ovr_death_init(void) {
    Call41F0 c0;
    CallCE18 c1;
    u8 *p;

    ego_targets_init_simple();
    p = D_01C17FD0;
    D_01B009F4 = p;
    D_01B0004C = p + 0x80000;
    c1.p00 = D_01B009A0;
    EgoTaskTag_init(&c1);
    c0.p00 = D_01B009B8;
    c0.w04 = 0;
    func_01B041F0(&c0);
    D_01B009B8[27] = 1;
    c0.p00 = D_01B009D8;
    c0.w04 = 0;
    func_01B041F0(&c0);
    op_oef2_set2(D_01B00578);
    D_01B0DEEC = op_oef2_a_get(D_01B00578, 8, 0);
    _pppInitData(D_01B0DEEC, D_01B00050);
    pppInitEnv(D_01B0DEC0, D_01B0DEEC, D_01B97FD0, 0x80000);
    op_oef2_tex_clut_cue_multi(D_01B00578, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00578, 0, 1000, 2);
    ego_group_effect_start(D_01B01460);
    return 0;
}
