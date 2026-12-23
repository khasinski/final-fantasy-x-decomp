#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B00540;
extern u8 D_01B00618;
extern void *D_01B00660;
extern void *D_01B00664;
extern int D_01B00668;
extern void *D_01B0066C;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern struct Chr *D_01B00C34;
extern struct Chr *D_01B00C38;
extern u8 D_01B00C40;
extern u8 D_01B00D50;
extern char D_01B028D0[];
extern char D_01B028E0[];
extern char D_01B028F0[];
extern u8 D_01B02960;
extern u8 D_01B57AC0;

extern int func_01B02430(char *, ...);
extern void func_01B02460(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int macalania_spring1_effect_init(int a0)
{
    func_01B02430(D_01B028D0);
    D_01B00660 = &D_01B57AC0;
    D_01B00664 = (u8 *)D_01B00660 + 0x80000;
    D_01B0066C = &D_01B02960;
    D_01B00668 = a0;
    op_oef2_set2(D_01B0066C);
    op_oef2_tex_clut_cue_multi(D_01B0066C, 0, 1000, 0x2000);
    D_01B00670 = P8ParticleConfig(D_01B0066C, 0);
    _pppInitData(D_01B00670, &D_01B00040);
    pppInitEnv(&D_01B00678, D_01B00670, D_01B00660, 0x80000);
    BindParticleResources(&D_01B00678, D_01B00670);
    timed_effect_ring_init(&D_01B00C40, &D_01B00540, 9);
    timed_effect_ring_init(&D_01B00D50, &D_01B00618, 1);
    D_01B00C34 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B00C34 == 0) {
        func_01B02460(D_01B028E0);
    }
    D_01B00C38 = AtelGetCharHandleFromBindPC2(1);
    if (D_01B00C38 == 0) {
        func_01B02460(D_01B028F0);
    }
    return 1;
}
