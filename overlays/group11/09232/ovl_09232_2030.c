#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern u8 D_01BC9520[];
extern struct Oef2Hdr D_01B06160;
extern T6_PrOps D_01B00040[];
extern u8 D_01B009D0[];
extern u8 D_01B00A50[];
extern u8 D_01B00A60[];
extern u8 D_01B00AB8[];
extern u8 D_01B006B0[];

extern u8 *D_01B007E0;
extern u8 *D_01B007E4;
extern u8 *D_01B007E8;
extern u8 *D_01B007EC;
extern int D_01B007F0;
extern struct Oef2Hdr *D_01B007F4;
extern void *D_01B007F8;
extern void *D_01B007FC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern int D_01B009C4;
extern int D_01B00A40;
extern struct Chr *D_01B00A44;
extern int D_01B00A48;
extern struct Chr *D_01B00A4C;
extern float D_01B00A70;
extern float D_01B00A74;

extern float Ch_GetThicknessBtl(void *);
extern void doom_compute_anchor_pos(void *, void *);
extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(int id, u8 **block1, u8 **block2,
                                     u8 **block3, int *id_slot)
{
    D_01B007E0 = D_01BC9520;
    *block1 = D_01B007E0 + 0x80000;
    *block2 = *block1 + 0x80000;
    *block3 = *block2 + 0x80000;
    *id_slot = id;
    D_01B007F4 = &D_01B06160;
}

int doom_effect_setup(int a0)
{
    float mat[4][4];
    int sp40;
    int sp44;
    u8 *p;

    init_resources(a0, &D_01B007E4, &D_01B007E8, &D_01B007EC, &D_01B007F0);
    op_oef2_set2(D_01B007F4);
    op_oef2_tex_clut_cue_multi(D_01B007F4, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B007F4, 0, 1000, 0x2000);
    load_se(&D_01B007F8, D_01B007F4, 0);
    D_01B007FC = op_oef2_a_get(D_01B007F4, 5, 0);
    D_01B00800 = P8ParticleConfig(D_01B007F4, 0);
    _pppInitData(D_01B00800, D_01B00040);
    pppInitEnv(&D_01B00808, D_01B00800, D_01B007E0, 0x80000);
    BindParticleResources(&D_01B00808, D_01B00800);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    D_01B00A40 = MsGetEff2Chr(D_01B007F0);
    D_01B00A44 = MsGetChrHandle(D_01B00A40);
    p = MsGetTargetList(D_01B007F0, &sp40);
    D_01B00A48 = *p;
    D_01B00A4C = MsGetChrHandle(D_01B00A48);
    Ch_GetRootGlobalMatrix(D_01B00A4C, mat);
    sceVu0CopyVector(D_01B00A60, mat[2]);
    sceVu0Normalize(D_01B00A60, D_01B00A60);
    sceVu0ScaleVectorXYZ(D_01B00A60, D_01B00A60, -1.0f);
    sceVu0CopyVector(D_01B00A50, mat[3]);
    D_01B00A70 = Ch_GetThicknessBtl(D_01B00A4C);
    D_01B00A74 = Ch_GetFixHeight(D_01B00A4C);
    doom_compute_anchor_pos(D_01B009D0, D_01B00A4C);
    MsGetDamageStatus(D_01B007F0, D_01B00A48, 0, 0, &sp44, 0, 0, 0);
    {
        s32 f = (sp44 >> 14) & 1;
        D_01B009C4 = f;
    }
    timed_effect_ring_init_quiet(D_01B00AB8, D_01B006B0, 7);
    return 1;
}
