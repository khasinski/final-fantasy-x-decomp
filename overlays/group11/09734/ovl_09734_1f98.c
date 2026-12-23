#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern u8 D_01BC9220[];
extern struct Oef2Hdr D_01B05E60;
extern T6_PrOps D_01B00040[];
extern u8 D_01B009C0[];
extern u8 D_01B00A40[];
extern u8 D_01B00A50[];
extern u8 D_01B00AA8[];
extern u8 D_01B006B0[];

extern u8 *D_01B007E0;
extern u8 *D_01B007E4;
extern u8 *D_01B007E8;
extern u8 *D_01B007EC;
extern int D_01B007F0;
extern struct Oef2Hdr *D_01B007F4;
extern void *D_01B007F8;
extern HeapCfg *D_01B007FC;
extern HeapMgr D_01B00800;
extern int D_01B009B4;
extern int D_01B00A30;
extern struct Chr *D_01B00A34;
extern int D_01B00A38;
extern struct Chr *D_01B00A3C;
extern float D_01B00A60;
extern float D_01B00A64;

extern float Ch_GetThicknessBtl(void *);
extern void doom_compute_anchor_pos(void *, void *);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

int candle_effect_setup(int a0)
{
    float mat[4][4];
    int sp40;
    int sp44;
    u8 *p;

    D_01B007E0 = D_01BC9220;
    D_01B007E4 = D_01B007E0 + 0x80000;
    D_01B007E8 = D_01B007E4 + 0x80000;
    D_01B007EC = D_01B007E8 + 0x80000;
    D_01B007F0 = a0;
    D_01B007F4 = &D_01B05E60;
    op_oef2_set2(D_01B007F4);
    op_oef2_tex_clut_cue_multi(D_01B007F4, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B007F4, 0, 1000, 0x2000);
    load_se(&D_01B007F8, D_01B007F4, 0);
    D_01B007FC = P8ParticleConfig(D_01B007F4, 0);
    _pppInitData(D_01B007FC, D_01B00040);
    pppInitEnv(&D_01B00800, D_01B007FC, D_01B007E0, 0x80000);
    BindParticleResources(&D_01B00800, D_01B007FC);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    D_01B00A30 = MsGetEff2Chr(D_01B007F0);
    D_01B00A34 = MsGetChrHandle(D_01B00A30);
    p = MsGetTargetList(D_01B007F0, &sp40);
    D_01B00A38 = *p;
    D_01B00A3C = MsGetChrHandle(D_01B00A38);
    Ch_GetRootGlobalMatrix(D_01B00A3C, mat);
    sceVu0CopyVector(D_01B00A50, mat[2]);
    sceVu0Normalize(D_01B00A50, D_01B00A50);
    sceVu0ScaleVectorXYZ(D_01B00A50, D_01B00A50, -1.0f);
    sceVu0CopyVector(D_01B00A40, mat[3]);
    D_01B00A60 = Ch_GetThicknessBtl(D_01B00A3C);
    D_01B00A64 = Ch_GetFixHeight(D_01B00A3C);
    doom_compute_anchor_pos(D_01B009C0, D_01B00A3C);
    MsGetDamageStatus(D_01B007F0, D_01B00A38, 0, 0, &sp44, 0, 0, 0);
    {
        int f = (sp44 >> 14) & 1;
        D_01B009B4 = f;
    }
    timed_effect_ring_init_quiet(D_01B00AA8, D_01B006B0, 7);
    return 1;
}
