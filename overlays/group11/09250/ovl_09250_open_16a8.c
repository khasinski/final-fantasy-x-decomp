#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B004A0;
extern void *D_01B00540;
extern void *D_01B00550;
extern HeapCfg *D_01B0055C;
extern HeapMgr D_01B00560;
extern struct Chr *D_01B00854;
extern u8 D_01B00878;
extern char D_01B02B30[];
extern char D_01B02B40[];
extern char D_01B02B50[];
extern char D_01B02B68[];
extern char D_01B02B80[];
extern char D_01B02B98[];
extern u8 D_01B02D10;
extern u8 D_01B92010;

extern int func_01B01E48(char *, ...);
extern void func_01B01E78(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int shield_break_effect_init(void *a0)
{
    func_01B01E48(D_01B02B30);
    D_01B00540 = &D_01B92010;
    D_01B00544 = (u8 *)D_01B00540 + 0x80000;
    D_01B00548 = (u8 *)D_01B00544 + 0x80000;
    D_01B00550 = (u8 *)D_01B00548 + 0x80000;
    func_01B01E48(D_01B02B40, D_01B00540);
    func_01B01E48(D_01B02B50, D_01B00544);
    func_01B01E48(D_01B02B68, D_01B00548);
    func_01B01E48(D_01B02B80, D_01B00550);
    D_01B007D0 = D_01B00550;
    D_01B00554 = a0;
    D_01B00558 = &D_01B02D10;
    op_oef2_set2(D_01B00558);
    op_oef2_tex_clut_cue_multi(D_01B00558, 0, 1000, 0x2000);
    D_01B0055C = P8ParticleConfig(D_01B00558, 0);
    _pppInitData(D_01B0055C, &D_01B00040);
    pppInitEnv(&D_01B00560, D_01B0055C, D_01B00540, 0x80000);
    BindParticleResources(&D_01B00560, D_01B0055C);
    timed_effect_ring_init(&D_01B00878, &D_01B004A0, 5);
    D_01B00854 = AtelGetCharHandleFromBindPC2(0x15);
    if (D_01B00854 == 0) {
        func_01B01E78(D_01B02B98);
    }
    return 1;
}
