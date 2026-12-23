#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct SprParam {
    u16 h00;
    u16 h02;
    u32 w04;
    u8 pad08[0x28];
} SprParam;

extern T6_PrOps D_01B00040[];
extern u8 D_01B005E0[];
extern u8 D_01B006A0[];
extern u8 D_01B006B8[];
extern u8 D_01B006D0[];
extern void *D_01B0085C;
extern void *D_01B00860;
extern void *D_01B00864;
extern void *D_01B0086C;
extern int D_01B00870;
extern void *D_01B00874;
extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern SprParam D_01B01130;
extern void *D_01B01168[2];
extern struct Chr *D_01B01250;
extern struct Chr *D_01B01254;
extern u8 D_01B01260[];
extern u8 D_01B01370[];
extern u8 D_01B01480[];
extern u8 D_01B01590[];

extern char D_01B04678[];
extern char D_01B04688[];
extern char D_01B04690[];
extern u8 D_01B04830[];
extern u8 D_01B8FC50[];

int func_01B03858(char *, ...);
void func_01B03888(char *, ...);
void timed_effect_ring_init(void *, void *, int);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);

int geosgano_effect_init(int a0)
{
    func_01B03858(D_01B04678);
    D_01B0085C = D_01B8FC50;
    D_01B00860 = (u8 *)D_01B0085C + 0x100000;
    D_01B00864 = (u8 *)D_01B00860 + 0x100000;
    D_01B0086C = (u8 *)D_01B00864 + 0x80000;
    D_01B01168[0] = D_01B0086C;
    D_01B01168[1] = (u8 *)D_01B0086C + 0x4B00;
    D_01B00870 = a0;
    D_01B00874 = D_01B04830;
    op_oef2_set2(D_01B04830);
    op_oef2_tex_clut_cue_multi(D_01B00874, 0, 1000, 0x2000);
    D_01B00878 = P8ParticleConfig(D_01B00874, 0);
    _pppInitData(D_01B00878, D_01B00040);
    pppInitEnv(&D_01B00880, D_01B00878, D_01B0085C, 0x100000);
    BindParticleResources(&D_01B00880, D_01B00878);
    func_002EF0D0(&D_01B01130, 0, 0x30);
    D_01B01130.h02 = 0x80;
    timed_effect_ring_init(D_01B01260, D_01B005E0, 8);
    timed_effect_ring_init(D_01B01370, D_01B006A0, 1);
    timed_effect_ring_init(D_01B01480, D_01B006B8, 1);
    timed_effect_ring_init(D_01B01590, D_01B006D0, 8);
    D_01B01250 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B01250 == 0) {
        func_01B03888(D_01B04688);
    }
    D_01B01254 = AtelGetCharHandleFromBindPC2(0x17);
    if (D_01B01254 == 0) {
        func_01B03888(D_01B04690);
    }
    return 1;
}
