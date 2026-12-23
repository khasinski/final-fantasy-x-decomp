#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B00548;
extern u8 D_01B00620;
extern u8 D_01B00770;
extern void *D_01B007F0;
extern void *D_01B007F4;
extern int D_01B007F8;
extern void *D_01B007FC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern void *D_01B012C4;
extern void *D_01B012C8;
extern u8 D_01B012D0;
extern u8 D_01B013E0;
extern u8 D_01B014F0;
extern char D_01B04DB8[];
extern char D_01B04DC8[];
extern char D_01B04DD8[];
extern u8 D_01B05F20;
extern u8 D_01B5B080;

extern int func_01B03970(char *, ...);
extern void func_01B039A0(char *);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int macalania_spring3_effect_init(int a0)
{
    func_01B03970(D_01B04DB8);
    D_01B007F0 = &D_01B5B080;
    D_01B007F4 = (u8 *)D_01B007F0 + 0x80000;
    D_01B007F8 = a0;
    D_01B007FC = &D_01B05F20;
    op_oef2_set2(D_01B007FC);
    op_oef2_tex_clut_cue_multi(D_01B007FC, 0, 1000, 0x2000);
    D_01B00800 = P8ParticleConfig(D_01B007FC, 0);
    _pppInitData(D_01B00800, &D_01B00040);
    pppInitEnv(&D_01B00808, D_01B00800, D_01B007F0, 0x80000);
    BindParticleResources(&D_01B00808, D_01B00800);
    timed_effect_ring_init(&D_01B012D0, &D_01B00548, 9);
    timed_effect_ring_init(&D_01B013E0, &D_01B00620, 14);
    timed_effect_ring_init(&D_01B014F0, &D_01B00770, 3);
    D_01B012C4 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B012C4 == 0) {
        func_01B039A0(D_01B04DC8);
    }
    D_01B012C8 = AtelGetCharHandleFromBindPC2(1);
    if (D_01B012C8 == 0) {
        func_01B039A0(D_01B04DD8);
    }
    return 1;
}
