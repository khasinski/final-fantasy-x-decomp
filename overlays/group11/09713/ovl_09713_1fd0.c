#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B007A0[];
extern u8 *D_01B00884;
extern u8 *D_01B00888;
extern u8 *D_01B0088C;
extern u8 *D_01B00894;
extern void *D_01B00898;
extern void *D_01B0089C;
extern HeapCfg *D_01B008A0;
extern HeapMgr D_01B008A8;
extern u8 *D_01B00AA0;
extern u8 D_01B00BB0[];
extern char D_01B04AD8[];
extern char D_01B04AE8[];
extern char D_01B04AF8[];
extern char D_01B04B10[];
extern char D_01B04B28[];
extern char D_01B04B40[];
extern u8 D_01B05E30[];
extern u8 D_01B75560[];

extern int func_01B027D8(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);

int yu_yevon_effect_init(void *a0)
{
    func_01B027D8(D_01B04AD8);
    D_01B00884 = D_01B75560;
    D_01B00888 = D_01B00884 + 0x100000;
    D_01B0088C = D_01B00888 + 0x100000;
    D_01B00894 = D_01B0088C + 0x100000;
    D_01B00AA0 = D_01B00894;
    func_01B027D8(D_01B04AE8, D_01B00884);
    func_01B027D8(D_01B04AF8, D_01B00888);
    func_01B027D8(D_01B04B10, D_01B0088C);
    func_01B027D8(D_01B04B28, D_01B00894);
    func_01B027D8(D_01B04B40, D_01B00AA0 + 0x17700);
    D_01B00898 = a0;
    D_01B0089C = D_01B05E30;
    op_oef2_set2(D_01B05E30);
    op_oef2_tex_clut_cue_multi(D_01B0089C, 0, 1000, 0x2000);
    D_01B008A0 = P8ParticleConfig(D_01B0089C, 0);
    _pppInitData(D_01B008A0, &D_01B00040);
    pppInitEnv(&D_01B008A8, D_01B008A0, D_01B00884, 0x100000);
    BindParticleResources(&D_01B008A8, D_01B008A0);
    timed_effect_ring_init(D_01B00BB0, D_01B007A0, 5);
    return 1;
}
