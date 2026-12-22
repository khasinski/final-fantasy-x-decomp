#include "ffx/oef2.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
#include "p6_overlay.h"
extern u8 D_01B8BC10[];
extern u8 D_01B04890[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B006A8[];
extern u8 D_01B00720[];
extern u8 D_01B00930[];
extern u8 D_01B00A40[];

extern u8 *D_01B007C0;
extern u8 *D_01B007C4;
extern int D_01B007C8;
extern u8 *D_01B007CC;
extern HeapCfg *D_01B007D8;
extern HeapMgr D_01B007E0;
extern int D_01B00914;
extern int D_01B0091C;
extern void *D_01B00920;
extern int D_01B00924;
extern int D_01B00928;

extern int op_oef2_sound_cue_multi(void *, u16, u16, int);
extern void *MsGetChrHandle(int);
extern int MsGetMotionNum(int);
extern void func_01B01C30(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, int *id_slot)
{
    /* DEBT(ORDER): preserve the resource binding before arena initialization. */
    *(u8 *volatile *)&D_01B007CC = D_01B04890;
    *work = D_01B8BC10;
    D_01B007C4 = D_01B8BC10 + 0x80000;
    *id_slot = id;
}

static __inline__ void finish_setup(int input)
{
    int value;
    int *out;
    int mode;
    out = &D_01B00928;
    value = input;
    mode = D_01B00924;
    value >>= 2;
    value &= 1;
    *out = value;
    if (mode == 0) {
        func_01B01C30(D_01B00930, D_01B006A8, 5);
    } else {
        func_01B01C30(D_01B00A40, D_01B00720, 5);
    }
}

int func_01B01208(int a0)
{
    int sp00;
    int sp04;
    u8 *p;
    int v;

    init_resources(&D_01B007C0, a0, &D_01B007C8);
    op_oef2_set2((char *)D_01B04890);
    op_oef2_tex_clut_cue_multi(D_01B007CC, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B007CC, 0, 1000, 0x2000);
    load_se(&D_01B007D0, D_01B007CC, 0);
    load_se(&D_01B007D4, D_01B007CC, 1);
    D_01B007D8 = op_oef2_a_get((Oef2Hdr *)D_01B007CC, 8, 0);
    _pppInitData(D_01B007D8, D_01B00040);
    pppInitEnv(&D_01B007E0, D_01B007D8, D_01B007C0, 0x80000);
    BindParticleResources(&D_01B007E0, D_01B007D8);
    D_01B00914 = MsGetEff2Chr(D_01B007C8);
    D_01B00918 = MsGetChrHandle(D_01B00914);
    p = MsGetTargetList(D_01B007C8, &sp00);
    D_01B0091C = *p;
    D_01B00920 = MsGetChrHandle(D_01B0091C);
    v = MsGetMotionNum(D_01B00914);
    if (v == 0xB1) {
        D_01B00924 = 0;
    } else if (v == 0xB9) {
        D_01B00924 = 1;
    }
    MsGetDamageStatus(D_01B007C8, D_01B0091C, &sp04, 0, 0, 0, 0, 0);
    finish_setup(sp04);
    return 1;
}
