#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B00400;
extern void *D_01B0057C;
extern struct Chr *D_01B00580;
extern void *D_01B0059C;
extern void *D_01B005AC;
extern HeapCfg *D_01B005B0;
extern HeapMgr D_01B005B8;
extern u8 D_01B00AF0;
extern ShapeDrawWork D_01B00C10;
extern char D_01B02958[];
extern char D_01B02970[];
extern char D_01B02980[];
extern char D_01B02990[];
extern char D_01B029A0[];
extern char D_01B029B0[];
extern u8 D_01B02B30;
extern u8 D_01B631B0;

extern int func_01B01CA8(char *, ...);
extern void func_01B01CD8(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int sahagin_dive_effect_init(void *a0)
{
    func_01B01CA8(D_01B02958, D_01B00594);
    D_01B0057C = a0;
    D_01B0059C = &D_01B631B0;
    D_01B005A0 = (u8 *)D_01B0059C + 0x80000;
    D_01B005A4 = (u8 *)D_01B005A0 + 0x80000;
    D_01B005AC = (u8 *)D_01B005A4 + 0x80000;
    D_01B00C40 = D_01B005AC;
    D_01B00598 = &D_01B02B30;
    op_oef2_set2(D_01B00598);
    op_oef2_tex_clut_cue_multi(D_01B00598, 0, 1000, 0x2000);
    D_01B005B0 = P8ParticleConfig(D_01B00598, 0);
    _pppInitData(D_01B005B0, &D_01B00040);
    pppInitEnv(&D_01B005B8, D_01B005B0, D_01B0059C, 0x80000);
    BindParticleResources(&D_01B005B8, D_01B005B0);
    timed_effect_ring_init(&D_01B00AF0, &D_01B00400, 10);
    D_01B00580 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B00580 == 0) {
        func_01B01CA8(D_01B02970);
    }
    D_01B00588[0] = AtelGetCharHandleFromBindPC2(0x14);
    if (D_01B00588[0] == 0) {
        func_01B01CD8(D_01B02980);
    }
    D_01B00588[1] = AtelGetCharHandleFromBindPC2(0x15);
    if (D_01B00588[1] == 0) {
        func_01B01CD8(D_01B02990);
    }
    D_01B00588[2] = AtelGetCharHandleFromBindPC2(0x16);
    if (D_01B00588[2] == 0) {
        func_01B01CD8(D_01B029A0);
    }
    func_002EF0D0(&D_01B00C10, 0, 0x30);
    D_01B00C10.draw.flags = 0x80;
    return 1;
}

int sahagin_dive_effect_close(void)
{
    func_01B01CA8(D_01B029B0, D_01B00594);
    return 1;
}
