#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "ovl_resident.h"

extern T6_PrOps D_01B00040[];
extern u8 D_01B003E0[];
extern void *D_01B00404;
extern void *D_01B00408;
extern void *D_01B0040C;
extern void *D_01B00410;
extern void *D_01B00414;
extern void *D_01B00418;
extern void *D_01B0041C;
extern int D_01B00420;
extern HeapCfg *D_01B0042C;
extern HeapMgr D_01B00430;
extern u8 D_01B00538[];
extern u8 D_01B01820[];
extern u8 D_01BBE5E0[];

extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void init_resources(int id, void **block0, int *id_slot)
{
    D_01B0041C = D_01B01820;
    *block0 = D_01BBE5E0;
    D_01B00408 = D_01BBE5E0 + 0x80000;
    D_01B0040C = D_01BBE5E0 + 0x100000;
    D_01B00410 = D_01BBE5E0 + 0x140000;
    D_01B00414 = D_01BBE5E0 + 0x180000;
    D_01B00418 = D_01BBE5E0 + 0x1C0000;
    *id_slot = id;
}

int func_01B00A90(int a0) {
    init_resources(a0, &D_01B00404, &D_01B00420);
    op_oef2_set2(D_01B01820);
    D_01B0042C = P8ParticleConfig(D_01B0041C, 0);
    _pppInitData(D_01B0042C, D_01B00040);
    pppInitEnv(&D_01B00430, D_01B0042C, D_01B00404, 0x80000);
    BindParticleResources(&D_01B00430, D_01B0042C);
    timed_effect_ring_init_quiet(D_01B00538, D_01B003E0, 1);
    return 1;
}
