#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B00428;
extern struct Chr *D_01B004F0[];
extern void *D_01B0050C;
extern void *D_01B0051C;
extern HeapCfg *D_01B00520;
extern HeapMgr D_01B00528;
extern u8 D_01B007E0;
extern char D_01B01FC8[];
extern char D_01B01FD8[];
extern u8 D_01B02140;
extern u8 D_01B1BE80;

extern int func_01B01380(char *, ...);
extern void func_01B013B0(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int luca_water_effect_init(int a0)
{
    int i;

    func_01B01380(D_01B01FC8);
    D_01B004EC = a0;
    D_01B0050C = &D_01B1BE80;
    D_01B00510 = (u8 *)D_01B0050C + 0x80000;
    D_01B00514 = (u8 *)D_01B00510 + 0x80000;
    D_01B0051C = (u8 *)D_01B00514 + 0x80000;
    D_01B00930 = D_01B0051C;
    D_01B00508 = &D_01B02140;
    op_oef2_set2(D_01B00508);
    op_oef2_tex_clut_cue_multi(D_01B00508, 0, 1000, 0x2000);
    D_01B00520 = P8ParticleConfig(D_01B00508, 0);
    _pppInitData(D_01B00520, &D_01B00040);
    pppInitEnv(&D_01B00528, D_01B00520, D_01B0050C, 0x80000);
    BindParticleResources(&D_01B00528, D_01B00520);
    timed_effect_ring_init(&D_01B007E0, &D_01B00428, 5);
    for (i = 0; i < 5; i++) {
        D_01B004F0[i] = AtelGetCharHandleFromBindPC2(i + 0x14);
        if (D_01B004F0[i] == 0) {
            func_01B013B0(D_01B01FD8, 0x14);
        }
    }
    return 1;
}
